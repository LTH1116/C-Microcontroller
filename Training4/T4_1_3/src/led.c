/*************************************************************************************************************
 *
 *	System		U-CAN ARM board led implementation file
 *
 *	Copyright (c) 2017 U-CAN, INC.
 *
 *------------------------------------------------------------------------------------------------------------
 *
 *	FileName: led.c
 *
 *************************************************************************************************************/

#include "led.h"
#include "port.h"

/*++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
 *
 *	Name:		LedPortInit	   Initialize the LED port
 *
 *	Synopsis:	void LedPortInit(void)
 *
 *	Function:	Set LED ports as output port with push-pull output
 *
 *+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/

void LedPortInit(void)
{
	PortOutputInit(LED, LEDs, LEDs);
}

/*++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
 *
 *	Name:		LedOutput	 Output the data to LEDs
 *
 *	Synopsis:	void LedOutput(uint16_t data)
 *
 *	Function:	Output the data to LEDs
 *
 *+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/

void LedOutput(uint16_t data)
{
	PortUpdate(LED, ~data << POS_LED0, LEDs);
}
