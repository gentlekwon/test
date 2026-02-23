
#ifndef __DEVICE_INIT_H
#define __DEVICE_INIT_H

#ifdef _DEVICEINIT_
 #define EXTERN
#else
 #define EXTERN extern
#endif

#include "main.h"

/******************************************************************************
					GLOBAL FUNCTION PROTOTYPES
*******************************************************************************/
EXTERN void DataRefresh(void);
EXTERN void GPIO_OutputLevelConfig(void);
EXTERN void Init_Variables(void);
EXTERN void Init_Accelerometer(void);

#undef EXTERN

#endif /* __DEVICE_INIT_H */
