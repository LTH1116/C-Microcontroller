/*************************************************************************************************************
 *
 *	System		U-CAN PICboard interrupt header file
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

#include "ucanBoard.h"

// === function prototyoe declaration ===
void InterruptInit(void);
unsigned int InterruptGetCounter1ms(void);
uint16_t InterruptGetSw(void);

#endif	// INTERRUPT_H_
