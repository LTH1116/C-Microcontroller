/******************************************************************************
*
* DPT Inc. New Employee Training
*   T3_1_3 :  Exercises with pointer and address
*
*------------------------------------------------------------------------------
*
* FileName: main.c
* Name    : TH.LEE
* Date    : 2026.08.25
* UpDate  : 2026.08.25  by TH.LEE
* 
******************************************************************************/
// Define U-CAN board I/O ports and I/O macros
#include "ucanBoard.h"

// prototypes
void	init(void); 					// Initialize U-CAN ARM board & variable
int		SW_read(void);					// Switch Read Process

// LED Lighting pattern
int LED_pattern_data[4][7] = {

	// Sw0_on Pattern  LED 0-1-2-3-4
	{LEDs,~LED0,~LED1,~LED2,~LED3},	
	
	// Sw1_on Pattern  LED 4-3-2-1-0
	{~LED3,~LED2,~LED1,~LED0,LEDs},

	// Sw2_on Pattern  LED 4-43-32-21-1-0
	{___,___,___,___,___,___,___},

	// Sw3_on Pattern  LED 0-1-12-123-234-34-4
	{___,___,___,___,___,___,___} 	
};

int array_index[4]={___,___,___,6};		// Array index

/******************************************************************************
*
*	Name:		main	main function
*
*	Synopsis:	int main(void)
*
* Function: Main of LED On/Off Prosess 
*
******************************************************************************/

int main(void)
{
	int sw;
	int i; 					// Loop index;
	int *tabel_address;		// Read pointer
	int Table_max;			// Max of Current table 
	int Save_sw;			// Current table
		
	// initialize
	init();									// initialize

	i = 0;
	tabel_address = LED_pattern_data[0];
	Table_max = 0;
	Save_sw = 0;
	
	// endless loop
	while (1) {
		sw = SW_read();						// Read Switch
		if (________)						// Switch off
		{
			tabel_address =  __________;
			Table_max = __________;
			i =  __________;
			Save_sw =  __________;
		}
		outp(LED,*tabel_address);			// LED Lighting
		// Next Address
		if ( __________){					// Table_max?
			tabel_address =  __________;
			i =  __________;
		} else{
			tabel_address++;					// Next Address
			i++;
		}
		delay_ms(500); 								// Wait 500msec
	}
}
/******************************************************************************
*
*	Name:		init	Bord Initialize function
*
*	Synopsis:	int init(init)
*
* Function: Initialize U-CAN ARM board
*
******************************************************************************/
void init(void)
{
	// Initialize unused pins
	PortUnusedPinsInit();
	// Initialize SW
	PortInputInit(SW, SWs);
	// Initialize LED
	outp(LED,LEDs);									// LED all Off
	PortOutputInit(LED,LEDs,LEDs);
}

/******************************************************************************
*
*	Name: SW_read
*
* Synopsis: int SW_read(void)
*		return -1/SW_off , 0/SW1_on  , 1/SW2_on  , 2/SW3_on  , 3/SW4_on  
*
* Function: Switch Read Process
*
******************************************************************************/
int SW_read()
{
	uint16_t swVal = 0U; 							// SW0-3 status value

	swVal = inp(SW) & SWs; 							// Get SW0-3 status

	if ((swVal & PAT_SW0) == 0U) { 					// SW0:ON
		return 0;
	}


		__________					// SW1:ON



		__________					// SW2:ON



		__________					// SW3:ON



	return __________;
}
