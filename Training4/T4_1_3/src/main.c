/******************************************************************************
*
* DPT Inc. New Employee Training
*   T4_1_3 :  Parallel processing
* (1) Display the number of times pressing the pushSW_0 to LED_0:LED_1
* (2) Control sequential lighting of LED to LED_2:LED_3
*
*------------------------------------------------------------------------------
*
* FileName: main.c
* Name    : TH.Lee
* Date    : 2026.09.08
* UpDate  : 2026.09.08  by TH.Lee
* 
******************************************************************************/
// Define U-CAN board I/O ports and I/O macros
#include "ucanBoard.h"

// === function prototyoe declaration ===
uint16_t countUpSw0(uint16_t,uint16_t);
uint16_t controlSequence(uint16_t,uint16_t);

// Absolute value function macro
#define ABS_FUNC(x) ((x) < 0 ? -(x) : (x))

/******************************************************************************
*
*	Name:		main	main function
*
*	Synopsis:	int main(void)
*
*	Function: 	1. Display the number of times pressing the SW0 to LED_0:LED_1
*				2. Control sequential lighting of LED to LED_2:LED_3
*
******************************************************************************/

int main(void)
{
	uint16_t bufferLed = 0U;

	uint16_t swCurrent;
	uint16_t swPrev;
	
	PortUnusedPinsInit();
	SwPortInit();
	LedPortInit();
	InterruptInit();

	swPrev = InterruptGetSw();
	while (1) {
		swCurrent = InterruptGetSw();										    // Read SW
		bufferLed = countUpSw0(swCurrent, swPrev);					// countUp Prosecc
		bufferLed |= controlSequence(swCurrent, swPrev); 		// controlSequence
		swPrev = swCurrent;																	// Update swPrev by swCurrent

		LedOutput(bufferLed);
	}
}

/******************************************************************************
*
*	Name: countUpSw0 Count up the number of times SW0 is pressed
*
*	Synopsis: uint16_t countUpSw0(uint16_t swCurrent,	uint16_t swPrev)
*
*	Return: the number of times pressing the SW0(max is 3)
*
*	Function: Return the number of times SW0 is pressed
*
******************************************************************************/

uint16_t countUpSw0(uint16_t swCurrent,	uint16_t swPrev)
{
	static uint16_t counter = 0U;

	if(((swCurrent & SW0) == 0U) && ((swPrev & SW0) != 0U)){
		counter++;
		
		if(counter >= 4U){
			counter = 0U;
		}
	}
	
	return counter;
	
}

/******************************************************************************
*
*	Name: controlSequence Control sequential lighting of LED
*
*	Synopsis: uint16_t controlSequence(void)
*
*	Return: the lighting pattern
*
*	Function: 	1. If SW3 is pushed, the following sequence control will be started.
* 				2. The pushing the push SW is disregarded during sequence processing.
* 				3. Return the lighting pattern
*
******************************************************************************/

uint16_t controlSequence(uint16_t swCurrent,	uint16_t swPrev)
{
	typedef enum {
 		Waiting, Period1, Period2, Period3
	} mode_t;

	static mode_t modeSeq = Waiting; 							// sequence mode
	static unsigned int patternSeq = 0U;

	static unsigned int chkCounter1ms; 						// counter for 1ms progress detection
	static int counterPeriod; 										// counter for time progress detection

	int Difference;
	
	Difference = (int)(InterruptGetCounter1ms() - chkCounter1ms);
	
	switch(modeSeq){
		case Waiting:
			if(((swCurrent & SW3) == 0U) && ((swPrev & SW3) != 0U)){
				patternSeq = (PAT_LED3 >> POS_LED0);
				chkCounter1ms = InterruptGetCounter1ms();
				counterPeriod = 0;
				modeSeq = Period1;
			}
			break;
			
		case Period1:
			counterPeriod += Difference;
			chkCounter1ms = InterruptGetCounter1ms();
			
			if(counterPeriod >= 1000){
				patternSeq |= (PAT_LED2 >> POS_LED0);
				counterPeriod = 0;
				chkCounter1ms = InterruptGetCounter1ms();
				modeSeq = Period2;
			}
			break;
			
		case Period2:
			counterPeriod += Difference;
			chkCounter1ms = InterruptGetCounter1ms();
			
			if(counterPeriod >= 2000){
				patternSeq &= ~(PAT_LED2 >> POS_LED0);
				counterPeriod = 0;
				chkCounter1ms = InterruptGetCounter1ms();
				modeSeq = Period3;
			}
			break;
			
		case Period3:
			counterPeriod += Difference;
			chkCounter1ms = InterruptGetCounter1ms();
			
			if(counterPeriod >= 1500){
				patternSeq &= ~(PAT_LED3 >> POS_LED0);
				counterPeriod = 0;
				chkCounter1ms = InterruptGetCounter1ms();
				modeSeq = Waiting;
			}
			break;
			
		default:
			modeSeq = Waiting;
			patternSeq = 0U;
		  counterPeriod = 0;
		  chkCounter1ms = InterruptGetCounter1ms();
		  break;
	}
		
  return patternSeq;
}
