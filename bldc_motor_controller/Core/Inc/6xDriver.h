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

void phases_start(TIM_HandleTypeDef *htim);
void Set_Duty_Cycle(uint32_t new_value);
void Phases_Hall(uint8_t step);

void AH_BL(void);
void AH_CL(void);
void BH_CL(void);
void BH_AL(void);
void CH_AL(void);
void CH_BL(void);

#endif /* INC_6XDRIVER_H_ */
