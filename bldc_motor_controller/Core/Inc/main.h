/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32g4xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "main.h"
#include "config.h"
#include "hallSensor.h"
#include "SPI_Driver.h"
/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

void HAL_TIM_MspPostInit(TIM_HandleTypeDef *htim);

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define INLA1_Pin GPIO_PIN_13
#define INLA1_GPIO_Port GPIOC
#define SOB1_Pin GPIO_PIN_0
#define SOB1_GPIO_Port GPIOC
#define SOC1_Pin GPIO_PIN_1
#define SOC1_GPIO_Port GPIOC
#define INHC1_Pin GPIO_PIN_2
#define INHC1_GPIO_Port GPIOC
#define SPI_SDO_Pin GPIO_PIN_6
#define SPI_SDO_GPIO_Port GPIOA
#define SPI_SDI_Pin GPIO_PIN_7
#define SPI_SDI_GPIO_Port GPIOA
#define nSCS_Pin GPIO_PIN_4
#define nSCS_GPIO_Port GPIOC
#define SOA1_Pin GPIO_PIN_0
#define SOA1_GPIO_Port GPIOB
#define Temp_Pin_Pin GPIO_PIN_11
#define Temp_Pin_GPIO_Port GPIOB
#define Voltage_Pin_Pin GPIO_PIN_12
#define Voltage_Pin_GPIO_Port GPIOB
#define Hall_A_Pin GPIO_PIN_13
#define Hall_A_GPIO_Port GPIOB
#define INLB1_Pin GPIO_PIN_14
#define INLB1_GPIO_Port GPIOB
#define Hall_C_Pin GPIO_PIN_15
#define Hall_C_GPIO_Port GPIOB
#define fault_pin_Pin GPIO_PIN_6
#define fault_pin_GPIO_Port GPIOC
#define enable_pin_Pin GPIO_PIN_7
#define enable_pin_GPIO_Port GPIOC
#define clk_select_Pin GPIO_PIN_8
#define clk_select_GPIO_Port GPIOC
#define Hall_B_Pin GPIO_PIN_9
#define Hall_B_GPIO_Port GPIOC
#define INHA1_Pin GPIO_PIN_8
#define INHA1_GPIO_Port GPIOA
#define INHB1_Pin GPIO_PIN_9
#define INHB1_GPIO_Port GPIOA
#define CAL_Pin GPIO_PIN_10
#define CAL_GPIO_Port GPIOA
#define INLC1_Pin GPIO_PIN_9
#define INLC1_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
