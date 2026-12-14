/******************************************************************************
*
* DPT Inc. New Employee Training
*   T4_1_1 :  Blink the LED0(with SysTick interrupt)
*			  U-CAN ARM board interrupt implementation file
*
*------------------------------------------------------------------------------
*
*	FileName:	interrupt.c
*
******************************************************************************/

#include "interrupt.h"
#include "port.h"

static uint16_t bufferLed = LEDs ^ PAT_LED0;		// inactive data except LED0
static int counter1s = 0;

/******************************************************************************
*
*	Name:		InterruptInit		Initialize interrupt
*
*	Synopsis:	void InterruptInit(void)
*
*	Function:	1. Initialize interrupt of SysTick timer as a 1ms interval timer
*				2. Stop here if an error occurs
*
******************************************************************************/

void InterruptInit(void)
{
	if (SysTick_Config(SystemCoreClock / 1000)) {	// Set the SysTick timer as a 1ms interval timer
		while (1)									// Stop here if an error occurs
			;
	}
}

/******************************************************************************
*
*	Name:		SysTick_Handler
*
*	Synopsis:	void SysTick_Handler(void)
*
*	Function:	Blink LED0 every 1s
*
******************************************************************************/

void SysTick_Handler(void)
{
	if (++counter1s >= 1000) {					// every 1s
		bufferLed ^= PAT_LED0;					// Update the display pattern
		counter1s = 0;
	}
}

uint16_t GetBufferLed(void)
{
    return bufferLed;
}