/***********************************************************************************************//**
 * @file drv_adc.h
 *
 * @brief U-CAN ARMboard definition header file for ADC
 *
 * Copyright (c) 2017 U-CAN, INC.
 *
 * @addtogroup ADC
 * @{
 **************************************************************************************************/

#ifndef DRV_ADC_H_
#define DRV_ADC_H_

// ===  macros ===
/**
 * @name ADC channel Macros
 * @brief Macro definitions for ADC channel's selection.
 *
 * @{
 */
// ADC channel 0
#define ADC0	((uint8_t)0)
// ADC channel 1
#define ADC1	((uint8_t)1)
/**
 * @}
 */

/**
 * @name ADC status Flag macros
 * @brief Macro definitions for ADC flags.
 *
 * They may be used with the \e input parameter used by \e
 *  ADC_GetFlagStatus().
 *
 * @{
 */
// ADC status Flag
#define ADC_FLAG_SCS	((uint8_t)1)
/**
 * @}
 */

// === function prototyoe declaration ===
void ADC_Init(uint8_t ch);
void ADC_SoftwareStartConvCmd(uint8_t ch, uint8_t state);
uint8_t ADC_GetFlagStatus(uint8_t ch, uint8_t flag);
uint16_t ADC_GetConversionValue(uint8_t ch);

#endif	// DRV_ADC_H_

/***********************************************************************************************//**
 * End Doxygen group.
 * @}
 **************************************************************************************************/
