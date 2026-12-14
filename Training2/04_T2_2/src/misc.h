/*************************************************************************************************************
 *
 *	System		U-CAN ARM board MISC-Library header file
 *
 *	Copyright (c) 2017 U-CAN, INC.
 *
 *------------------------------------------------------------------------------------------------------------
 *
 *	FileName: misc.h
 *
 *************************************************************************************************************/

#ifndef MISC_H_
#define MISC_H_

// === function prototyoe declaration ===
void delay_us(unsigned int period);
void delay_ms(unsigned int period);
	
char *itoa(int n, char *s, int w);			// Convert n to characters in s in decimal
char *itox(int n, char *s, int w);			// Convert n to characters in s in hex

// === define macros for input & output ===

#define inp(iop)		(GPIO_ReadInputData(iop))
#define outp(iop, data) (GPIO_Write(iop, (data)))

// === define macros for abs ===

#define abs(x) (((x) < 0) ? -(x) : (x))

#endif	// MISC_H_
