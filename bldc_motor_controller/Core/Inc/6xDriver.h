/*
 * 6xDriver.h
 *
 *  Created on: Oct 9, 2026
 *      Author: becca
 */

#ifndef INC_6XDRIVER_H_
#define INC_6XDRIVER_H_

#include <stdint.h>
#include "config.h"
#include "main.h"

//init timers and such
void Phases_Init(TIM_HandleTypeDef *htim);

//set all coils to floating
void Phases_Float(void);

//set all coils to low
void Phases_Brake(void);

//take in hall and find next step
void Phases_Hall(uint8_t hallStep, int8_t dir, float duty);

//drive step based on index
void Phases_Step(uint8_t idx, float duty);

#endif /* INC_6XDRIVER_H_ */
