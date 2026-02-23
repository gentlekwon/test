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
#include "hw_config.h"
#include "spi.h"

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
#define SPI1_CS_Pin GPIO_PIN_4
#define SPI1_CS_GPIO_Port GPIOA
#define SW0_Pin GPIO_PIN_8
#define SW0_GPIO_Port GPIOA
#define SW1_Pin GPIO_PIN_9
#define SW1_GPIO_Port GPIOA

/* USER CODE BEGIN Private defines */
/******************************************************************************
					GLOBAL DATA TYPES AND DEFINES
*******************************************************************************/
extern uint8_t	ACC_TxValue[NUM_OF_CH][8];
extern int8_t	ACC_RxValue[NUM_OF_CH][8];
extern uint16_t	SW_ADC_VAL[15];

#define ENABLE_SPI				HAL_GPIO_WritePin(SPI1_CS_GPIO_Port, SPI1_CS_Pin, GPIO_PIN_RESET)
#define DISABLE_SPI				HAL_GPIO_WritePin(SPI1_CS_GPIO_Port, SPI1_CS_Pin, GPIO_PIN_SET)
#define START_SPI_COMM(ch)		{ ENABLE_SPI; HAL_SPI_TransmitReceive_DMA(&hspi1, (uint8_t*)&ACC_TxValue[ch][0], (uint8_t*)&ACC_RxValue[ch][0], 8); }

// Sensor Status
#define DEV_STOP	0x00
#define DEV_IDLE	0x01
#define DEV_RUN		0x02
#define DEV_ERROR	0xFF

// Module Status
#define HW_STOP		0x10
#define HW_NORMAL	0x11
#define HW_WARNING	0x12
#define HW_ERROR	0xFF

/******************************************************************************
					GLOBAL VALIABLES & CONSTANT
*******************************************************************************/
extern uint16_t RotarySwitchValue;
extern uint8_t bErrFlag_ACC[NUM_OF_CH];
extern uint8_t g_NodeID;         // 0~3, read from SW0(PA8)/SW1(PA9)

extern unsigned char FirstScan, FirstScanEnable;

/******************************************************************************
					GLOBAL FUNCTION PROTOTYPES
*******************************************************************************/
extern uint8_t DrdyEventHandler(uint8_t ch, uint16_t prescaler);
/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
