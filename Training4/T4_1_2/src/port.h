/*************************************************************************************************************
 *
 *	System		U-CAN ARM board definition header file for ports
 *
 *	Copyright (c) 2017 U-CAN, INC.
 *
 *------------------------------------------------------------------------------------------------------------
 *
 *	FileName: port.h
 *
 *************************************************************************************************************/

#ifndef PORT_H_
#define PORT_H_

#include "ucanBoard.h"

// === function prototyoe declaration ===
void PortUnusedPinsInit(void);
void PortInputInit(uint8_t GPIOx, uint16_t PortBits);
void PortOutputInit(uint8_t GPIOx, uint16_t PortVal, uint16_t PortMask);
void PortUpdate(uint8_t GPIOx, uint16_t PortVal, uint16_t PortMask);

#endif	// PORT_H_
