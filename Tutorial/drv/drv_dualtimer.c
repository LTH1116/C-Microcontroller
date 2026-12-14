/*********************************************************************************************************//**
 *  @file drv_dualtimer.c
 *
 *  @brief U-CAN ARMboard DUAL TIMER implementation file
 *
 *  Copyright (c) 2017 U-CAN, INC.
 *
 * @addtogroup DUAL_TIMER
 * @{
 *************************************************************************************************************/

#include "mcu.h"
#include "drv_dualtimer.h"
#include "drv_common.h"

/**
 * @brief Initialize DUAL TIMER.
 * @param ch parameter is used to select DUAL TIMER channels.
 * @param dt_init_type pointer to a structure that holds the settings for the DUAL TIMER.
 * @return none.
 * @note This function should be used to perform the initial set-up of the DUAL TIMER.
 *
 */

void DT_TimerInit(uint8_t ch, DT_InitTypeDef *dt_init_type)
{
	uint32_t timer_control = 0;

	// Timer mode setting
	if (dt_init_type->DT_Mode == DUALTIMER_OneShot) {
		// set to OneShot mode
		timer_control = 0x00000003;
	}
	if (dt_init_type -> DT_Mode == DUALTIMER_Cycle) {
		// set to period mode
		timer_control = 0x00000042;
	}

	// Prescaler setting
	timer_control |= dt_init_type->DT_ClockDivision << 2;

	switch (ch) {
	case DUALTIMER0:
		// Dual Timer0 interrupt flag clear
		FM3_DTIM->TIMER1INTCLR = 0xFFFFFFFF;
		
		// Control register setting
		FM3_DTIM->TIMER1CONTROL = timer_control;

		// Timer interval setting
		FM3_DTIM->TIMER1LOAD = dt_init_type->DT_Period;
		break;

	case DUALTIMER1:
		// Dual Timer1 interrupt flag clear
		FM3_DTIM->TIMER2INTCLR = 0xFFFFFFFF;

		// Control register setting
		FM3_DTIM->TIMER2CONTROL = timer_control;

		// Timer interval setting
		FM3_DTIM->TIMER2LOAD = dt_init_type->DT_Period;
		break;

	default:
		break;
	}

	return;
}

/**
 * @brief Set the DUAL TIMER Period.
 * @param ch parameter is used to select DUAL TIMER channels.
 * @param period DUAL TIMER Period.
 * @return none.
 * @note This function should be used to Set the DUAL TIMER Period.
 *
 */

void DT_TimerSetPeriod(uint8_t ch, uint32_t period)
{
	switch (ch) {
	case DUALTIMER0:
		// Set the dual timer0 Period
		FM3_DTIM->TIMER1LOAD = period;
		break;
	case DUALTIMER1:
		// Set the dual timer1 Period
		FM3_DTIM->TIMER2LOAD = period;
		break;
	default:
		break;
	}

	return;
}

/**
 * @brief Start the DUAL TIMER.
 * @param ch parameter is used to select DUAL TIMER channels.
 * @return none.
 * @note This function should be used to Start the DUAL TIMER.
 *
 */
void DT_TimerStart(uint8_t ch)
{
	switch (ch) {
	case DUALTIMER0:
		//Start the dual timer0
		bFM3_DTIM_TIMER1CONTROL_TIMEREN = ENABLE;
		break;
	case DUALTIMER1:
		//Start the dual timer1
		bFM3_DTIM_TIMER2CONTROL_TIMEREN = ENABLE;
		break;
	default:
		break;
	}

	return;
}

/**
 * @brief Stop the DUAL TIMER.
 * @param ch parameter is used to select DUAL TIMER channels.
 * @return none.
 * @note This function should be used to Stop the DUAL TIMER.
 *
 */
void DT_TimerStop(uint8_t ch)
{
	switch (ch) {
	case DUALTIMER0:
		//Stop the dual timer0
		bFM3_DTIM_TIMER1CONTROL_TIMEREN = DISABLE;
		break;
	case DUALTIMER1:
		//Stop the dual timer1
		bFM3_DTIM_TIMER2CONTROL_TIMEREN = DISABLE;
		break;
	default:
		break;
	}

	return;
}

/**
 * @brief Enable the DUAL TIMER interrupt.
 * @param ch parameter is used to select DUAL TIMER channels.
 * @return none.
 * @note This function should be used to Enable the DUAL TIMER interrupt.
 *
 */
void DT_TimerIntEnable(uint8_t ch)
{
	switch (ch) {
	case DUALTIMER0:
		// Enable the dual timer0 interrupt
		bFM3_DTIM_TIMER1CONTROL_INTENABLE = ENABLE;
		break;

	case DUALTIMER1:
		// Enable the dual timer1 interrupt
		bFM3_DTIM_TIMER2CONTROL_INTENABLE = ENABLE;
		break;
	default:
		break;
	}

	return;
}

/**
 * @brief Disable the DUAL TIMER interrupt.
 * @param ch parameter is used to select DUAL TIMER channels.
 * @return none.
 * @note This function should be used to Disable the DUAL TIMER interrupt.
 *
 */
void DT_TimerIntDisable(uint8_t ch)
{
	switch (ch) {
	case DUALTIMER0:
		// disable the dual timer0 interrupt
		bFM3_DTIM_TIMER1CONTROL_INTENABLE = DISABLE;
		break;

	case DUALTIMER1:
		// disable the dual timer1 interrupt
		bFM3_DTIM_TIMER2CONTROL_INTENABLE = DISABLE;
		break;
	default:
		break;
	}

	return;
}

/**
 * @brief Get the DUAL TIMER interrupt flag.
 * @param ch parameter is used to select DUAL TIMER channels.
 * @retval RESET No interrupt generated from the counter.
 * @retval SET   Interrupt generated from the counter.
 * @note This function should be used to Get the DUAL TIMER interrupt flag.
 *
 */
uint8_t DT_TimerGetIntFlag(uint8_t ch)
{
	uint8_t intflag;

	intflag = RESET;

	switch (ch) {
	case DUALTIMER0:
		// Get the dual timer0 interrupt flag
		intflag = bFM3_DTIM_TIMER1RIS_TIMER1RIS;
		break;

	case DUALTIMER1:
		// Get the dual timer1 interrupt flag
		intflag = bFM3_DTIM_TIMER2RIS_TIMER2RIS;
		break;
	default:
		break;
	}
	return (intflag);
}

/**
 * @brief Clear the DUAL TIMER interrupt flag.
 * @param ch parameter is used to select DUAL TIMER channels.
 * @return none.
 * @note This function should be used to Clear the DUAL TIMER interrupt flag.
 *
 */
void DT_TimerClearIntFlag(uint8_t ch)
{
	switch (ch) {
	case DUALTIMER0:
		FM3_DTIM->TIMER1INTCLR = 0xFFFFFFFF;	// Clear the dual timer0 interrupt flag
		break;

	case DUALTIMER1:
		FM3_DTIM->TIMER2INTCLR = 0xFFFFFFFF;	// Clear the dual timer1 interrupt flag
		break;
	default:
		break;
	}

	return;
}

/***********************************************************************************************//**
 * End Doxygen group.
 * @}
 **************************************************************************************************/

