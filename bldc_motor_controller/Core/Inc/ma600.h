/*
 * ma600.h
 */

#ifndef INC_MA600_H_
#define INC_MA600_H_

#include <stdint.h>
#include <stdbool.h>
#include "stm32g4xx_hal.h"

void     Ma600_Init(SPI_HandleTypeDef *hspi, GPIO_TypeDef *csPort, uint16_t csPin);

//returns 0 if transfer times out/fails
bool     Ma600_Update(void);

uint16_t Ma600_GetRaw(void);
uint8_t  Ma600_GetReadFailures(void);

// RPM
float    Ma600_UpdateSpeed(float dt);

#endif /* INC_MA600_H_ */
