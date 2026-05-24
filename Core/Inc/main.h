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
#include "stm32f4xx_hal.h"

#include "stm32f4xx_ll_spi.h"
#include "stm32f4xx_ll_usart.h"
#include "stm32f4xx_ll_rcc.h"
#include "stm32f4xx_ll_bus.h"
#include "stm32f4xx_ll_cortex.h"
#include "stm32f4xx_ll_system.h"
#include "stm32f4xx_ll_utils.h"
#include "stm32f4xx_ll_pwr.h"
#include "stm32f4xx_ll_gpio.h"
#include "stm32f4xx_ll_dma.h"

#include "stm32f4xx_ll_exti.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

#include <stdint.h>
#include 	<ctype.h>
#include "stdio.h"	
#include <stdarg.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>	
#include <stdbool.h>
#include <stddef.h>

#include <rtthread.h>
#include "typeDefine.h"
#include "userThread.h"
#include "modbus485.h"
#include "modbusTcp.h"
#include "modbus.h"

#include "netMsg.h"
#include "nvmData.h"
#include "adcFunction.h"
#include "ddsDAC.h"
#include "msgStruct.h"
#include "dio.h"

#include "userUart.h"
#include "ad7606.h"
#include "w25qxx.h"
#include "fram.h"
#include "ly68lxx.h"
#include "crc16.h"
#include "userSpi.h"
#include "usbMsg.h"
#include "userw5100.h"
#include "socket.h"
#include "w5100s.h"
#include "wizchip_conf.h"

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
#define LAN_INIT_Pin GPIO_PIN_2
#define LAN_INIT_GPIO_Port GPIOE
#define LAN_RSTN_Pin GPIO_PIN_3
#define LAN_RSTN_GPIO_Port GPIOE
#define LAN_CS_Pin GPIO_PIN_1
#define LAN_CS_GPIO_Port GPIOC
#define AD_BUSY_Pin GPIO_PIN_2
#define AD_BUSY_GPIO_Port GPIOC
#define AD_BUSY_EXTI_IRQn EXTI2_IRQn
#define AD_CS_Pin GPIO_PIN_4
#define AD_CS_GPIO_Port GPIOA
#define AD_RESET_Pin GPIO_PIN_4
#define AD_RESET_GPIO_Port GPIOC
#define AD_RANGE_Pin GPIO_PIN_5
#define AD_RANGE_GPIO_Port GPIOC
#define LED_USB_Pin GPIO_PIN_10
#define LED_USB_GPIO_Port GPIOE
#define LED_NET_Pin GPIO_PIN_11
#define LED_NET_GPIO_Port GPIOE
#define LED_485_Pin GPIO_PIN_12
#define LED_485_GPIO_Port GPIOE
#define DOUT_1_Pin GPIO_PIN_14
#define DOUT_1_GPIO_Port GPIOE
#define DOUT_2_Pin GPIO_PIN_15
#define DOUT_2_GPIO_Port GPIOE
#define DOUT_3_Pin GPIO_PIN_10
#define DOUT_3_GPIO_Port GPIOB
#define DOUT_4_Pin GPIO_PIN_11
#define DOUT_4_GPIO_Port GPIOB
#define SRAM_CS_Pin GPIO_PIN_12
#define SRAM_CS_GPIO_Port GPIOB
#define FRAM_CS_Pin GPIO_PIN_8
#define FRAM_CS_GPIO_Port GPIOD
#define FLASH_CS_Pin GPIO_PIN_9
#define FLASH_CS_GPIO_Port GPIOD
#define DIN_1_Pin GPIO_PIN_0
#define DIN_1_GPIO_Port GPIOD
#define DIN_2_Pin GPIO_PIN_1
#define DIN_2_GPIO_Port GPIOD
#define DIN_3_Pin GPIO_PIN_2
#define DIN_3_GPIO_Port GPIOD
#define DIN_4_Pin GPIO_PIN_3
#define DIN_4_GPIO_Port GPIOD
#define DIN_5_Pin GPIO_PIN_4
#define DIN_5_GPIO_Port GPIOD
#define DIN_6_Pin GPIO_PIN_5
#define DIN_6_GPIO_Port GPIOD
#define DIN_7_Pin GPIO_PIN_6
#define DIN_7_GPIO_Port GPIOD
#define DIN_8_Pin GPIO_PIN_7
#define DIN_8_GPIO_Port GPIOD

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
