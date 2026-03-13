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
#define BT1_Pin GPIO_PIN_13
#define BT1_GPIO_Port GPIOC
#define BT2_Pin GPIO_PIN_14
#define BT2_GPIO_Port GPIOC
#define LED_SOS_Pin GPIO_PIN_0
#define LED_SOS_GPIO_Port GPIOA
#define BUZZER_Pin GPIO_PIN_1
#define BUZZER_GPIO_Port GPIOA
#define nRF24_IRQ_Pin GPIO_PIN_2
#define nRF24_IRQ_GPIO_Port GPIOA
#define nRF24_IRQ_EXTI_IRQn EXTI2_IRQn
#define nRF24_CE_Pin GPIO_PIN_3
#define nRF24_CE_GPIO_Port GPIOA
#define nRF24_CSn_Pin GPIO_PIN_4
#define nRF24_CSn_GPIO_Port GPIOA
#define LED_GR1_Pin GPIO_PIN_0
#define LED_GR1_GPIO_Port GPIOB
#define LED_R1_Pin GPIO_PIN_1
#define LED_R1_GPIO_Port GPIOB
#define LED_GR2_Pin GPIO_PIN_2
#define LED_GR2_GPIO_Port GPIOB
#define LED_R2_Pin GPIO_PIN_10
#define LED_R2_GPIO_Port GPIOB
#define LED_GR3_Pin GPIO_PIN_11
#define LED_GR3_GPIO_Port GPIOB
#define LED_R3_Pin GPIO_PIN_12
#define LED_R3_GPIO_Port GPIOB
#define LED_GR4_Pin GPIO_PIN_13
#define LED_GR4_GPIO_Port GPIOB
#define LED_R4_Pin GPIO_PIN_14
#define LED_R4_GPIO_Port GPIOB
#define LED_GR15_Pin GPIO_PIN_15
#define LED_GR15_GPIO_Port GPIOB
#define LED_R5_Pin GPIO_PIN_8
#define LED_R5_GPIO_Port GPIOA
#define BT3_Pin GPIO_PIN_11
#define BT3_GPIO_Port GPIOA
#define BT4_Pin GPIO_PIN_12
#define BT4_GPIO_Port GPIOA
#define BT5_Pin GPIO_PIN_15
#define BT5_GPIO_Port GPIOA
#define BT6_Pin GPIO_PIN_3
#define BT6_GPIO_Port GPIOB
#define SIGNAL1_Pin GPIO_PIN_4
#define SIGNAL1_GPIO_Port GPIOB
#define SIGNAL2_Pin GPIO_PIN_5
#define SIGNAL2_GPIO_Port GPIOB
#define SIGNAL3_Pin GPIO_PIN_6
#define SIGNAL3_GPIO_Port GPIOB
#define SIGNAL4_Pin GPIO_PIN_7
#define SIGNAL4_GPIO_Port GPIOB
#define SIGNAL5_Pin GPIO_PIN_8
#define SIGNAL5_GPIO_Port GPIOB
#define SIGNAL6_Pin GPIO_PIN_9
#define SIGNAL6_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
