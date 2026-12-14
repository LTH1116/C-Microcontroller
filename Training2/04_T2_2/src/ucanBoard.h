/*************************************************************************************************************
 *
 *	System		U-CAN ARM board definition header file
 *
 *	Copyright (c) 2017 U-CAN, INC.
 *
 *------------------------------------------------------------------------------------------------------------
 *
 *	FileName: ucanBoard.h
 *
 *************************************************************************************************************/

#ifndef UCANBOARD_H_
#define UCANBOARD_H_

#include "mcu.h"
#include "drv_common.h"
#include "drv_gpio.h"
#include "drv_adc.h"

#include "general.h"
#include "misc.h"
#include "port.h"
#include "lcd.h"

// === define output port for LEDs ===

#define LED			GPIO4
#define LED0		GPIO_Pin_11
#define LED1		GPIO_Pin_12
#define LED2		GPIO_Pin_13
#define LED3		GPIO_Pin_14
#define LEDs		(LED0 | LED1 | LED2 | LED3)

#define PAT_LED0	LED0
#define PAT_LED1	LED1
#define PAT_LED2	LED2
#define PAT_LED3	LED3
#define POS_LED0	(11)

// === define input port for SWs ===

#define SW			GPIO3
#define SW0			GPIO_Pin_0
#define SW1			GPIO_Pin_1
#define SW2			GPIO_Pin_2
#define SW3			GPIO_Pin_3
#define SWs			(SW0 | SW1 | SW2 | SW3)

#define PAT_SW0		SW0
#define PAT_SW1		SW1
#define PAT_SW2		SW2
#define PAT_SW3		SW3

// === define output port for BUZZER ===

#define BUZZER		GPIO0
#define BUZZER0		GPIO_Pin_12

// === define output port for LCD ===
#define LCD_DATA4_7 GPIO3
#define LCD_D4		(GPIO_Pin_12)
#define LCD_D5		(GPIO_Pin_13)
#define LCD_D6		(GPIO_Pin_14)
#define LCD_D7		(GPIO_Pin_15)
#define LCD_DATABUS (LCD_D4 | LCD_D5 | LCD_D6 | LCD_D7)
#define POS_LCD_D4	(12)

#define LCD_RS_RW_E GPIO3
#define LCD_RS		(GPIO_Pin_9)
#define LCD_RW		(GPIO_Pin_10)
#define LCD_E		(GPIO_Pin_11)
#define LCD_CTRL	(LCD_RS | LCD_RW | LCD_E)

// === define analog input port for TS & VR ===
#define TS		(ADC0)															// Channel 0
#define VR		(ADC1)															// Channel 1

#define ADC_MAX ((1U << 12) - 1)												// 12 bits A/D

// === define unused pins ===

#define UNUSED_PINs0	(			  GPIO_Pin_5 | GPIO_Pin_6 | GPIO_Pin_7 |  \
						 GPIO_Pin_8 | GPIO_Pin_9 | GPIO_Pin_10 | GPIO_Pin_11 | \
									  GPIO_Pin_13 | GPIO_Pin_14 | GPIO_Pin_15)	// Port 0
#define UNUSED_PINs1	(						   GPIO_Pin_2 | GPIO_Pin_3 | \
						 GPIO_Pin_4 | GPIO_Pin_5 | GPIO_Pin_6 | GPIO_Pin_7 | \
						 GPIO_Pin_8 | GPIO_Pin_9 | GPIO_Pin_10 | GPIO_Pin_11 | \
						 GPIO_Pin_12 |GPIO_Pin_13 | GPIO_Pin_14 | GPIO_Pin_15)	// Port 1
#define UNUSED_PINs2	(GPIO_Pin_0)											// Port 2(P24..P2F:Not implemented)
#define UNUSED_PINs3	(GPIO_Pin_4 | GPIO_Pin_5 | GPIO_Pin_6 | GPIO_Pin_7 | \
						 GPIO_Pin_8 )											// Port 3
#define UNUSED_PINs4	(GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_2 | GPIO_Pin_3 | \
						 GPIO_Pin_4 | GPIO_Pin_5 | GPIO_Pin_6 | GPIO_Pin_7 | \
						 GPIO_Pin_8 | GPIO_Pin_9 | GPIO_Pin_10)					// Port 4	// P4F:Not implemented
#define UNUSED_PINs5	(GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_2 | GPIO_Pin_3 | \
						 GPIO_Pin_4 | GPIO_Pin_5 | GPIO_Pin_6)					// Port 5	// P57..P5F:Not implemented
#define UNUSED_PINs6	(			  GPIO_Pin_1 | GPIO_Pin_2 | GPIO_Pin_3)		// Port 6(P64..P6F:Not implemented)
#define UNUSED_PINs8	(GPIO_Pin_0 | GPIO_Pin_1)								// Port 8(P82..P8F:Not implemented)

#endif	// UCANBOARD_H_
