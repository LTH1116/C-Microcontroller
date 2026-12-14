;/************************************************************************************************************
; *
; *  System      U-CAN Microcomputer board misc library implementation file
; *
; *  Copyright (c) 2017 U-CAN, INC.
; *
; *------------------------------------------------------------------------------------------------------------
; *
; *  FileName: misc_asm.s
; *
; ************************************************************************************************************/

;/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
; *
; *	Name:       	delay_us	Software delay in micro second
; *
; *	Synopsis:	void delay_us(unsigned int period)
; *
; *	Function:	1.Wait for the value (us) specified by the argument
; *				However, do not wait when the argument is 0
; *
; *++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/

	AREA    |.text|, CODE, READONLY
delay_us   PROC
        EXPORT  delay_us             [WEAK]
	CMP     r0,#0
	BEQ     _return_delay_us

_lp_delay_1us
	MOV	r1,#13
_lp_delay
	SUBS	r1,r1,#1
	BNE	_lp_delay

	SUBS    r0,r0,#1
	BNE     _lp_delay_1us

_return_delay_us
        BX      lr
	ENDP
	
	END
