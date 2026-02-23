
/******************************************************************************
// Company: Movensys
// Engineer: Dominic, DONGHYUK KWON
// Create Date: 2026/02/20
// Project Name: BHY-DAQ-3AX
// Target Devices: STM32G431KBU3
// Tool Versions: STM32CubeIDE Version: 2.0.0
// Description: device_init.c
******************************************************************************/

#define _DEVICEINIT_
#include "main.h"
#include "digital_io.h"
#include "error_code.h"
#include "adc.h"

/******************************************************************************
					LOCAL DATA TYPES AND DEFINES
*******************************************************************************/


/******************************************************************************
					LOCAL VALIABLES & CONSTANT
*******************************************************************************/


/******************************************************************************
					LOCAL FUNCTION PROTOTYPES
*******************************************************************************/

void DataRefresh(void)
{
	START_SPI_COMM(ACC_SENSOR_1);
}

void GPIO_OutputLevelConfig(void)
{
	HAL_GPIO_WritePin(SPI1_CS_GPIO_Port, SPI1_CS_Pin, GPIO_PIN_SET);	// SPI1_CS High (deselected)
}

void Init_Variables(void)
{
	int i, ch;

	for(i=0; i<4; i++) {
		acc_cnt[i] = 0;
	}

	for(ch=0; ch<NUM_OF_CH; ch++) {
		for(i=0; i<ACC_BUF_DEPTH; i++)	XAxisBuf[ch][i] = YAxisBuf[ch][i] = ZAxisBuf[ch][i] = 0;
		for(i=0; i<8; i++)				ACC_TxValue[ch][i] = ACC_RxValue[ch][i] = 0;
		ACC_TxValue[ch][0] = 0xE7;	// Read + Multi-byte + STATUS_REG(0x27)

		Flag.ACC[ch].SPI_DATA = Flag.ACC[ch].BUF_FULL = 0;
		index_cnt[ch] = 0;
		bErrFlag_ACC[ch] = 0;
		led_state[ch] = DEV_STOP;
	}

	led_state[NUM_OF_CH] = HW_NORMAL;
	ACC_Prescale = 0;
	u16ErrCode = 0;
	ControlWord.WORD = 0;
	StatusWord.WORD = 0;

	Flag.TEST = Flag.SYNC = Flag.SW_RST = 0;

	// Read Node ID from SW0(PA8) and SW1(PA9) dip switches (active HIGH)
	g_NodeID  = (HAL_GPIO_ReadPin(SW0_GPIO_Port, SW0_Pin) != GPIO_PIN_RESET) ? 0x1 : 0x0;
	g_NodeID |= (HAL_GPIO_ReadPin(SW1_GPIO_Port, SW1_Pin) != GPIO_PIN_RESET) ? 0x2 : 0x0;

	GPIO_OutputLevelConfig();
    //Calculate_VtgLevel4SwitchInput();
}

void Init_Accelerometer(void)
{
	uint8_t ch;

	for(ch=0; ch<NUM_OF_CH; ch++) {
		if(!bErrFlag_ACC[ch]) {
			led_state[ch] = DEV_IDLE;
			Init_IIS2DH(ch);
		}
		else {
			led_state[ch] = DEV_ERROR;
			MACRO_SET_ACC_ALARM(ch, ERR_CODE_CABLE_OPEN);
		}
	}

	ACC_Prescale = 0;
	ACC_Mode = 0;
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
