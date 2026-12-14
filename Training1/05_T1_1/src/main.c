/******************************************************************************
*
* DPT Inc. New Employee Training
*   T1_1 : LED lights on and off Program
*
*------------------------------------------------------------------------------
*
* FileName: main.c
* Name    : TH.LEE
* Date    : 2026.08.20
* UpDate  : 2026.08.20  by TH.LEE
* 
******************************************************************************/

#include "ucanBoard.h"

// prototype
void init(void);
// void addition(unsigned int period);
unsigned int addition(unsigned int period); // Development problem

/******************************************************************************
*
* Name: main
*
* Synopsis: int main(void)
*
* Function: LED lights on and off
*
******************************************************************************/
int main(void)
{
    // Initialize
    init();

    // Software delay time(ms)
    unsigned int period = 1000;

    // Endless loop
    while(1){
        outp(LED, ~LEDs);       // LED0-3: ON
        delay_ms(period);       // Software delay
        outp(LED, LEDs);        // LED0-3: OFF
        delay_ms(period);       // Software delay

//        addition(period);       // Add 1000 to period
				period = addition(period); // Development problem
    }
}
/******************************************************************************
*
* Name: init
*
* Synopsis: void init(void)
*
* Function: Initialize U-CAN ARM board
*
******************************************************************************/
void init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;              // structure for GPIO initialization
    GPIO_InitStructure.GPIO_Pin = LEDs;               // Set bit of port to be used
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;  // Set as push-pull output port
	  outp(LED,LEDs);                                   // Set the initial value(LED0-3: OFF)
    GPIO_Init(LED,&GPIO_InitStructure);               // Initialize the port to be used
}
/******************************************************************************
*
* Name: addition
*
* Synopsis: void addition(unsigned int period)
*			unsigned int period : period time(ms)
*
* Function: Initialize U-CAN ARM board
*
******************************************************************************/
//void addition(unsigned int period)
unsigned int addition(unsigned int period) // Development problem
{
    period = period + 1000;
	
	return period; // Development problem
}