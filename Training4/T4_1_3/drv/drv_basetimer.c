/*********************************************************************************************************//**
 *  @file drv_pwm.c
 *
 *  @brief U-CAN ARMboard BASE TIMER implementation file
 *
 *  Copyright (c) 2017 U-CAN, INC.
 *
 * @addtogroup BASE_TIMER
 * @{
 *************************************************************************************************************/

#include "mcu.h"
#include "drv_basetimer.h"
#include "drv_common.h"

/**
 * @brief Initialize BASE TIMER.
 * @param ch parameter is used to select BASE TIMER channels
 * @param init_info pointer to a structure that holds the settings for the BASE TIMER.
 * @return none.
 * @note This function should be used to perform the initial set-up of the BASE TIMER.
 *
 */
void TIM_TimeBaseInit(uint8_t ch, TIM_TimeBaseInitTypeDef *init_info)
{
	switch (ch) {
	case TIM6:
		// 16 bit PWM mode selected
		FM3_BT6_PWM->TMCR_f.FMD = init_info->TIM_Mode;
		// count clock selected
		bFM3_BT6_PWM_TMCR2_CKS3 = (init_info->TIM_ClockDivision >> 3) & 0x0001;
		bFM3_BT6_PWM_TMCR_CKS2 = (init_info->TIM_ClockDivision >> 2) & 0x0001;
		bFM3_BT6_PWM_TMCR_CKS1 = (init_info->TIM_ClockDivision >> 1) & 0x0001;
		bFM3_BT6_PWM_TMCR_CKS0 = (init_info->TIM_ClockDivision >> 0) & 0x0001;
		// Continuous operation selected
		bFM3_BT6_PWM_TMCR_MDSE = DISABLE;
		// Trigger input disabled
		bFM3_BT6_PWM_TMCR_EGS1 = DISABLE;
		bFM3_BT6_PWM_TMCR_EGS0 = DISABLE;
		// Clears an interrupt cause(count value matches the duty set value)
		bFM3_BT6_PWM_STC_DTIR = DISABLE;
		// Enables interrupt requests(Duty match interrupt request)
		bFM3_BT6_PWM_STC_DTIE = DISABLE;
		// set PWM count period
		FM3_BT6_PWM->PCSR = init_info->TIM_Period;
		break;

	case TIM7:
		// 16 bit PWM mode selected
		// 16 bit PWM mode selected
		FM3_BT7_PWM->TMCR_f.FMD = init_info->TIM_Mode;
		// count clock selected
		bFM3_BT7_PWM_TMCR2_CKS3 = (init_info->TIM_ClockDivision >> 3) & 0x0001;
		bFM3_BT7_PWM_TMCR_CKS2 = (init_info->TIM_ClockDivision >> 2) & 0x0001;
		bFM3_BT7_PWM_TMCR_CKS1 = (init_info->TIM_ClockDivision >> 1) & 0x0001;
		bFM3_BT7_PWM_TMCR_CKS0 = (init_info->TIM_ClockDivision >> 0) & 0x0001;
		// Continuous operation selected
		bFM3_BT7_PWM_TMCR_MDSE = DISABLE;
		// Trigger input disabled
		bFM3_BT7_PWM_TMCR_EGS1 = DISABLE;
		bFM3_BT7_PWM_TMCR_EGS0 = DISABLE;
		// Clears an interrupt cause(count value matches the duty set value)
		bFM3_BT7_PWM_STC_DTIR = DISABLE;
		// Enables interrupt requests(Duty match interrupt request)
		bFM3_BT7_PWM_STC_DTIE = DISABLE;
		// set PWM count period
		FM3_BT7_PWM->PCSR = init_info->TIM_Period;
		break;

	default:
		break;
	}

	return;
}

/**
 * @brief Initialize the BASE TIMER output function.
 * @param ch parameter is used to select BASE TIMER channels
 * @param oc_init pointer to a structure that holds the settings for the BASE TIMER output.
 * @return none.
 * @note This function should be used to perform the initial set-up of the BASE TIMER output.
 *
 */
void TIM_OC1Init(uint8_t ch, TIM_OCInitTypeDef *oc_init)
{
	switch (ch) {
	case TIM6:
		// set Output polarity
		bFM3_BT6_PWM_TMCR_OSEL = oc_init->TIM_OCPolarity;
		// set PWM compare value
		FM3_BT6_PWM->PDUT = oc_init->TIM_Pulse;
		// set the output level of PWM output waveforms
		bFM3_BT6_PWM_TMCR_PMSK = oc_init->TIM_OutputState;
		break;

	case TIM7:
		// set Output polarity
		bFM3_BT7_PWM_TMCR_OSEL = oc_init->TIM_OCPolarity;
		// set PWM compare value
		FM3_BT7_PWM->PDUT = oc_init->TIM_Pulse;
		// set the output level of PWM output waveforms
		bFM3_BT7_PWM_TMCR_PMSK = oc_init->TIM_OutputState;
		break;

	default:
		break;
	}

	return;
}

/**
 * @brief Start/Stop the BASE TIMER output.
 * @param ch parameter is used to select BASE TIMER channels
 * @param enable parameter is used to start/stop the BASE TIMER output.
 * @return none.
 * @note This function should be used to perform start/stop the BASE TIMER output.
 *
 */
void TIM_Cmd(uint8_t ch, uint8_t enable)
{
	switch (ch) {
	case TIM6:
		if (enable == ENABLE) {
			// Count operation enable
			bFM3_BT6_PWM_TMCR_CTEN = ENABLE;
			// Start triggered by software
			bFM3_BT6_PWM_TMCR_STRG = ENABLE;
		}
		if (enable == DISABLE) {
			// Count operation disable
			bFM3_BT6_PWM_TMCR_CTEN = DISABLE;
		}
		break;

	case TIM7:
		if (enable == ENABLE) {
			// Count operation enable
			bFM3_BT7_PWM_TMCR_CTEN = ENABLE;
			// Start triggered by software
			bFM3_BT7_PWM_TMCR_STRG = ENABLE;
		}
		if (enable == DISABLE) {
			// Count operation disable
			bFM3_BT7_PWM_TMCR_CTEN = DISABLE;
		}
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
