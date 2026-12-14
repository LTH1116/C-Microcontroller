/*************************************************************************************************************
 *
 *	System		general header file
 *
 *	Copyright (c) 2017 U-CAN, INC.
 *
 *------------------------------------------------------------------------------------------------------------
 *
 *	FileName:	general.h
 *
 *************************************************************************************************************/

#ifndef GENERAL_H_
#define GENERAL_H_

#define EOF				(-1)
#define ESC 			('\x1b')

#define LOWER_BYTE		(0x00ffU)
#define UPPER_BYTE		(0xff00U)
#define LOWER_NIBBLE	(0x0fU)
#define UPPER_NIBBLE	(0xf0U)

typedef enum bool_ {
	No = 0,		False = 0,	Off = 0,	Reset = 0,
	Yes = 1,	True = 1,	On = 1,		Set = 1
} bool_t;

#if SHRT_MAX == INT_MAX			// sizeof(int) == 2
#define BUF_DSP_INT_SIZE (7)	// 5 digits + sign + NULL character
#else							// sizeof(int) == 4
#define BUF_DSP_INT_SIZE (12)	// 10 digits + sign + NULL character
#endif


#endif	// GENERAL_H_
