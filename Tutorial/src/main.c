/*************************************************************************************************************
 *
 *	System		Ex055: Program to test the development environment
 *
 *	Copyright (c) 2017 U-CAN, INC.
 *
 *------------------------------------------------------------------------------------------------------------
 *
 *	FileName: main.c
 *
 *************************************************************************************************************/

#include "mcu.h"
#include "drv_gpio.h"

// === define output port for LEDs ===

#define LED		GPIO4
#define LED0	GPIO_Pin_11
#define LED1	GPIO_Pin_12
#define LED2	GPIO_Pin_13
#define LED3	GPIO_Pin_14
#define LEDs	(LED0 | LED1 | LED2 | LED3)

/*++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
 *
 *	Name:		main	main function
 *
 *	Synopsis:	void main(void)
 *
 *	Function:	Turn on LED0-3
 *
 *+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/

int main(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;				// structure for GPIO initialization

	GPIO_InitStructure.GPIO_Pin = LEDs;					// Set bit of port to be used
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;	// Set as push-pull output port

	GPIO_Write(LED, LEDs);								// LED0-3:OFF
	GPIO_Init(LED, &GPIO_InitStructure);				// Initialize the port to be used

	// LED0-3: ON
	GPIO_Write(LED, ~LEDs);

	// endless loop
	while (1) {
	}

}
