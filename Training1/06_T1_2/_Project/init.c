/******************************************************************************
*
* DPT Inc. New Employee Training
*   T1_2 : Led Shift Program
*
*------------------------------------------------------------------------------
*
* FileName: init.c
* Name    : TH.LEE
* Date   	: 2026.08.21
* UpDate  : 2026.09.14 by TH.Lee
* 
******************************************************************************/

#include "ucanBoard.h"

/******************************************************************************
*
* Name: init
*
* Synopsis: void init(void)
*
*	Function:	initialize
*
******************************************************************************/ 
void init(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;               // structure for GPIO initialization
	
	GPIO_InitStructure.GPIO_Pin = LEDs;                // Set bit of port to be used
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;   // Set as push-pull output port
	
	outp(LED,0xFFFF);
	
	GPIO_Init(LED, &GPIO_InitStructure);               // Initialize the port to be used
}