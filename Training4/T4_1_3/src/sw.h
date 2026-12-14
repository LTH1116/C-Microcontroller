/*************************************************************************************************************
 *
 *	System		U-CAN ARMboard definition header file - definitions of SW0-3
 *
 *	Copyright (c) 2017 U-CAN, INC.
 *
 *------------------------------------------------------------------------------------------------------------
 *
 *	FileName: sw.h
 *
 *************************************************************************************************************/

#ifndef SW_H_
#define SW_H_

#include "stdint.h"

// === define input spec ===
#define TIMES_GET		(10)							// input times for denoising

// === function prototyoe declaration ===
void SwPortInit(void);
uint16_t SwGet(void);

#endif	/* SW_H_ */
