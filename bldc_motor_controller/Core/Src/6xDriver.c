
/**
  ******************************************************************************
  * @file           :  6xDriver.c
  * Created on: Sep 24, 2026
  * Author: becca
  * @brief          : this file contains function that handle the 6x mode of the driver
  * 						(drives the 3 phase, 6 step motor behavior manually
  * 						- if you're using 3x mode you can just send high signals but need to change low signals
  * 							to act as enables
  * 						- more info on page 31 of DRV8323S data sheet or in SPI_driver.c about driver modes
  *
  * 						STATE    | TIM setup
  * 						---------------------------------------
  * 						PH_PWM   | CCxE=1, CCxNE=1, CCR=duty
  * 							- High side chopped, low side is the inverse (with dead time)
  * 						--------------------------------------
  * 						PH_LOW   | CCxE=1, CCxNE=1, CCR=0
  * 							- High side off, low side on (current return path)
  * 						--------------------------------------
  * 						PH_FLOAT | CCxE=0, CCxNE=0
  * 							- Both off, phase is Hi-Z
  */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "6xDriver.h"
#include <math.h>

// VARIABLES AND DEF ---------------------------------------------------------
//output can either be floating, low or PWM (high)
//PWM is sent to the corresponding mosfet of the halfbridge to make voltage enter the coil at that specific rate
typedef enum {PHASE_FLOAT = 0, PHASE_LOW, PHASE_PWM} phaseState;

//phase sequence (may need to be probed for dif motors, this is my guess
typedef struct {uint8_t high; uint8_t low; } seqTable;
static const seqTable sequence[6] = {
	{0, 1}, //A high, C low
	{1, 2}, //B high, C low
	{1, 0}, //B high, A low
	{2, 0}, //C high, A low
	{2, 1}, //C high, B low
	{0, 1}, //A high, B low
};

//bitmasks for timers
static const uint32_t ccerBits[3] = {
		TIM_CCER_CC1E | TIM_CCER_CC1NE,
		TIM_CCER_CC2E | TIM_CCER_CC2NE,
		TIM_CCER_CC3E | TIM_CCER_CC3NE,
};

//for quick enable all/disable all
#define CCER_ALL (TIM_CCER_CC1E | TIM_CCER_CC1NE | TIM_CCER_CC2E | TIM_CCER_CC2NE | \
		TIM_CCER_CC3E | TIM_CCER_CC3NE)

static TIM_TypeDef *T = 0;


// HELPERS ---------------------------------------------

// decode clock value
//if prescaler isn't 1, double pclk2
static uint32_t timer_clk_get(void){
	uint32_t pclk2 = HAL_RCC_GetPCLK2Freq();
	return ((RCC->CFGR & RCC_CFGR_PPRE2) != 0) ? (2* pclk2) : pclk2;

}

//decode deadtime value
/* BDTR.DTG encoding (CKD = DIV1 so t_DTS = timer clock):
 *   0xxxxxxx : DT = DTG * t_DTS                  (0..127 ticks)
 *   10xxxxxx : DT = (64 + DTG[5:0]) * 2 * t_DTS  (128..254 ticks)
 *   */
static uint8_t deadtime_decode(uint32_t ns, uint32_t tim_clk_hz){
	    uint32_t ticks = (uint32_t)(((uint64_t)ns * tim_clk_hz + 999999999ULL) / 1000000000ULL);
	    if (ticks < 128){
	    	return (uint8_t)ticks;
	    }
	    if (ticks > 254) {
	    	ticks = 254;       // longer needs the 110x/111x ranges
	    }
	    return (uint8_t)(0x80 | ((ticks / 2) - 64));
	}

/*
 * brief: apply() - Load one six-step state into the 3-phase bridge timer
 *		  - Takes in three phase states plus a duty, writes CCR1 to CCR3 and CCER
 *
 * INPUTS:
 *
 * s[3] : desired state for phases A, B, C:
 *          PH_FLOAT - both switches off (high-Z)
 *          PH_PWM   - phase is chopped at duty `ccr`
 *          other    - driven at 0% duty (low side on, phase tied to ground)
 * ccr  : compare value (duty) applied to the PH_PWM phase
 *
 */
static void apply(const phaseState s[3], uint32_t ccr)
{
    uint32_t ccer = T->CCER & ~CCER_ALL;
    uint32_t c[3]; //store ccer values from timer

    for (int i = 0; i < 3; i++) {
        if (s[i] != PHASE_FLOAT){
        	ccer |= ccerBits[i];
        }

        //set pwm to only "high" output
        c[i] = (s[i] == PHASE_PWM) ? ccr : 0;
    }

    //pause interrupts to prevent overwriting interrupt call after interrupt ends
    // use primask to return to correct interrupt state afterwards
    uint32_t primask = __get_PRIMASK();
    __disable_irq();

    //set each register
    T->CCR1 = c[0];
    T->CCR2 = c[1];
    T->CCR3 = c[2];
    T->CCER = ccer;

    __set_PRIMASK(primask);
}


