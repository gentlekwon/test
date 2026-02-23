
/******************************************************************************
// Company: Movensys
// Engineer: Dominic, DONGHYUK KWON
// Create Date: 2026/02/20
// Project Name: BHY-DAQ-3AX
// Target Devices: STM32G431KBU3
// Tool Versions: STM32CubeIDE Version: 2.0.0
// Description: digital_io.c
******************************************************************************/

#define _DIO_
#include "digital_io.h"
#include "error_code.h"
#include "spi.h"


/******************************************************************************
					LOCAL DATA TYPES AND DEFINES
*******************************************************************************/


/******************************************************************************
					LOCAL VALIABLES & CONSTANT
*******************************************************************************/


/******************************************************************************
					LOCAL FUNCTION PROTOTYPES
*******************************************************************************/
void Init_RegVariables(uint8_t ch)
{
	IIS2DH_REG[ch].ADDR.temp_cfg 	= ADDR_TEMP_CFG_REG;
	IIS2DH_REG[ch].ADDR.ctrl1 		= ADDR_CTRL_REG1;
	IIS2DH_REG[ch].ADDR.ctrl2		= ADDR_CTRL_REG2;
	IIS2DH_REG[ch].ADDR.ctrl3		= ADDR_CTRL_REG3;
	IIS2DH_REG[ch].ADDR.ctrl4		= ADDR_CTRL_REG4;
	IIS2DH_REG[ch].ADDR.ctrl5		= ADDR_CTRL_REG5;
	IIS2DH_REG[ch].ADDR.ctrl6		= ADDR_CTRL_REG6;
	IIS2DH_REG[ch].ADDR.ref_cap		= ADDR_REFDATA_CPTR;
	IIS2DH_REG[ch].ADDR.fifo_ctrl	= ADDR_FIFO_CTRL_REG;
	IIS2DH_REG[ch].ADDR.int1_cfg	= ADDR_INT1_CFG;
	IIS2DH_REG[ch].ADDR.int1_ths	= ADDR_INT1_THS;
	IIS2DH_REG[ch].ADDR.int1_drn	= ADDR_INT1_DURATION;
	IIS2DH_REG[ch].ADDR.int2_cfg	= ADDR_INT2_CFG;
	IIS2DH_REG[ch].ADDR.int2_ths	= ADDR_INT2_THS;
	IIS2DH_REG[ch].ADDR.int2_dur	= ADDR_INT2_DURATION;
	IIS2DH_REG[ch].ADDR.click_cfg	= ADDR_CLICK_CFG;
	IIS2DH_REG[ch].ADDR.click_ths	= ADDR_CLICK_THS;
	IIS2DH_REG[ch].ADDR.time_limit	= ADDR_TIME_LIMIT;
	IIS2DH_REG[ch].ADDR.time_latency= ADDR_TIME_LATENCY;
	IIS2DH_REG[ch].ADDR.time_window	= ADDR_TIME_WINDOW;
	IIS2DH_REG[ch].ADDR.act_ths		= ADDR_ACT_THS;
	IIS2DH_REG[ch].ADDR.act_dur		= ADDR_ACT_DUR;
	
	// Default: Normal mode (LP=0, HR=0)
	LP_enable[ch] = 0;
	HR_Mode[ch] = 0;
	Full_Scale_Sel[ch] = 0;	// +/-2g
	
	IIS2DH_REG[ch].REG.temp_cfg		= 0x00;
	IIS2DH_REG[ch].REG.ctrl1		= 0x97 | (LP_enable[ch] << 3);
	IIS2DH_REG[ch].REG.ctrl2		= 0x00;
	IIS2DH_REG[ch].REG.ctrl3		= 0x10;
	IIS2DH_REG[ch].REG.ctrl4		= (Full_Scale_Sel[ch] << 4) | (HR_Mode[ch] << 3);
	IIS2DH_REG[ch].REG.ctrl5		= 0x40;
	IIS2DH_REG[ch].REG.ctrl6		= 0x00;
	IIS2DH_REG[ch].REG.ref_cap		= 0x00;
	IIS2DH_REG[ch].REG.fifo_ctrl	= 0x00;
	IIS2DH_REG[ch].REG.int1_cfg		= 0x00;
	IIS2DH_REG[ch].REG.int1_ths		= 0x00;
	IIS2DH_REG[ch].REG.int1_drn		= 0x01;
	IIS2DH_REG[ch].REG.int2_cfg		= 0x00;
	IIS2DH_REG[ch].REG.int2_ths		= 0x00;
	IIS2DH_REG[ch].REG.int2_dur		= 0x00;
	IIS2DH_REG[ch].REG.click_cfg	= 0x00;
	IIS2DH_REG[ch].REG.click_ths	= 0x00;
	IIS2DH_REG[ch].REG.time_limit	= 0x00;
	IIS2DH_REG[ch].REG.time_latency	= 0x00;
	IIS2DH_REG[ch].REG.time_window	= 0x00;
	IIS2DH_REG[ch].REG.act_ths		= 0x00;
	IIS2DH_REG[ch].REG.act_dur		= 0x00;
}

