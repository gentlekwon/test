/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    fdcan.c
  * @brief   This file provides code for the configuration
  *          of the FDCAN instances.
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
/* Includes ------------------------------------------------------------------*/
#include "fdcan.h"

/* USER CODE BEGIN 0 */
#include "digital_io.h"
#include "error_code.h"

// CAN Message ID base values (offset by g_NodeID per sensor module)
// TX: 0x100+NodeID (data), 0x110+NodeID (status)
// RX: 0x200+NodeID (ctrl), 0x210+NodeID (config)
// NodeID 0~3 set by SW0(PA8)/SW1(PA9)
#define CAN_ID_SENSOR_DATA_BASE		0x100	// + NodeID
#define CAN_ID_SENSOR_STATUS_BASE	0x110	// + NodeID
#define CAN_ID_CTRL_CMD_BASE		0x200	// + NodeID
#define CAN_ID_CONFIG_CMD_BASE		0x210	// + NodeID
#define CAN_ID_BROADCAST_CMD		0x2FF	// Global command to all sensors

#define CAN_ID_SENSOR_DATA		(CAN_ID_SENSOR_DATA_BASE   + g_NodeID)
#define CAN_ID_SENSOR_STATUS	(CAN_ID_SENSOR_STATUS_BASE + g_NodeID)
#define CAN_ID_CTRL_CMD			(CAN_ID_CTRL_CMD_BASE      + g_NodeID)
#define CAN_ID_CONFIG_CMD		(CAN_ID_CONFIG_CMD_BASE    + g_NodeID)

static FDCAN_TxHeaderTypeDef TxHeader;
static FDCAN_RxHeaderTypeDef RxHeader;
static uint8_t TxData[8];
static uint8_t RxData[8];
/* USER CODE END 0 */

FDCAN_HandleTypeDef hfdcan1;

