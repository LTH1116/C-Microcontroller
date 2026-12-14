/*************************************************************************************************************
 *
 *	System		U-CAN ARM board interrupt header file
 *
 *	Copyright (c) 2017 U-CAN, INC.
 *
 *------------------------------------------------------------------------------------------------------------
 *
 *	FileName: interrupt.h
 *
 *************************************************************************************************************/

#ifndef INTERRUPT_H_
#define INTERRUPT_H_

#include <stdint.h>

// === function prototyoe declaration ===
void InterruptInit(void);
uint16_t GetBufferLed(void);

#endif	// INTERRUPT_H_
