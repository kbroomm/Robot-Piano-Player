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
#include "stm32f4xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdbool.h>
#include <stdint.h>
/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */
extern TIM_HandleTypeDef htim2;
extern TIM_HandleTypeDef htim3;
extern TIM_HandleTypeDef htim4;
extern TIM_HandleTypeDef htim5;

extern I2C_HandleTypeDef  hi2c1;
extern SPI_HandleTypeDef hspi3;
extern UART_HandleTypeDef huart2;
extern volatile uint32_t time;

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
#define SLND5_OUT_Pin GPIO_PIN_2
#define SLND5_OUT_GPIO_Port GPIOE
#define SLND3_OUT_Pin GPIO_PIN_3
#define SLND3_OUT_GPIO_Port GPIOE
#define SLND2_OUT_Pin GPIO_PIN_4
#define SLND2_OUT_GPIO_Port GPIOE
#define SLND4_OUT_Pin GPIO_PIN_5
#define SLND4_OUT_GPIO_Port GPIOE
#define M5_PWM_FWD_Pin GPIO_PIN_0
#define M5_PWM_FWD_GPIO_Port GPIOA
#define M5_PWM_REV_Pin GPIO_PIN_1
#define M5_PWM_REV_GPIO_Port GPIOA
#define PUTTY_UART_TX_Pin GPIO_PIN_2
#define PUTTY_UART_TX_GPIO_Port GPIOA
#define PUTTY_UART_RX_Pin GPIO_PIN_3
#define PUTTY_UART_RX_GPIO_Port GPIOA
#define M1_PWM_FWD_Pin GPIO_PIN_5
#define M1_PWM_FWD_GPIO_Port GPIOA
#define M1_FWD_OUT_Pin GPIO_PIN_0
#define M1_FWD_OUT_GPIO_Port GPIOB
#define M1_REV_OUT_Pin GPIO_PIN_1
#define M1_REV_OUT_GPIO_Port GPIOB
#define M2_FWD_OUT_Pin GPIO_PIN_2
#define M2_FWD_OUT_GPIO_Port GPIOB
#define M2_REV_OUT_Pin GPIO_PIN_7
#define M2_REV_OUT_GPIO_Port GPIOE
#define M3_FWD_OUT_Pin GPIO_PIN_8
#define M3_FWD_OUT_GPIO_Port GPIOE
#define M3_REV_OUT_Pin GPIO_PIN_9
#define M3_REV_OUT_GPIO_Port GPIOE
#define M4_FWD_OUT_Pin GPIO_PIN_10
#define M4_FWD_OUT_GPIO_Port GPIOE
#define M4_REV_OUT_Pin GPIO_PIN_11
#define M4_REV_OUT_GPIO_Port GPIOE
#define M5_FWD_OUT_Pin GPIO_PIN_12
#define M5_FWD_OUT_GPIO_Port GPIOE
#define M5_REV_OUT_Pin GPIO_PIN_13
#define M5_REV_OUT_GPIO_Port GPIOE
#define M1_RST_IN_Pin GPIO_PIN_14
#define M1_RST_IN_GPIO_Port GPIOE
#define M5_RST_IN_Pin GPIO_PIN_15
#define M5_RST_IN_GPIO_Port GPIOE
#define M2_PWM_FWD_Pin GPIO_PIN_10
#define M2_PWM_FWD_GPIO_Port GPIOB
#define M2_PWM_REV_Pin GPIO_PIN_11
#define M2_PWM_REV_GPIO_Port GPIOB
#define M3_RST_IN_Pin GPIO_PIN_12
#define M3_RST_IN_GPIO_Port GPIOB
#define M2_RST_IN_Pin GPIO_PIN_13
#define M2_RST_IN_GPIO_Port GPIOB
#define M4_RST_IN_Pin GPIO_PIN_14
#define M4_RST_IN_GPIO_Port GPIOB
#define M3_PWM_FWD_Pin GPIO_PIN_12
#define M3_PWM_FWD_GPIO_Port GPIOD
#define M3_PWM_REV_Pin GPIO_PIN_13
#define M3_PWM_REV_GPIO_Port GPIOD
#define M4_PWM_FWD_Pin GPIO_PIN_14
#define M4_PWM_FWD_GPIO_Port GPIOD
#define M4_PWM_REV_Pin GPIO_PIN_15
#define M4_PWM_REV_GPIO_Port GPIOD
#define TCH_SCRN_TX_Pin GPIO_PIN_9
#define TCH_SCRN_TX_GPIO_Port GPIOA
#define TCH_SCRN_RX_Pin GPIO_PIN_10
#define TCH_SCRN_RX_GPIO_Port GPIOA
#define SNSR_SPI_MCLK_Pin GPIO_PIN_10
#define SNSR_SPI_MCLK_GPIO_Port GPIOC
#define SNSR_SPI_MISO_Pin GPIO_PIN_11
#define SNSR_SPI_MISO_GPIO_Port GPIOC
#define SNSR_SPI_MOSI_Pin GPIO_PIN_12
#define SNSR_SPI_MOSI_GPIO_Port GPIOC
#define SNSR1_CS_Pin GPIO_PIN_0
#define SNSR1_CS_GPIO_Port GPIOD
#define SNSR2_CS_Pin GPIO_PIN_1
#define SNSR2_CS_GPIO_Port GPIOD
#define SNSR3_CS_Pin GPIO_PIN_2
#define SNSR3_CS_GPIO_Port GPIOD
#define SNSR4_CS_Pin GPIO_PIN_3
#define SNSR4_CS_GPIO_Port GPIOD
#define SNSR5_CS_Pin GPIO_PIN_4
#define SNSR5_CS_GPIO_Port GPIOD
#define M1_PWM_REV_Pin GPIO_PIN_3
#define M1_PWM_REV_GPIO_Port GPIOB
#define SENSOR_SCL_Pin GPIO_PIN_6
#define SENSOR_SCL_GPIO_Port GPIOB
#define SENSOR_SDA_Pin GPIO_PIN_7
#define SENSOR_SDA_GPIO_Port GPIOB
#define STATUS_LED_Pin GPIO_PIN_0
#define STATUS_LED_GPIO_Port GPIOE
#define SLND1_OUT_Pin GPIO_PIN_1
#define SLND1_OUT_GPIO_Port GPIOE

/* USER CODE BEGIN Private defines */
#define F12_pwm htim2
#define F34_pwm htim4
#define F5_pwm  htim5
#define forward_channel_135 CCR1
#define reverse_channel_135 CCR2
#define forward_channel_24  CCR3
#define reverse_channel_24  CCR4

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
