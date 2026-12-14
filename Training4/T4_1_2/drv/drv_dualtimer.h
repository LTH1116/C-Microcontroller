/***********************************************************************************************//**
 * @file drv_dualtimer.h
 *
 * @brief U-CAN ARMboard definition header file for DUAL TIMER
 *
 * Copyright (c) 2017 U-CAN, INC.
 *
 * @addtogroup DUAL_TIMER
 * @{
 **************************************************************************************************/

#ifndef DRV_DUALTIMER_H_
#define DRV_DUALTIMER_H_

//! @brief DUAL TIMER Initialization structure.
typedef struct {
	uint32_t	DT_Period;			//!< period
	uint8_t		DT_ClockDivision;	//!< clock devide
	uint8_t		DT_Mode;			//!< set mode
}DT_InitTypeDef;

// ===  macros ===
/**
 * @name DUAL TIMER channels Macros.
 * @brief Macro definitions for DUAL TIMER channel's selection.
 *
 * @{
 */
//DUAL TIMER ch0
#define DUALTIMER0	((uint8_t)0)
//DUAL TIMER ch1
#define DUALTIMER1	((uint8_t)1)
/**
 * @}
 */

/**
 * @name DUAL TIMER Initialization Macros.
 * @brief Macro definitions for DUAL TIMER's clock and Mode.
 *
 * They may be used with the \e DT_InitTypeDef structure used by \e
 *  DT_TimerInit().
 *
 * @{
 */
// clock
#define DUALTIMER_ClockDivision_1	((uint8_t)0)
// clock/16
#define DUALTIMER_ClockDivision_16	((uint8_t)1)
// clock/256
#define DUALTIMER_ClockDivision_256	((uint8_t)2)

// One-shot Mode
#define DUALTIMER_OneShot	((uint8_t)0)
// period mode
#define DUALTIMER_Cycle		((uint8_t)1)
/**
 * @}
 */

// === function prototyoe declaration ===
void DT_TimerInit(uint8_t ch, DT_InitTypeDef *dt_init_type);
void DT_TimerSetPeriod(uint8_t ch, uint32_t period);
void DT_TimerStart(uint8_t ch);
void DT_TimerStop(uint8_t ch);
void DT_TimerIntEnable(uint8_t ch);
void DT_TimerIntDisable(uint8_t ch);
uint8_t DT_TimerGetIntFlag(uint8_t ch);
void DT_TimerClearIntFlag(uint8_t ch);

#endif  // DRV_DUALTIMER_H_

/***********************************************************************************************//**
 * End Doxygen group.
 * @}
 **************************************************************************************************/
