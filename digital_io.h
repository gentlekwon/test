
#ifndef __DIGITAL_IO_H
#define __DIGITAL_IO_H

#ifdef _DIO_
 #define EXTERN
#else
 #define EXTERN extern
#endif

#include "main.h"
#include "hw_config.h"

/******************************************************************************
					GLOBAL DATA TYPES AND DEFINES
*******************************************************************************/
// Acc. Sensor Interface
#define ACC_SENSOR_1			0x00

// Register Access
#define ACC_REG_READ			0
#define ACC_REG_WRITE			1

// SPI Channel Timeout
#define SPI_CH_TIMO				10	// 1ms * 10 = 10ms (main loop tick-based)
#define ACC_RET_CNT				5 //

// Acc. Sensor Register Address
#define ADDR_STATUS_REG_AUX		0x07	// RO
#define ADDR_OUT_TEMP_L			0x0C	// RO
#define ADDR_OUT_TEMP_H			0x0D	// RO
#define ADDR_INT_CNTR_REG		0x0E	// RO
#define ADDR_WHO_AM_I			0x0F	// RO
#define ADDR_TEMP_CFG_REG		0x1F	// RW
#define ADDR_CTRL_REG1			0x20	// RW
#define ADDR_CTRL_REG2			0x21	// RW
#define ADDR_CTRL_REG3			0x22	// RW
#define ADDR_CTRL_REG4			0x23	// RW
#define ADDR_CTRL_REG5			0x24	// RW
#define ADDR_CTRL_REG6			0x25	// RW
#define ADDR_REFDATA_CPTR		0x26	// RW
#define ADDR_STATUS_REG			0x27	// RO
#define ADDR_OUT_X_L			0x28	// RO
#define ADDR_OUT_X_H			0x29	// RO
#define ADDR_OUT_Y_L			0x2A	// RO
#define ADDR_OUT_Y_H			0x2B	// RO
#define ADDR_OUT_Z_L			0x2C	// RO
#define ADDR_OUT_Z_H			0x2D	// RO
#define ADDR_FIFO_CTRL_REG		0x2E	// RW
#define ADDR_FIFO_SRC_REG		0x2F	// RO
#define ADDR_INT1_CFG			0x30	// RW
#define ADDR_INT1_SRC			0x31	// RO
#define ADDR_INT1_THS			0x32	// RW
#define ADDR_INT1_DURATION		0x33	// RW
#define ADDR_INT2_CFG			0x34	// RW
#define ADDR_INT2_SRC			0x35	// RO
#define ADDR_INT2_THS			0x36	// RW
#define ADDR_INT2_DURATION		0x37	// RW
#define ADDR_CLICK_CFG			0x38	// RW
#define ADDR_CLICK_SRC			0x39	// RO
#define ADDR_CLICK_THS			0x3A	// RW
#define ADDR_TIME_LIMIT			0x3B	// RW
#define ADDR_TIME_LATENCY		0x3C	// RW
#define ADDR_TIME_WINDOW		0x3D	// RW
#define	ADDR_ACT_THS			0x3E	// RW
#define	ADDR_ACT_DUR			0x3F	// RW

typedef struct {
	uint16_t SPI_DATA;
	uint16_t BUF_FULL;
}T_ACC_FLAG;

typedef struct {
	T_ACC_FLAG ACC[NUM_OF_CH];
	
	uint16_t TEST;
	uint16_t SYNC;
	uint16_t SW_RST;
}T_FLAG;

typedef union {
	uint16_t WORD;
	struct {
		unsigned ACC_START_0	:1;
		unsigned 				:3;
		unsigned FAULT_RES_0	:1;
		unsigned 				:3;
		unsigned ACCESS_DONE_0	:1;
		unsigned 				:7;
	}BIT;
}T_CTRL_WORD;

typedef union {
	uint16_t WORD;
	struct {
		unsigned ACC_START_0		:1;
		unsigned 					:3;
		unsigned FAULT_0			:1;
		unsigned					:3;
		unsigned BUF_FULL_0			:1;
		unsigned 					:3;
		unsigned DATA_INVALID_0		:1;
		unsigned 					:1;
		unsigned DEV_FAULT			:1;
		unsigned ALIVE				:1;
	}BIT;
}T_STS_WORD;

typedef struct {
	uint8_t	WHO_I_AM;
	union {
		uint8_t BYTE_C[22];
		struct {
			uint8_t	temp_cfg;
			uint8_t ctrl1;
			uint8_t ctrl2;
			uint8_t ctrl3;
			uint8_t ctrl4;
			uint8_t ctrl5;
			uint8_t ctrl6;
			uint8_t ref_cap;
			uint8_t fifo_ctrl;
			uint8_t int1_cfg;
			uint8_t int1_ths;
			uint8_t int1_drn;
			uint8_t int2_cfg;
			uint8_t int2_ths;
			uint8_t int2_dur;
			uint8_t click_cfg;
			uint8_t click_ths;
			uint8_t time_limit;
			uint8_t time_latency;
			uint8_t time_window;
			uint8_t act_ths;
			uint8_t act_dur;
		} REG;
	};
	
	union {
		uint8_t BYTE_A[22];
		struct {
			uint8_t	temp_cfg;
			uint8_t ctrl1;
			uint8_t ctrl2;
			uint8_t ctrl3;
			uint8_t ctrl4;
			uint8_t ctrl5;
			uint8_t ctrl6;
			uint8_t ref_cap;
			uint8_t fifo_ctrl;
			uint8_t int1_cfg;
			uint8_t int1_ths;
			uint8_t int1_drn;
			uint8_t int2_cfg;
			uint8_t int2_ths;
			uint8_t int2_dur;
			uint8_t click_cfg;
			uint8_t click_ths;
			uint8_t time_limit;
			uint8_t time_latency;
			uint8_t time_window;
			uint8_t act_ths;
			uint8_t act_dur;
		} ADDR;
	};
} T_CFG_REG;

/******************************************************************************
					GLOBAL VALIABLES & CONSTANT
*******************************************************************************/
EXTERN T_FLAG Flag;
EXTERN T_CFG_REG IIS2DH_REG[NUM_OF_CH];
EXTERN T_CTRL_WORD ControlWord;
EXTERN T_STS_WORD StatusWord;
EXTERN uint8_t index_cnt[NUM_OF_CH];
EXTERN uint8_t led_state[NUM_OF_CH+1];
EXTERN int16_t XAxisBuf[NUM_OF_CH][ACC_BUF_DEPTH], YAxisBuf[NUM_OF_CH][ACC_BUF_DEPTH], ZAxisBuf[NUM_OF_CH][ACC_BUF_DEPTH];
EXTERN uint16_t acc_cnt[4], ACC_Prescale, ACC_Mode;
EXTERN uint16_t Sen_Op_Mode[NUM_OF_CH], HR_Mode[NUM_OF_CH], LP_enable[NUM_OF_CH], Full_Scale_Sel[NUM_OF_CH];
EXTERN uint16_t u16ErrCode;

/******************************************************************************
					GLOBAL FUNCTION PROTOTYPES
*******************************************************************************/
EXTERN uint8_t Init_IIS2DH(uint8_t ch);
EXTERN uint8_t ACC_RegAccess(uint8_t ch, uint8_t rw, uint8_t address, uint8_t *data);
EXTERN void CmdAccSensor(uint8_t ch);

#undef EXTERN

#endif /* __DIGITAL_IO_H */
