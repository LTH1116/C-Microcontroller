/******************************************************************************
*
* DPT Inc. New Employee Training
*   T2_1 : LED lights on and off using Array Program
*
*------------------------------------------------------------------------------
*
* FileName: main.c
* Name    : TH.LEE
* Date    : 2026.08.21
* UpDate  : 2020.08.21  by TH.LEE
* 
******************************************************************************/
#include <stdio.h>
#include "ucanBoard.h"

// protetype
void init(void);
/******************************************************************************
*
* Name: main
*
* Synopsis: int main(void)
*
* Function: LED lights on and off using Array
*
******************************************************************************/
int main(void){
	
	// Initialize Array
	unsigned int numbers[] = {10,1,23,200,123};
	// Initialize Aerray position
	unsigned int index = 0;
	//Softwere delay time(ms)
	unsigned int period = 1000;
	
//	unsigned target = 0;
	
	//Intialize
	init();

/* Array rearrangement code
	int n = sizeof(numbers) / sizeof(numbers[0]);
	
	//sort
	for(int i=0; i < n-1; i++){
		for(int j=n-1; j>i; j--){
			if(numbers[j-1] > numbers[j]){
				int tmp = numbers[j];
				numbers[j] = numbers[j-1];
				numbers[j-1] = tmp;
			}
		}
	}
*/

	//endless loop
		while(1){
/*
		if(index == 4){
			target = numbers[index] + numbers[0];
		}
		else{
			target = numbers[index] + numbers[index+1];
		}
*/
		if((numbers[index] % 2) == 1){    // EVEN? -> OD
			outp(LED,~LED0);                // LED0 : ON
		}
		else{                             // OD? -> EVEN
			outp(LED,~LED1);                // LED1 : ON
		}
		delay_ms(period);                 // Software delay
		outp(LED,LEDs);                   // LED0-3 : OFF
		delay_ms(period);                 // Software delay
		
		index++;
		if(index >= ARRAY_SIZE(numbers)){	// Index is greater than or equal to the size of array
			index=0;
		}
	}
/*
	// main()2-1 TEST
	nop();
*/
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
	GPIO_InitTypeDef GPIO_InitStructure;             //structure for GPIO initialization
	GPIO_InitStructure.GPIO_Pin = LEDs;              //Set bit of port to be used
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP; //Set as push-pull output port
	outp(LED,LEDs);                                  //Set the initial value(LED0-3: OFF)
	GPIO_Init(LED, &GPIO_InitStructure);             //Initialize the port to be used
}