// FUNCTIONS ----------------------
/**
  * @brief: this function initializes the PWM for the 3 high signals and then the 3 inverse PWM for the low signals
  *  - inverse PWM is used on the low side mosfets to prevent current shootthrough in the half bridge. Deadtime is also
  *  			used to prevent the upper and lower mosfets from being open at the same time
  */
//we used the STM pwm since we need deadtime and an inverse pwm signal to ensure no shoot through in the half bridge
//		when upper and lower mosfets are open at the same time.
//		This send an inverse PWM signal to the lower mosfet (so if we had duty cycle of 70%
//		it would send 30% to lower mosfet). This needs to be configured in STM IDE, example here:

void Phases_Init(TIM_HandleTypeDef *htim)
{
    T = htim->Instance;
    const uint32_t clk = timer_clk_get();

    //get PWM period
    __HAL_TIM_SET_AUTORELOAD(htim, (clk / PWM_FREQ_HZ) - 1);
    __HAL_TIM_SET_COUNTER(htim, 0);

    //dead time config
    MODIFY_REG(T->BDTR, TIM_BDTR_DTG, decode_deadtime(DEADTIME_NS, clk));

    //start PWM for
    //    INHA - PA8  - TIM1_CH1
    //    INLA - PC13 - TIM1_CH1N
    //    INHB - PA9  - TIM1_CH2
    //    INLB - PB14 - TIM1_CH2N
    //    INHC - PC2  - TIM1_CH3
    //    INLC - PB9  - TIM1_CH3N
    HAL_TIM_PWM_Start(htim, TIM_CHANNEL_1);
    HAL_TIMEx_PWMN_Start(htim, TIM_CHANNEL_1);
    HAL_TIM_PWM_Start(htim, TIM_CHANNEL_2);
    HAL_TIMEx_PWMN_Start(htim, TIM_CHANNEL_2);
    HAL_TIM_PWM_Start(htim, TIM_CHANNEL_3);
    HAL_TIMEx_PWMN_Start(htim, TIM_CHANNEL_3);

    Phases_Float();
}

void Phases_Float(void)
{
    const phaseState s[3] = { PHASE_FLOAT, PHASE_FLOAT, PHASE_FLOAT };
    apply(s, 0U);
}

/**
  * @brief: this function drives one of the six steps
  *
  * INPUTS:
  *
  * idx: current index in the sequence (high and low pairing)
  * duty: 0 -> 1 duty cycle value (direction set by sequence index)
  */
void Phases_Step(uint8_t idx, float duty){
    float mag = fabsf(duty); //get abs of duty
    if (mag > 1.0f) mag = 1.0f; //clamp mag at 100% pwm

    //convert to ticks
    uint32_t ccr = (uint32_t)(mag * (float)(T->ARR + 1U));
    if (ccr > T->ARR) ccr = T->ARR;

    //clamp indexes at 0-5
    idx %= 6;

    //set all states to floating and then set one high and low based on index
    phaseState s[3] = { PHASE_FLOAT, PHASE_FLOAT, PHASE_FLOAT };
    s[sequence[idx].high] = PHASE_PWM;
    s[sequence[idx].low]  = PHASE_LOW;

    //set reg of timers
    apply(s, ccr);
}

/**
  * @brief: this function take in the current step from the hall sensor (in a 3 bit format) and bases the next motor position
  * 				on the current hall sensor reading. currently set up for 6x mode but may be able to simplify more
  * 				since I think theoretically some of this should be configured on the STM
  *
  * 				More info about the bldc phases can be found here:
  * 							-https://media.monolithicpower.com/document/Brushless_DC_Motor_Fundamentals.pdf
  * 							-(I like page 13, 16, and 17)
  */
void Phases_Hall(uint8_t hallStep, int8_t dir, float duty){

	if (hallStep < 1 || hallStep > 6) { //hall sensor is broken if hall reads 000 or 111
        Phases_Float();
        return;
    }

	//shift hall output 1-6 to 0-5 to fit into sequence
    const uint8_t k = (uint8_t)(hallStep - 1);

    //if hall seq is backwards reverse TODO: I feel like I should just prob motor for hall sequence
    //		and not make this configurable since idk if hall seq order is right for all motors...
    const uint8_t base = SEQ_REVERSED ? (uint8_t)((SEQ_OFFSET + 6U - k) % 6U) : (uint8_t)((SEQ_OFFSET + k) % 6U);

    //if direction is neg then jump 3 places in the table
    uint8_t index =((base + ((dir >= 0) ? 0 : 3)) % 6);
    Phases_Step(index, duty);
}

//set all outputs as low
void Phases_Brake(void){
    const phaseState s[3] = { PHASE_LOW, PHASE_LOW, PHASE_LOW };
    apply(s, 0);
}



