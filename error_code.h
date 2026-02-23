
#ifndef __ERROR_CODE_H
#define __ERROR_CODE_H

/* NOTE: This header uses variables from digital_io.h (StatusWord, bErrFlag_ACC, acc_cnt, u16ErrCode).
 * Include digital_io.h BEFORE including this header in your .c files. */

/******************************************************************************
					GLOBAL DATA TYPES AND DEFINES
*******************************************************************************/
// Sensor Interface Error Code (0x30 ~ )
#define ERR_CODE_ACC_INIT_FAIL		0x30
#define ERR_CODE_CABLE_OPEN			0x31
#define ERR_CODE_ACC_OVER_RUN		0x32

// Temperature Error Code (0x40 ~ )
#define ERR_CODE_OVER_TEMPERATURE	0x40


// Macro Functions
#define MACRO_SET_ACC_ALARM(ch, code) {\
	u16ErrCode = (u16ErrCode & 0x00FF) | ((code) << 8);\
	StatusWord.WORD |= 1 << (4 + (ch));\
	bErrFlag_ACC[ch] = 1;\
}

#define MACRO_RESET_ALARM(ch) {\
	u16ErrCode = 0;\
	acc_cnt[ch] = acc_cnt[ch+2] = 0;\
	StatusWord.WORD &= ~(1 << (4 + (ch)));\
	bErrFlag_ACC[ch] = 0;\
}


/******************************************************************************
					GLOBAL VALIABLES & CONSTANT
*******************************************************************************/


/******************************************************************************
					GLOBAL FUNCTION PROTOTYPES
*******************************************************************************/

#endif /* __ERROR_CODE_H */
