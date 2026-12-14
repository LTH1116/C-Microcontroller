/***********************************************************************************************//**
 * @file drv_pwm.h
 *
 * @brief U-CAN ARMboard definition header file for BASE TIMER
 *
 * Copyright (c) 2017 U-CAN, INC.
 *
 * @addtogroup BASE_TIMER
 * @{
 **************************************************************************************************/

#ifndef DRV_BASETIMER_H_
#define DRV_BASETIMER_H_

//! @brief BASE TIMER Initialization structure.
typedef struct {
	uint16_t TIM_Period;		//!< period
	uint8_t TIM_ClockDivision;	//!< clock devide
	uint8_t TIM_Mode;			//!< set mode
}TIM_TimeBaseInitTypeDef;

//! @brief BASE TIMER Output Initialization structure.
typedef struct {
	uint8_t TIM_OutputState;	//!< output status
	uint16_t TIM_Pulse;			//!< pulse setting
	uint8_t TIM_OCPolarity;		//!< Output polarity
}TIM_OCInitTypeDef;

// ===  macros ===

/**
 * @name BASE TIMER channels
 * @brief BASE TIMER channels selection.
 *
 * @{
 */
// BaseTimer ch.6
#define TIM6	((uint8_t)6)
// BaseTimer ch.7
#define TIM7	((uint8_t)7)
/**
 * @}
 */

/**
 * @name BASE TIMER Initialization Macros
 * @brief Macro definitions for BASE TIMER's clock and Mode.
 *
 * They may be used with the \e TIM_TimeBaseInitTypeDef structure used by \e
 *  TIM_TimeBaseInit().
 *
 * @{
 */
// CLOCK/1
#define TIM_ClockDivision_1		((uint8_t)0)
// CLOCK/4
#define TIM_ClockDivision_4		((uint8_t)1)
// CLOCK/16
#define TIM_ClockDivision_16	((uint8_t)2)
// CLOCK/128
#define TIM_ClockDivision_128	((uint8_t)3)
// CLOCK/256
#define TIM_ClockDivision_256	((uint8_t)4)
// CLOCK/512
#define TIM_ClockDivision_512	((uint8_t)8)
// CLOCK/1024
#define TIM_ClockDivision_1024	((uint8_t)9)
// CLOCK/2048
#define TIM_ClockDivision_2048	((uint8_t)10)

// PWM mode
#define TIM_Mode_PWM	((uint8_t)1)
/**
 * @}
 */

/**
 * @name BASE TIMER Output Macros
 * @brief Macro definitions for BASE TIMER Output's enable/disable and polarity.
 *
 * They may be used with the \e TIM_OCInitTypeDef structure used by \e
 *  TIM_OC1Init().
 *
 * @{
 */
// PWM output enable
#define TIM_OutputState_Enable	((uint8_t)0)
// PWM output disable
#define TIM_OutputState_Disable	((uint8_t)1)

// Output HIGH active
#define TIM_OCPolarity_High	((uint8_t)0)
// Output LOW active
#define TIM_OCPolarity_Low	((uint8_t)1)
/**
 * @}
 */

// === function prototyoe declaration ===
void TIM_TimeBaseInit(uint8_t ch, TIM_TimeBaseInitTypeDef *init_info);
void TIM_OC1Init(uint8_t ch, TIM_OCInitTypeDef *oc_init);
void TIM_Cmd(uint8_t ch, uint8_t enable);

#endif  // DRV_BASETIMER_H_

/***********************************************************************************************//**
 * End Doxygen group.
 * @}
 **************************************************************************************************/
