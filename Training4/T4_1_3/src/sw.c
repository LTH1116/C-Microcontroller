/*************************************************************************************************************
 *
 *	System		U-CAN ARM board pushSW implementation file
 *
 *	Copyright (c) 2017 U-CAN, INC.
 *
 *------------------------------------------------------------------------------------------------------------
 *
 *	FileName: sw.c
 *
 *************************************************************************************************************/

#include "sw.h"
#include "port.h"
#include "interrupt.h"

/*++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
 *
 *	Name:		swPortInit	  Initialize the SW port
 *
 *	Synopsis:	void swPortInit(void)
 *
 *	Function:	Set SW ports as input port with pull-up resistor
 *
 *+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/

void SwPortInit(void)
{
	PortInputInit(SW, SWs);
}

/*++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
 *
 *	Name:		SwGet	Get the reliable data of push SWs
 *
 *	Synopsis:	uint16_tSwGet(void)
 *
 *	Function:	Return the reliable data of push SWs confirmed by timer interrupt
 *
 *	Return:		the reliable data of push SWs
 *
 *+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/

uint16_t SwGet(void)
{
	return InterruptGetSw();
}
