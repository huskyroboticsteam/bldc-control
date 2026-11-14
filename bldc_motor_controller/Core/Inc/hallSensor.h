/*
 * hallSensor.h
 *
 *  Created on: May 13, 2026
 *      Author: shahnazmohideen
 */

#ifndef INC_HALLSENSOR_H_
#define INC_HALLSENSOR_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "stm32g4xx_hal.h"
#include "main.h"
#include "config.h"

//function prototypes
void Hall_Init(void);


uint8_t Hall_ReadRawState(void);
uint8_t Hall_GetStep(void);
uint8_t Hall_IsFault(void); //hall reading 000 or 111

void Hall_EdgeCallback(uint32_t periodTicks);

int32_t Hall_GetSpeedRpm(void);
int32_t Hall_GetSpeed(void); //6 step, outputs 1-6
int8_t Hall_GetDirection(void); //motor direction (forward (1) or backwards (-1))

#ifdef __cplusplus
}
#endif

#endif /* INC_HALLSENSOR_H_ */
