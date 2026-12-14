/*************************************************************************************************************
 *
 *	System		U-CAN ARM board definition header file - definitions of LED0-3
 *
 *	Copyright (c) 2017 U-CAN, INC.
 *
 *------------------------------------------------------------------------------------------------------------
 *
 *	FileName: led.h
 *
 *************************************************************************************************************/

#ifndef LED_H_
#define LED_H_

#include "stdint.h"

// === function prototyoe declaration ===
void LedPortInit(void);
void LedOutput(uint16_t data);

#endif	/* LED_H_ */
