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

// === define macros for input & output ===

#define inp(iop)		(GPIO_ReadInputData(iop))
#define outp(iop, data) (GPIO_Write(iop, (data)))

#endif	// MISC_H_
