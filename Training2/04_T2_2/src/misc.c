/*************************************************************************************************************
 *
 *	System		U-CAN Microcomputer board MISC-Library implementation file
 *
 *	Copyright (c) 2017 U-CAN, INC.
 *
 *------------------------------------------------------------------------------------------------------------
 *
 *	FileName: misc.c
 *
 *************************************************************************************************************/

#include <string.h>
#include "misc.h"

static char *reverse(char *s);

/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
 *
 *	Name:		itoa
 *
 *	Synopsis:	char *itoa(int n, char *s, int w)
 *					int n;		Numerical data
 *					char *s;	Starting address to store the result
 *					int w;		If less than the minimum width of the padding
 *
 *	Function:	Convert n to characters in s
 *
 *++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/

char *itoa(int n, char *s, int w)		// See K&R "The C Programming Language" p77,78
{
	int i, sign;

	sign = n;							// Record sign

	i = 0;
	do {								// Generate digits in reverse order
		s[i++] = abs(n % 10) + '0';		// Get next digit
	} while ((n /= 10) != 0);			// Delete it

	if (sign < 0) {
		s[i++] = '-';
	}

	while (i < w) {						// If less than the minimum width, pad (a) blank(s)
		s[i++] = ' ';
	}
	s[i] = '\0';

	return reverse(s);
}

/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
 *
 *	Name:		itox
 *
 *	Synopsis:	char *itox(int n, char *s, int w)
 *					int n;		Numerical data
 *					char *s;	Starting address to store the result
 *					int w;		If less than the minimum width of the padding
 *
 *	Function:	Convert n to characters in s (hexadecimal)
 *
 *++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/

char *itox(int n, char *s, int w)					// See K&R "The C Programming Language" p77,78
{
	int i, sign;

	sign = n;										// Record sign

	i = 0;
	do {											// Generate digits in reverse order
		s[i++] = "0123456789ABCDEF"[abs(n % 16)];	// Get next digit
	} while ((n /= 16) != 0);						// Delete it

	if (sign < 0) {
		s[i++] = '-';
	}

	while (i < w) {									// If less than the minimum width, pad (a) blank(s)
		s[i++] = ' ';
	}
	s[i] = '\0';

	return reverse(s);
}

/*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
 *
 *	Name:		reverse
 *
 *	Synopsis:	char *reverse(char *s)
 *					char *s;	Starting address to store the result
 *
 *	Function:	Reverse string s in place
 *
 *++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/

static char *reverse(char *s)				// See K&R "The C Programming Language" p.76
{
	int c, i, j;

	for (i = 0, j = strlen((const char *)s) - 1; i < j; i++, j--) {
		c = s[i];
		s[i] = s[j];
		s[j] = c;
	}

	return s;
}

/*++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
 *
 *	Name:		delay_ms	  Software delay in milli second
 *
 *	Synopsis:	void delay_ms(unsigned int period)
 *
 *	Function:	Wait for the value (ms) specified by the argument
 *				However, do not wait when the argument is 0
 *
 *+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/

void delay_ms(unsigned int period)
{
	while (period > 0) {
		delay_us(1000);
		--period;
	}
}
