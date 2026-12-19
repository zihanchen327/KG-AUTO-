/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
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
#include "stm32f1xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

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

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define C_IN2_Pin GPIO_PIN_13
#define C_IN2_GPIO_Port GPIOC
#define C_IN1_Pin GPIO_PIN_14
#define C_IN1_GPIO_Port GPIOC
#define LED_Pin GPIO_PIN_15
#define LED_GPIO_Port GPIOC
#define C_X00_Pin GPIO_PIN_0
#define C_X00_GPIO_Port GPIOC
#define C_X01_Pin GPIO_PIN_1
#define C_X01_GPIO_Port GPIOC
#define C_X02_Pin GPIO_PIN_2
#define C_X02_GPIO_Port GPIOC
#define C_X03_Pin GPIO_PIN_3
#define C_X03_GPIO_Port GPIOC
#define C_X04_Pin GPIO_PIN_0
#define C_X04_GPIO_Port GPIOA
#define C_X05_Pin GPIO_PIN_1
#define C_X05_GPIO_Port GPIOA
#define C_X06_Pin GPIO_PIN_4
#define C_X06_GPIO_Port GPIOA
#define C_X07_Pin GPIO_PIN_5
#define C_X07_GPIO_Port GPIOA
#define C_X10_Pin GPIO_PIN_6
#define C_X10_GPIO_Port GPIOA
#define C_X11_Pin GPIO_PIN_7
#define C_X11_GPIO_Port GPIOA
#define C_X12_Pin GPIO_PIN_4
#define C_X12_GPIO_Port GPIOC
#define C_X13_Pin GPIO_PIN_5
#define C_X13_GPIO_Port GPIOC
#define C_X14_Pin GPIO_PIN_0
#define C_X14_GPIO_Port GPIOB
#define C_X15_Pin GPIO_PIN_1
#define C_X15_GPIO_Port GPIOB
#define C_X16_Pin GPIO_PIN_10
#define C_X16_GPIO_Port GPIOB
#define C_X17_Pin GPIO_PIN_11
#define C_X17_GPIO_Port GPIOB
#define DE_Pin GPIO_PIN_12
#define DE_GPIO_Port GPIOB
#define ADD0_Pin GPIO_PIN_13
#define ADD0_GPIO_Port GPIOB
#define ADD1_Pin GPIO_PIN_14
#define ADD1_GPIO_Port GPIOB
#define ADD2_Pin GPIO_PIN_15
#define ADD2_GPIO_Port GPIOB
#define C_IN16_Pin GPIO_PIN_9
#define C_IN16_GPIO_Port GPIOA
#define C_IN15_Pin GPIO_PIN_10
#define C_IN15_GPIO_Port GPIOA
#define C_IN14_Pin GPIO_PIN_11
#define C_IN14_GPIO_Port GPIOA
#define C_IN13_Pin GPIO_PIN_12
#define C_IN13_GPIO_Port GPIOA
#define C_IN12_Pin GPIO_PIN_15
#define C_IN12_GPIO_Port GPIOA
#define C_IN11_Pin GPIO_PIN_12
#define C_IN11_GPIO_Port GPIOC
#define C_IN10_Pin GPIO_PIN_2
#define C_IN10_GPIO_Port GPIOD
#define C_IN9_Pin GPIO_PIN_3
#define C_IN9_GPIO_Port GPIOB
#define C_IN8_Pin GPIO_PIN_4
#define C_IN8_GPIO_Port GPIOB
#define C_IN7_Pin GPIO_PIN_5
#define C_IN7_GPIO_Port GPIOB
#define C_IN6_Pin GPIO_PIN_6
#define C_IN6_GPIO_Port GPIOB
#define C_IN5_Pin GPIO_PIN_7
#define C_IN5_GPIO_Port GPIOB
#define C_IN4_Pin GPIO_PIN_8
#define C_IN4_GPIO_Port GPIOB
#define C_IN3_Pin GPIO_PIN_9
#define C_IN3_GPIO_Port GPIOB
/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