/* FDCAN1 init function */
void MX_FDCAN1_Init(void)
{

  /* USER CODE BEGIN FDCAN1_Init 0 */

  /* USER CODE END FDCAN1_Init 0 */

  /* USER CODE BEGIN FDCAN1_Init 1 */

  /* USER CODE END FDCAN1_Init 1 */
  hfdcan1.Instance = FDCAN1;
  hfdcan1.Init.ClockDivider = FDCAN_CLOCK_DIV1;
  hfdcan1.Init.FrameFormat = FDCAN_FRAME_CLASSIC;
  hfdcan1.Init.Mode = FDCAN_MODE_NORMAL;
  hfdcan1.Init.AutoRetransmission = ENABLE;
  hfdcan1.Init.TransmitPause = DISABLE;
  hfdcan1.Init.ProtocolException = DISABLE;
  hfdcan1.Init.NominalPrescaler = 10;
  hfdcan1.Init.NominalSyncJumpWidth = 1;
  hfdcan1.Init.NominalTimeSeg1 = 6;
  hfdcan1.Init.NominalTimeSeg2 = 1;
  hfdcan1.Init.DataPrescaler = 1;
  hfdcan1.Init.DataSyncJumpWidth = 1;
  hfdcan1.Init.DataTimeSeg1 = 1;
  hfdcan1.Init.DataTimeSeg2 = 1;
  hfdcan1.Init.StdFiltersNbr = 2;  // Filter0: node-specific CMD, Filter1: broadcast 0x2FF
  hfdcan1.Init.ExtFiltersNbr = 0;
  hfdcan1.Init.TxFifoQueueMode = FDCAN_TX_FIFO_OPERATION;
  if (HAL_FDCAN_Init(&hfdcan1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN FDCAN1_Init 2 */

  /* USER CODE END FDCAN1_Init 2 */

}

void HAL_FDCAN_MspInit(FDCAN_HandleTypeDef* fdcanHandle)
{

  GPIO_InitTypeDef GPIO_InitStruct = {0};
  RCC_PeriphCLKInitTypeDef PeriphClkInit = {0};
  if(fdcanHandle->Instance==FDCAN1)
  {
  /* USER CODE BEGIN FDCAN1_MspInit 0 */

  /* USER CODE END FDCAN1_MspInit 0 */

  /** Initializes the peripherals clocks
  */
    PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_FDCAN;
    PeriphClkInit.FdcanClockSelection = RCC_FDCANCLKSOURCE_PCLK1;
    if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit) != HAL_OK)
    {
      Error_Handler();
    }

    /* FDCAN1 clock enable */
    __HAL_RCC_FDCAN_CLK_ENABLE();

    __HAL_RCC_GPIOA_CLK_ENABLE();
    /**FDCAN1 GPIO Configuration
    PA11     ------> FDCAN1_RX
    PA12     ------> FDCAN1_TX
    */
    GPIO_InitStruct.Pin = GPIO_PIN_11|GPIO_PIN_12;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    GPIO_InitStruct.Alternate = GPIO_AF9_FDCAN1;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    /* FDCAN1 interrupt Init */
    HAL_NVIC_SetPriority(FDCAN1_IT0_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(FDCAN1_IT0_IRQn);
    HAL_NVIC_SetPriority(FDCAN1_IT1_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(FDCAN1_IT1_IRQn);
  /* USER CODE BEGIN FDCAN1_MspInit 1 */

  /* USER CODE END FDCAN1_MspInit 1 */
  }
}

void HAL_FDCAN_MspDeInit(FDCAN_HandleTypeDef* fdcanHandle)
{

  if(fdcanHandle->Instance==FDCAN1)
  {
  /* USER CODE BEGIN FDCAN1_MspDeInit 0 */

  /* USER CODE END FDCAN1_MspDeInit 0 */
    /* Peripheral clock disable */
    __HAL_RCC_FDCAN_CLK_DISABLE();

    /**FDCAN1 GPIO Configuration
    PA11     ------> FDCAN1_RX
    PA12     ------> FDCAN1_TX
    */
    HAL_GPIO_DeInit(GPIOA, GPIO_PIN_11|GPIO_PIN_12);

    /* FDCAN1 interrupt Deinit */
    HAL_NVIC_DisableIRQ(FDCAN1_IT0_IRQn);
    HAL_NVIC_DisableIRQ(FDCAN1_IT1_IRQn);
  /* USER CODE BEGIN FDCAN1_MspDeInit 1 */

  /* USER CODE END FDCAN1_MspDeInit 1 */
  }
}

/* USER CODE BEGIN 1 */
/**
  * @brief  Configure FDCAN RX filter and start the peripheral
  */
void FDCAN_Config(void)
{
	FDCAN_FilterTypeDef sFilterConfig;

	// Accept node-specific CMD IDs + broadcast (DUAL filter: two exact IDs per filter slot)
	// Filter 0: CTRL_CMD and CONFIG_CMD for this node
	sFilterConfig.IdType = FDCAN_STANDARD_ID;
	sFilterConfig.FilterIndex = 0;
	sFilterConfig.FilterType = FDCAN_FILTER_DUAL;
	sFilterConfig.FilterConfig = FDCAN_FILTER_TO_RXFIFO0;
	sFilterConfig.FilterID1 = CAN_ID_CTRL_CMD;    // 0x200 + NodeID
	sFilterConfig.FilterID2 = CAN_ID_CONFIG_CMD;  // 0x210 + NodeID
	if (HAL_FDCAN_ConfigFilter(&hfdcan1, &sFilterConfig) != HAL_OK)
	{
		Error_Handler();
	}

	// Filter 1: Broadcast CMD (all sensors respond)
	sFilterConfig.FilterIndex = 1;
	sFilterConfig.FilterType = FDCAN_FILTER_DUAL;
	sFilterConfig.FilterID1 = CAN_ID_BROADCAST_CMD;  // 0x2FF
	sFilterConfig.FilterID2 = CAN_ID_BROADCAST_CMD;
	if (HAL_FDCAN_ConfigFilter(&hfdcan1, &sFilterConfig) != HAL_OK)
	{
		Error_Handler();
	}

	// Reject non-matching standard IDs
	// Broadcast 필터 슬롯 추가이므로 StdFiltersNbr=2 필요 → MX_FDCAN1_Init에서 설정됨
	if (HAL_FDCAN_ConfigGlobalFilter(&hfdcan1, FDCAN_REJECT, FDCAN_REJECT, FDCAN_REJECT, FDCAN_REJECT) != HAL_OK)
	{
		Error_Handler();
	}

	// Enable RX FIFO0 new message interrupt
	if (HAL_FDCAN_ActivateNotification(&hfdcan1, FDCAN_IT_RX_FIFO0_NEW_MESSAGE, 0) != HAL_OK)
	{
		Error_Handler();
	}

	// Start FDCAN
	if (HAL_FDCAN_Start(&hfdcan1) != HAL_OK)
	{
		Error_Handler();
	}
}

/**
  * @brief  Send accelerometer data to Main MCU via CAN
  * @param  ch: sensor channel
  */
void FDCAN_SendAccData(uint8_t ch)
{
	TxHeader.Identifier = CAN_ID_SENSOR_DATA;
	TxHeader.IdType = FDCAN_STANDARD_ID;
	TxHeader.TxFrameType = FDCAN_DATA_FRAME;
	TxHeader.DataLength = FDCAN_DLC_BYTES_8;
	TxHeader.ErrorStateIndicator = FDCAN_ESI_ACTIVE;
	TxHeader.BitRateSwitch = FDCAN_BRS_OFF;
	TxHeader.FDFormat = FDCAN_CLASSIC_CAN;
	TxHeader.TxEventFifoControl = FDCAN_NO_TX_EVENTS;
	TxHeader.MessageMarker = 0;

	// Pack latest X, Y, Z (int16_t each) + index_cnt + channel
	int16_t x = XAxisBuf[ch][index_cnt[ch]];
	int16_t y = YAxisBuf[ch][index_cnt[ch]];
	int16_t z = ZAxisBuf[ch][index_cnt[ch]];

	TxData[0] = (uint8_t)(x & 0xFF);
	TxData[1] = (uint8_t)((x >> 8) & 0xFF);
	TxData[2] = (uint8_t)(y & 0xFF);
	TxData[3] = (uint8_t)((y >> 8) & 0xFF);
	TxData[4] = (uint8_t)(z & 0xFF);
	TxData[5] = (uint8_t)((z >> 8) & 0xFF);
	TxData[6] = index_cnt[ch];
	TxData[7] = ch;

	HAL_FDCAN_AddMessageToTxFifoQ(&hfdcan1, &TxHeader, TxData);
}

/**
  * @brief  Send status word to Main MCU via CAN
  */
void FDCAN_SendStatus(void)
{
	TxHeader.Identifier = CAN_ID_SENSOR_STATUS;
	TxHeader.IdType = FDCAN_STANDARD_ID;
	TxHeader.TxFrameType = FDCAN_DATA_FRAME;
	TxHeader.DataLength = FDCAN_DLC_BYTES_4;
	TxHeader.ErrorStateIndicator = FDCAN_ESI_ACTIVE;
	TxHeader.BitRateSwitch = FDCAN_BRS_OFF;
	TxHeader.FDFormat = FDCAN_CLASSIC_CAN;
	TxHeader.TxEventFifoControl = FDCAN_NO_TX_EVENTS;
	TxHeader.MessageMarker = 0;

	TxData[0] = (uint8_t)(StatusWord.WORD & 0xFF);
	TxData[1] = (uint8_t)((StatusWord.WORD >> 8) & 0xFF);
	TxData[2] = (uint8_t)(u16ErrCode & 0xFF);
	TxData[3] = (uint8_t)((u16ErrCode >> 8) & 0xFF);

	HAL_FDCAN_AddMessageToTxFifoQ(&hfdcan1, &TxHeader, TxData);
}

/**
  * @brief  FDCAN RX FIFO0 callback - handles commands from Main MCU
  */
void HAL_FDCAN_RxFifo0Callback(FDCAN_HandleTypeDef *hfdcan, uint32_t RxFifo0ITs)
{
	if((RxFifo0ITs & FDCAN_IT_RX_FIFO0_NEW_MESSAGE) != RESET)
	{
		if (HAL_FDCAN_GetRxMessage(hfdcan, FDCAN_RX_FIFO0, &RxHeader, RxData) != HAL_OK)
		{
			Error_Handler();
		}

		if (RxHeader.Identifier == CAN_ID_CTRL_CMD)
		{
			// Control Word from Main MCU: RxData[0..1] = ControlWord
			ControlWord.WORD = (uint16_t)RxData[0] | ((uint16_t)RxData[1] << 8);
		}
		else if (RxHeader.Identifier == CAN_ID_CONFIG_CMD
		      || RxHeader.Identifier == CAN_ID_BROADCAST_CMD)
		{
			// Configuration command from Main MCU (node-specific or broadcast)
			// RxData[0] = command type
			// RxData[1..] = parameters
			uint8_t cmd = RxData[0];
			switch(cmd)
			{
				case 0x01:	// Set ACC Prescale
					ACC_Prescale = (uint16_t)RxData[1] | ((uint16_t)RxData[2] << 8);
					break;
				case 0x02:	// Set Sensor Op Mode
					Sen_Op_Mode[0] = RxData[1];
					LP_enable[0] = (Sen_Op_Mode[0] == 0) ? 1 : 0;
					HR_Mode[0] = (Sen_Op_Mode[0] == 2) ? 1 : 0;
					break;
				case 0x03:	// Set Full Scale
					Full_Scale_Sel[0] = RxData[1];
					break;
				case 0x10:	// Re-init sensor
					Init_IIS2DH(ACC_SENSOR_1);
					break;
				case 0xFF:	// Fault reset
					Init_IIS2DH(ACC_SENSOR_1);
					MACRO_RESET_ALARM(ACC_SENSOR_1);
					break;
				default:
					break;
			}
		}

		// Re-activate notification
		HAL_FDCAN_ActivateNotification(hfdcan, FDCAN_IT_RX_FIFO0_NEW_MESSAGE, 0);
	}
}
/* USER CODE END 1 */
