/*************************************************************************************************************
 *
 *	System		U-CAN ARMboard port control implementation file
 *
 *	Copyright (c) 2017 U-CAN, INC.
 *
 *------------------------------------------------------------------------------------------------------------
 *
 *	FileName: port.c
 *
 *************************************************************************************************************/

#include "misc.h"
#include "port.h"

// static variables
static uint16_t bufPort[14];		// for port 0..E

/*++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
 *
 *	Name:		PortUnusedPinsInit	  Initialize unused pins
 *
 *	Synopsis:	void PortUnusedPinsInit(void)
 *
 *	Function:	Set unused pins as output port and output 'H'
 *
 *+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/

void PortUnusedPinsInit(void)
{
	PortOutputInit(GPIO0, UNUSED_PINs0, UNUSED_PINs0);
	PortOutputInit(GPIO1, UNUSED_PINs1, UNUSED_PINs1);
	PortOutputInit(GPIO2, UNUSED_PINs2, UNUSED_PINs2);
	PortOutputInit(GPIO3, UNUSED_PINs3, UNUSED_PINs3);
	PortOutputInit(GPIO4, UNUSED_PINs4, UNUSED_PINs4);
	PortOutputInit(GPIO5, UNUSED_PINs5, UNUSED_PINs5);
	PortOutputInit(GPIO6, UNUSED_PINs6, UNUSED_PINs6);
	PortOutputInit(GPIO8, UNUSED_PINs8, UNUSED_PINs8);
}

/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
 *
 *	Name:		PortInputInit	   Initialize input ports
 *
 *	Synopsis:	void PortInputInit(uint8_t GPIOx, uint16_t PortBits)
 *
 *	Function:	Initialize input ports
 *
 *	Logic:		1. Set the bit(s) of port to be used
 *				2. Set as input port with pull-up resistor
 *				3. Finaly, initialize the port to be used
 *
 *++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/

void PortInputInit(uint8_t GPIOx, uint16_t PortBits)
{
	GPIO_InitTypeDef GPIO_InitStructure;				// structure for GPIO initialization

	GPIO_InitStructure.GPIO_Pin = PortBits;				// Set the bit(s) of port to be used
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;		// Set as input port with pull-up resistor

	GPIO_Init(GPIOx, &GPIO_InitStructure);				// Initialize the port to be used
}

/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
 *
 *	Name:		PortOutputInit		Initialize output ports
 *
 *	Synopsis:	void PortOutputInit(uint8_t GPIOx, uint16_t PortVal, uint16_t PortMask)
 *
 *	Function:	Initialize output ports
 *
 *	Logic:		1. Initialize the port buffer
 *				2. Set the bit(s) of port to be used
 *				3. Set push-pull output
 *				4. First, outoput inactive data
 *				5. Finaly, initialize the port to be used
 *
 *++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/

void PortOutputInit(uint8_t GPIOx, uint16_t PortVal, uint16_t PortMask)
{
	GPIO_InitTypeDef GPIO_InitStructure;				// structure for GPIO initialization

	bufPort[GPIOx]	= PortMask;

	GPIO_InitStructure.GPIO_Pin = PortMask;				// Set the bit(s) of port to be used
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;	// Set push-pull output

	outp(GPIOx, PortVal & PortMask);					// First, outoput inactive data
	GPIO_Init(GPIOx, &GPIO_InitStructure);				// Initialize the port to be used
}

/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
 *
 *	Name:		PortUpdate		Update only the masked bits of the port
 *
 *	Synopsis:	void PortUpdate(uint8_t GPIOx, uint16_t PortVal, uint16_t PortMask)
 *
 *	Function:	Update only the masked bits of the port
 *
 *	Logic:		1. Clear the masked bit of the port's buffer
 *				2. Logically OR the masked bit and update the port's buffer
 *				3. Output the result 
 *
 *++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/

void PortUpdate(uint8_t GPIOx, uint16_t PortVal, uint16_t PortMask)
{
	bufPort[GPIOx] &= ~PortMask;						// Clear the masked bit of the port's buffer
	bufPort[GPIOx] |= (PortVal & PortMask);				// Logically OR the masked bit and update data

	outp(GPIOx, bufPort[GPIOx]);
}
