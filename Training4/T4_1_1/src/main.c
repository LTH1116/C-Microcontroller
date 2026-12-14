/******************************************************************************
*
* DPT Inc. New Employee Training
*   T4_1_1 :  Blink the LED0(with SysTick interrupt)
*
*------------------------------------------------------------------------------
*
* FileName: main.c
* Name    :  H.Fukunaga
* Date    : 2020.04.25
* UpDate  : 2020.xx.xx  by X.Yaaa
* 
******************************************************************************/
// Define U-CAN board I/O ports and I/O macros
#include "ucanBoard.h"

/******************************************************************************
*
*	Name:		main	main function
*
*	Synopsis:	int main(void)
*
*	Function:	Blink the LED0 with SysTick interrupt
*
******************************************************************************/

int main(void)
{
	uint16_t bufferLed = LEDs;				// inactive data

	PortUnusedPinsInit();					// Initialize unused pins
	LedPortInit();							// Initialize LED 
	bufferLed ^= PAT_LED0;					// Initialize the display pattern(active data)
	PortUpdate(LED, bufferLed, PAT_LED0);	
	
	InterruptInit();						// Initialize Interrupt

	while (1) {								// Blink LED0 every 1s in the interrupt progtam
		;
	}
}
