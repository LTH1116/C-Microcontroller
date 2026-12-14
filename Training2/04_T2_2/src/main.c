/******************************************************************************
*
* DPT Inc. New Employee Training
*   T2_2 : String output Program
*
*------------------------------------------------------------------------------
*
* FileName: main.c
* Name    : TH.LEE
* Date   	: 2026.8.24
* UpDate  : 2026.8.24 by TH.LEE
* 
******************************************************************************/
#include "ucanBoard.h"
#include <stdio.h>

#define TBL_INDEX		30U			// input_table index value
#define LANE_X_STA  1U			// LCE disp lane start position
#define LANE_X_END  16U			// LCE disp lane end position
#define LANE1_Y_POS 1U      // LCD disp lane 1 position
#define LANE2_Y_POS 2U 			// LCD disp lane
#define ASCII_NULL 0x00U		// ASCII_CODE NULL
#define ASCII_NUM0 0x30U		// ASCII_CODE '0' 
#define ASCII_NUM9 0x39U		// ASCII_CODE '9'

static char input_table[TBL_INDEX] = 
{'a','0','c', 'b','1','2','G','Y','9','8','k','p','R','x',
	'7','8','2','C','5','5','P','1','3','5','7','9','k','2','4','6'};

//prototypes
void init(void);               // Initialize U-CAN ARM board
void ring_buf_w_control(void); // Ring buffer write control processing
void fix_char_w(void);         // Fixed character writing process
void num_char_w(void);         // Numeric character writing process
/******************************************************************************
 *
 *	Name:			main	main function
 *
 *	Synopsis:	int main(void)
 *
 *	Function:	Display characters on LCD
 *
 ******************************************************************************/
int main(void){
	
	init();											// initialize

	ring_buf_w_control();				// data output string
	
	// endless lopp
	while(1){
		LcdCtrl();								// Read 1 byte from ring-buffer and write to LCD
		delay_ms(100);
	}
	return 0;
	
/*
	// main() 2-1 TEST
	nop();
*/
}
/******************************************************************************
 *
 *	Name:			init
 *
 *	Synopsis:	void init(void)
 *
 *	Function:	Initialize U-CAN ARM board
 *
 ******************************************************************************/
void init(void){
	
	// Initialize unused pins
	PortUnusedPinsInit();

	// Initialize LCD
	LcdInit();			 // Initialize LCD
	LcdCursorOff();  // cursor Off
	LcdCls();				 // Clear screen
}
/******************************************************************************
 *
 *	Name:			ring_buf_w_control
 *
 *	Synopsis:	void ring_buf_w_control(void)
 *
 *	Function:	Ring buffer write control processing
 *
 ******************************************************************************/
void ring_buf_w_control(void){
	
	LcdLocate(LANE_X_STA,LANE1_Y_POS);  // lane1 position set
	fix_char_w();                       // lane1 write

	LcdLocate(LANE_X_STA, LANE2_Y_POS); // lane2 position set
	num_char_w();                       // lane2 write

}
/******************************************************************************
 *
 *	Name:			fix_char_w
 *
 *	Synopsis:	void fix_char_w(void)
 *
 *	Function:	Fixed character writing process
 *
 ******************************************************************************/
void fix_char_w(void){
	LcdPuts("Hello!");			// Hello! write
}

/******************************************************************************
 *
 *	Name:			num_char_w
 *
 *	Synopsis:	void num_char_w(void)
 *
 *	Function:	Numeric character writing process
 *
 ******************************************************************************/
void num_char_w(void){
	
	uint8_t  count 		  	= 0;
	uint8_t  buf_index  	= 0;
	char     judge_data   = ASCII_NULL;
	char     local_buf[LANE_X_END + 1];
	
	// init local_buf
	for(count = 0; count < LANE_X_END + 1; count++){
		local_buf[count] = ASCII_NULL;					// Initialize with null
	}
	
	// num data judge loop
	for (count = 0; count < TBL_INDEX; count++){
		judge_data = input_table[count];					// Get table data
		
		// num data judge
		if((judge_data >= ASCII_NUM0) && (judge_data <= ASCII_NUM9)){
			
			// Array overflow judge
			if(buf_index < LANE_X_END){
				local_buf[buf_index] = judge_data;							// Store in local_buf
				buf_index++;														// count up local_buf index
			}
		}
	}
	LcdPuts(local_buf);			// Write to ring buffer
}