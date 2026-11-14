/*
 * hallSensor.c
 *
 *  Created on: Sep 24, 2026
 *      Author: becca
 *
 *  @brief   file to process hall sensor data from motor and send to phases OR driver
 * 				- send to driver if in 1x mode OR to phases.c to process to be sent to driver
 * 				- more info on page 31 of DRV8323S data sheet or in SPI_driver.c about driver modes
 *
 * 	LOG
 * 		Nov: adjusted to now use timer channels for interrupts
 */

#include "hallSensor.h"

extern TIM_HandleTypeDef htim5;

//6 steps for 3 phases
static const uint8_t hallToStep[8] =
{
    0, // invalid (000)
    1, // 001
    5, // 010
    6, // 011
    3, // 100
    2, // 101
    4, // 110
    0  // invalid (111)
};

uint32_t tickHz = 1000000;

static volatile uint32_t periods[HALL_SPEED_WINDOW]; //edge to edge times
static volatile uint32_t periodSum = 0;
static volatile uint8_t  periodIdx      = 0;
static volatile uint8_t  periodCount      = 0;
static volatile uint32_t lastEdgeTick = 0;
static volatile uint8_t  lastStep      = 0;
static volatile int8_t   direction     = 0;

void Hall_Init(void){
	//set up clk
	uint32_t clk = HAL_RCC_GetPCLK1Freq();

	//set up timer to work for any config
	//if prescaler isn't 1, double tickHz
	if((RCC->CFGR & RCC_CFGR_PPRE1) != 0){
		tickHz *= 2;
	}

	//set prescaler to keep counter at 10MHz
	uint32_t psc = clk / HALL_TIM_TICK_HZ;
	psc = (psc > 0) ? (psc - 1) : 0;
	__HAL_TIM_SET_PRESCALER(&htim5, psc);
	htim5.Instance->EGR = TIM_EGR_UG;
	tickHz = clk / (psc + 1);

	//setup fields
	lastStep = Hall_GetStep();
	direction = 1;

	//set prio
	HAL_NVIC_SetPriority(TIM5_IRQn, 1, 0);
	HAL_NVIC_EnableIRQ(TIM5_IRQn);


	//error handling
	if(HAL_TIMEx_HallSensor_Start_IT(&htim5) != HAL_OK){
		Error_Handler();
	}

}




// reads the hall state directly and bitshifts to fit 3 bit into 8 bit int
uint8_t Hall_ReadRawState(void)
{
	//check if output equals set state and returns 1 if it does
    uint8_t a = (HAL_GPIO_ReadPin(HALL_A_GPIO_Port, HALL_A_Pin) == GPIO_PIN_SET) ? 1 : 0;
    uint8_t b = (HAL_GPIO_ReadPin(HALL_B_GPIO_Port, HALL_B_Pin) == GPIO_PIN_SET) ? 1 : 0;
    uint8_t c = (HAL_GPIO_ReadPin(HALL_C_GPIO_Port, HALL_C_Pin) == GPIO_PIN_SET) ? 1 : 0;

    return (uint8_t)((c << 2) | (b << 1) | a); //map output to states 'xxxxxcba'
}

//maps hall sensor output to step config (can be changed since not all motors output hall readings in the same order
uint8_t Hall_GetStep(void)
{
    return hallToStep[Hall_ReadRawState()];
}

//check if hall state is invalid state
uint8_t Hall_IsFault(void)
{
    uint8_t s = Hall_ReadRawState();
    return (s == 0 || s == 7);
}

//updates motor speed and direction every time the Hall sensors detect rotor movement
void Hall_EdgeCallback(uint32_t periodTicks)
{
    const uint32_t tick = HAL_GetTick();
    const uint8_t  step = Hall_GetStep();

    if (step == 0U || step == lastStep){
    	return;
    }

    //ignore jumps
    if (lastStep != 0U) {
        uint8_t d = (uint8_t)((step + 6U - lastStep) % 6U);
        if      (d == 1U) direction = +1;
        else if (d == 5U) direction = -1;
    }

    if ((tick - lastEdgeTick) > HALL_TIMEOUT_MS) {
        //restart averaging window after timeout
        periodCount = 0U;
        periodSum   = 0U;
        periodIdx   = 0U;
    } else {
        const uint8_t idx = periodIdx;
        if (periodCount >= HALL_SPEED_WINDOW) {
            periodSum -= periods[idx];
        } else {
            periodCount++;
        }
        periods[idx] = periodTicks;
        periodSum   += periodTicks;
        periodIdx    = (uint8_t)((idx + 1U) % HALL_SPEED_WINDOW);
    }

    lastEdgeTick = tick;
    lastStep     = step;
}

/**
  * @brief: returns direction
  */
int8_t Hall_GetDirection(void){
	return direction;
}

/**
  * @brief: returns RMP of motor
  */
int32_t Hall_GetSpeedRpm(void)
{
	//motor stopped moving so default to 0
    if ((HAL_GetTick() - lastEdgeTick) > HALL_TIMEOUT_MS){
        return 0;
    }

    //haven't sampled enough to average
    if (periodCount < HALL_SPEED_WINDOW){
        return 0;
    }

    const uint32_t sum = periodSum;

    if(sum == 0){ //avoid divide by 0
    	return 0;
    }

    //rpm eq: (60 s/min * tick/sec * num edges averaged)/(how many ticks they took* hall edges * pole pairs)
    int32_t rpm = (60.0f * (float)tickHz * (float)HALL_SPEED_WINDOW) /
    			((float)sum * (float)HALL_EDGES_PER_ELEC_REV *(float)MOTOR_POLE_PAIRS);

    return (direction >= 0) ? rpm : -rpm; //check direction
}


int32_t Hall_GetSpeed (void){
	float r = Hall_GetSpeedRpm();
	return (int32_t)(r + (r >= 0.0f) ? 0.5f : -0.5f);
}
