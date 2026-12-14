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

#include "misc.h"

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

#define ARRAY_SIZE(array) (sizeof(array) / sizeof(unsigned int))

#endif	// UCANBOARD_H_
