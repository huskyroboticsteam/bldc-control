/*
 * ma600.c
 *
 *  Created on: Nov 8, 2026
 *      Author: becca
 *
 *      this is the file to handle the ma600 encoder inputs
 *      	- on DY2026 rover this encoder is on the two wrist neo 550s and base neo 550
 *      	- most bldc motors have an inherent hall sensor that is used by default in this code, but
 *      		for motors that explicitly have a ma600 breakout encoder this code is for talking over SPI
 *      		with that encoder
 *
 *      MA600 SPECS:
 *      	- puchase link: https://mjbots.com/products/ma600-breakout
 *      	- data sheet: https://www.monolithicpower.com/jp/documentview/productdocument/index/version/2/document_type/Datasheet/lang/en/sku/MA600GQ/?srsltid=AYCX9vI3uPrxCESh4gBVawU2MYkceLkqmRQ47Qudx1ztS7DapdvF5H9s
 *      	- this encoder can do the following over SPI:
 *      		- Read angle
				- Read multi-turn
				- Read speed
				- Read register
				- Write register
				- Store a single register block to the NVM
				- Restore all register blocks from the NVM
				- Clear error flags
 *
 *      	GH6 Pin Assignment:
  				3.3V
    			CLK
     			CIPO
 				COPI
 				CS
 				GND
 *			- on this stm, the pins configured are:
 *			- 	Encoder_COPI - PC12 - SPI3_MOSI
 * 			- 	Encoder_CIPO - PC11 - SPI3_MISO
 * 			- 	Encoder_CS   - PD2  - GPIO_Output
 * 			-	 Encoder_CLK  - PC10 - SPI3_SCK
 *
 * 			SPI is configured to be for a 16 bit output and in mode 0 (can be 0 or 3) CPOL = 0, CPHA = 0
 */

/*
 * ma600.c   [NEW]
 */
//---------------- INCLUDES ---------------------
#include "ma600.h"
#include "config.h"

// ---------------- DEF & VARIABLES ------------------

#define SPI_LIMIT 1000U      //max iterations

static SPI_HandleTypeDef *hs;
static GPIO_TypeDef *csPort;
static uint16_t csPin;

static volatile uint16_t rawAngle = 0;
static volatile uint8_t  readFails = 0; //num of conseq. fails

static uint16_t prevRaw = 0;
static float speedRpm = 0.0f;
static uint8_t speedSet = 0;

//-------------------- HELPERS --------------------

static bool transfer(uint16_t tx, uint16_t *rx)
{
    SPI_TypeDef *S = hs->Instance; //create pointer to SPI reg

    volatile uint16_t *dr = (volatile uint16_t *)(void *)&S->DR; //pointer to 16 bit data reg of SPI

    uint32_t timeout; //timeout counter

    for (timeout = 4U; timeout && (S->SR & SPI_SR_RXNE); timeout--) {  //kill stale data
        (void)*dr;
    }

    csPort->BSRR = (uint32_t)csPin << 16;  //set chip select low

    for (timeout = SPI_LIMIT; timeout && !(S->SR & SPI_SR_TXE); timeout--) {
    	//wait for TX buffer to empty
    }

    *dr = tx; //write frame

    for (timeout = SPI_LIMIT; timeout && !(S->SR & SPI_SR_RXNE); timeout--) {
    	//wait for reply
    }

    const bool ok = (timeout != 0U); //check if timeout happened

    if (ok){
    	*rx = *dr; // read reply
    }

    for (timeout = SPI_LIMIT; timeout && (S->SR & SPI_SR_BSY); timeout--) {
    	// wait for bus to go idle
    }

    csPort->BSRR = csPin; //set CS high

    return ok; //0 if timeout, 1 if received reply
}

//init for MA600 encode
void Ma600_Init(SPI_HandleTypeDef *hspi, GPIO_TypeDef *port, uint16_t pin)
{
    hs = hspi;
    csPort = port;
    csPin = pin;
    csPort->BSRR = csPin;                                  /* idle high */
    __HAL_SPI_ENABLE(hs);                                  /* HAL leaves SPE off until a transfer */
    (void)Ma600_Update();
    prevRaw = rawAngle;
}

// update data values
bool Ma600_Update(void)
{
    uint16_t a;
    if (transfer(0x0000U, &a)) {
        rawAngle  = a;
        readFails = 0;
        return true;
    }
    if (readFails < 255U) readFails++;
    return false;
}

//get raw angle reading from last data transfer
uint16_t Ma600_GetRaw(void) {
	return rawAngle;
}

// return num of consecutive read fails
uint8_t  Ma600_GetReadFailures(void) {
	return readFails;
}

/*
 * brief: updates the speed based on the encoder and filters w/ LPF
 *
 * INPUTS:
 * 		dt: time since last call
 */
float Ma600_UpdateSpeed(float dt) {
    const uint16_t curRaw = rawAngle; //grab angle

    if (!speedSet) { //if no data yet
        prevRaw = curRaw;
        speedSet = 1;
        return 0;
    }
    const int16_t delta = (int16_t)(curRaw - prevRaw);
    prevRaw = curRaw;

    // deta/65536 converts to revolutions, then divide by change in time to get rpm
    const float speed = ((float)delta / 65536.0f) * 60.0f / dt;

    // takes weighted average of our cur and new speed and moves speed by a percentage of that
    speedRpm += ENCODER_SPEED_LPF_ALPHA * (speed - speedRpm); //low pass filter
    return speedRpm; //filtered speed
}