uint8_t Init_IIS2DH(uint8_t ch)
{
	uint8_t i, byte;
	
	Init_RegVariables(ch);
	for(i=0; i<22; i++) {
		ACC_RegAccess(ch, ACC_REG_WRITE, IIS2DH_REG[ch].BYTE_A[i], &IIS2DH_REG[ch].BYTE_C[i]);
	}

	for(i=0; i<22; i++) {
		ACC_RegAccess(ch, ACC_REG_READ, IIS2DH_REG[ch].BYTE_A[i], &byte);
		if(IIS2DH_REG[ch].BYTE_C[i] != byte) {
			MACRO_SET_ACC_ALARM(ch, ERR_CODE_ACC_INIT_FAIL);
			return 1;
		}
	}
	return 0;
}

/* Blocking Sequence Function */
uint8_t ACC_RegAccess(uint8_t ch, uint8_t rw, uint8_t address, uint8_t *data)
{
	uint8_t MosiByte[2], MisoByte[2] = {0x00, 0x00};
	
	MosiByte[0] = (rw)? address&0x3F	: address|0x80;
	MosiByte[1] = (rw)? *data			: 0x00;
	
	ENABLE_SPI;

	HAL_SPI_TransmitReceive(&hspi1, (uint8_t*)MosiByte, (uint8_t*)MisoByte, 2, 5000);

	DISABLE_SPI;
	
	*data = (rw)? *data	: MisoByte[1];
	return HAL_OK;
}

void CmdAccSensor(uint8_t ch)
{
	if((ControlWord.WORD>>ch)&0x1) {
		led_state[ch] = DEV_RUN;
		StatusWord.WORD |= 0x1<<ch;
	}
	else {
		led_state[ch] = DEV_IDLE;
		StatusWord.WORD &= ~(0x1<<ch);
	}
	
	if(Flag.ACC[ch].SPI_DATA) {
		Flag.ACC[ch].SPI_DATA = 0;
		acc_cnt[ch] = acc_cnt[ch+2] = 0;
	}
	else {
		if(++acc_cnt[ch] > 65530)	acc_cnt[ch] = 65530;
	}
	
	if(bErrFlag_ACC[ch]) {
		led_state[ch] = DEV_ERROR;
		StatusWord.WORD &= ~(0x1<<ch);
	}
	else {
		if(acc_cnt[ch] > SPI_CH_TIMO) {
			if(++acc_cnt[ch+2] > ACC_RET_CNT) {
				acc_cnt[ch+2] = ACC_RET_CNT;
				led_state[ch] = DEV_ERROR;
			}
			else {
				START_SPI_COMM(ch);
			}
		}
	}
}
