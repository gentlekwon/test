
#ifndef __ADC_H
#define __ADC_H

#ifdef _ADC_
 #define EXTERN
#else
 #define EXTERN extern
#endif

#include "main.h"

/******************************************************************************
					GLOBAL FUNCTION PROTOTYPES
*******************************************************************************/
EXTERN void Calculate_VtgLevel4SwitchInput(void);

#undef EXTERN

#endif /* __ADC_H */