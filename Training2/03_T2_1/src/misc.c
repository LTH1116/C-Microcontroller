/*************************************************************************************************************
 *
 *	System		U-CAN Microcomputer board MISC-Library implementation file
 *
 *	Copyright (c) 2017 U-CAN, INC.
 *
 *------------------------------------------------------------------------------------------------------------
 *
 *	FileName: misc.c
 *
 *************************************************************************************************************/

#include "misc.h"

/*++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
 *
 *	Name:		delay_ms	  Software delay in milli second
 *
 *	Synopsis:	void delay_ms(unsigned int period)
 *
 *	Function:	Wait for the value (ms) specified by the argument
 *				However, do not wait when the argument is 0
 *
 *+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/

void delay_ms(unsigned int period)
{
	while (period > 0) {
		delay_us(1000);
		--period;
	}
}
