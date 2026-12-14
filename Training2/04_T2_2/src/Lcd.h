/***************************************************************************************************
 *
 *	System		U-CAN ARMboard definition header file for LCD
 *
 *	Copyright (c) 2017 U-CAN, INC.
 *
 *--------------------------------------------------------------------------------------------------
 *
 *	FileName: Lcd.h
 *
 **************************************************************************************************/

#ifndef LCD_H_
#define LCD_H_

// === function prototype declarations ===
void	LcdInit(void);							// initialize LCD
int		LcdPutchar(int c);						// output 1 character
int		LcdPuts(const char *);					// output string data
void	LcdLocate(int x, int y);				// move cursor(x:1-16,y:1-2)
int		LcdCtrl(void);							// output 1 data to LCD if ready
void	LcdResetBuf(void);						// reset ring buffer

// ===	macros ===
#define LcdCls()		(LcdPuts("\x1b[2J"))	// clear screen
#define LcdCursorOn()	(LcdPuts("\x1b[>5l"))	// cursor ON
#define LcdCursorOff()	(LcdPuts("\x1b[>5h"))	// cursor OFF

#endif	// LCD_H_
