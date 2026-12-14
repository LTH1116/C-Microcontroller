/******************************************************************************
*
* DPT Inc. New Employee Training
*   T1_2 : Led Shift Program
*
*------------------------------------------------------------------------------
*
* FileName: main.c
* Name    : TH.LEE
* Date   	: 2026.08.21
* UpDate  : 2026.09.14 by TH.Lee
* 
******************************************************************************/
#include "ucanBoard.h"

#define LED_POS_INIT          PAT_LED3  // Initial position of LED position
#define LED_POS_RESTART       PAT_LED0  // LED position restart position
#define LED_LEFT_SHIFT_BIT    1U        // Bit shift left
#define LOOP_DELAY_TIME       500U      // Update cycle Time

static int16_t Global_Led_Pos;          // Keep current LED position

void init(void);
int16_t led_shift(int16_t led_pos);
void led_disp(int16_t led_pos);

/******************************************************************************
*
* Name: main
*
* Synopsis: int main(void)
*
*	Function:	main function
*
******************************************************************************/ 
int main(void)
{
	int16_t led_pos;
	
	init();                      // initialze
	
	led_pos = LED_POS_INIT;
	
	while(1){                    // Loop

//		led_shift();               // LED position shift processing
		led_pos = led_shift(led_pos);
		
		led_disp(led_pos);                // LED output
		
		delay_ms(LOOP_DELAY_TIME); // 500ms delay
	}
}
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
	
//	Global_Led_Pos = LED_POS_INIT;                     // Global Data Init

}
/******************************************************************************
*
* Name: led_shift
*
* Synopsis: void led_shift(void)
*
*	Function:	Movement of LED lighting position
*
******************************************************************************/ 
int16_t led_shift(int16_t led_pos)
{
	int16_t local_led_pos;                                // Work variable definition
	int16_t judge_led_pos;                                // judge variable definition
	
//	local_led_pos = Global_Led_Pos;                       // Get global variable
	local_led_pos = led_pos;
	local_led_pos = local_led_pos << LED_LEFT_SHIFT_BIT;  // Bit shift of work variable
	judge_led_pos = local_led_pos & LEDs;                 // Creation judgment values
	
	if(judge_led_pos == 0x0000){
    //Global_Led_Pos = LED_POS_RESTART;                   // Reinitialization
		led_pos = LED_POS_RESTART;
		
	} else {
		//Global_Led_Pos = local_led_pos;                     // Setting of post-shift data
		led_pos = local_led_pos;
	}
	
	return led_pos;
}
/******************************************************************************
*
* Name: led_Disp
*
* Synopsis: void led_disp(void)
*
*	Function:	LED lighting output processing
*
******************************************************************************/ 
void led_disp(int16_t led_pos)
{
	int16_t local_led_pos;          // Work variable definition
	
	//local_led_pos = Global_Led_Pos; // Get global variable
	local_led_pos = led_pos;
	local_led_pos = ~local_led_pos; // Bit data inversion
	
	outp(LED, local_led_pos);       // LED output
}