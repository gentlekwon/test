
/******************************************************************************
// Company: Movensys
// Engineer: Dominic, DONGHYUK KWON
// Create Date: 2026/02/20
// Project Name: BHY-DAQ-3AX
// Target Devices: STM32G431KBU3
// Tool Versions: STM32CubeIDE Version: 2.0.0
// Description: adc.c
******************************************************************************/

#define _ADC_
#include "main.h"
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

void Calculate_VtgLevel4SwitchInput(void)
{
	float		R1, R2, R3, R4, Rf, Rp;
	uint16_t	iTmp[16];
	
	R1 = 68.f;
	R2 = 39.f;
	R3 = 20.f;
	R4 = 10.f;
	Rf = 6.8f;

	iTmp[0] = 4096;
	iTmp[1] = (uint16_t)((R1 / (Rf+R1))*4096);
	iTmp[2] = (uint16_t)((R2 / (Rf+R2))*4096);
	Rp = R1*R2/(R1+R2);
	iTmp[3] = (uint16_t)((Rp / (Rf+Rp))*4096);
	iTmp[4] = (uint16_t)((R3 / (Rf+R3))*4096);
	Rp = R1*R3/(R1+R3);
	iTmp[5] = (uint16_t)((Rp / (Rf+Rp))*4096);
	Rp = R2*R3/(R2+R3);
	iTmp[6] = (uint16_t)((Rp / (Rf+Rp))*4096);
	Rp = (R1*R2*R3)/(R1*R2+R1*R3+R2*R3);
	iTmp[7] = (uint16_t)((Rp / (Rf+Rp))*4096);
	iTmp[8] = (uint16_t)((R4 / (Rf+R4))*4096);
	Rp = R1*R4/(R1+R4);
	iTmp[9] = (uint16_t)((Rp / (Rf+Rp))*4096);
	Rp = R2*R4/(R2+R4);
	iTmp[10] = (uint16_t)((Rp / (Rf+Rp))*4096);
	Rp = (R1*R2*R4)/(R1*R2+R1*R4+R2*R4);
	iTmp[11] = (uint16_t)((Rp / (Rf+Rp))*4096);
	Rp = (R3*R4)/(R3+R4);
	iTmp[12] = (uint16_t)((Rp / (Rf+Rp))*4096);
	Rp = (R1*R3*R4)/(R1*R3+R1*R4+R3*R4);
	iTmp[13] = (uint16_t)((Rp / (Rf+Rp))*4096);
	Rp = (R2*R3*R4)/(R2*R3+R2*R4+R3*R4);
	iTmp[14] = (uint16_t)((Rp / (Rf+Rp))*4096);
	Rp = (R1*R2*R3*R4)/(R1*R2*R3 + R1*R2*R4 + R1*R3*R4 + R2*R3*R4);
	iTmp[15] = (uint16_t)((Rp / (Rf+Rp))*4096);

	for (int i=0; i<15; i++) {
		SW_ADC_VAL[i] = (iTmp[i] + iTmp[i+1]) >> 1;
	}
}
