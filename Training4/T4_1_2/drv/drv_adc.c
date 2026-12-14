/*********************************************************************************************************//**
 *  @file drv_adc.c
 *
 *  @brief U-CAN ARMboard ADC implementation file
 *
 *  Copyright (c) 2017 U-CAN, INC.
 *
 * @addtogroup ADC
 * @{
 *************************************************************************************************************/

#include "mcu.h"
#include "drv_adc.h"
#include "drv_common.h"

/**
 * @brief Initialize ADC.
 * @param ch parameter is used to select ADC channels.
 * @return none.
 * @note This function should be used to perform the initial the ADC.
 *
 */

void ADC_Init(uint8_t ch)
{
	if (ch == ADC0) {
		// Analog input selection:AN00
		FM3_ADC0->SCIS0 = 1;
		// conversion time = sampling time + Comparison time = 650ns + 700ns = 1350ns
		FM3_ADC0->ADCT = 0x00;
		FM3_ADC0->ADSS0 = 0x00;
		FM3_ADC0->ADST0 = 0x22;
		// Places conversion result on the LSB side
		bFM3_ADC0_ADSR_FDAS = ENABLE;
		// all interrupt disable
		FM3_ADC0->ADCR = 0x00;
		// single conversion mode selected
		bFM3_ADC0_SCCR_RPT = DISABLE;
		// Enables operation
		bFM3_ADC0_ADCEN_ENBL = ENABLE;
		while (bFM3_ADC0_ADCEN_READY == 0);
	} else if (ch == ADC1) {
		// Analog input selection:AN01
		FM3_ADC1->SCIS0 = 2;
		// conversion time = sampling time + Comparison time = 650ns + 700ns = 1350ns
		FM3_ADC1->ADCT = 0x00;
		FM3_ADC1->ADSS0 = 0x00;
		FM3_ADC1->ADST0 = 0x22;
		// Places conversion result on the LSB side
		bFM3_ADC1_ADSR_FDAS = ENABLE;
		// all interrupt disable
		FM3_ADC1->ADCR = 0x00;
		// single conversion mode selected
		bFM3_ADC1_SCCR_RPT = DISABLE;
		// Enables operation
		bFM3_ADC1_ADCEN_ENBL = ENABLE;
		while (bFM3_ADC1_ADCEN_READY == 0);
	} else {
	}

	return;
}

/**
 * @brief ADC Software Start.
 * @param ch parameter is used to select ADC channels.
 * @param state ADC start status.
 * @return none.
 * @note This function should be used to perform the software start of the ADC.
 *
 */

void ADC_SoftwareStartConvCmd(uint8_t ch, uint8_t state)
{
	if (state == ENABLE) {
		if (ch == ADC0) {
			// Starts ADC0 conversion
			bFM3_ADC0_SCCR_SSTR = ENABLE;
		} else if (ch == ADC1) {
			// Starts ADC1 conversion
			bFM3_ADC1_SCCR_SSTR = ENABLE;
		} else {
		}
	}

	return;
}

/**
 * @brief ADC get flags.
 * @param ch parameter is used to select ADC channels.
 * @param flag parameter is used to set ADC flag.
 * @retval RESET Scan conversion is in process
 * @retval SET   Scan conversion is stopped
 * @note This function should be used to get the ADC flag.
 *
 */

uint8_t ADC_GetFlagStatus(uint8_t ch, uint8_t flag)
{
	uint8_t adc_flag;

	adc_flag = RESET;

	if (flag == ADC_FLAG_SCS) {
		if (ch == ADC0) {
			// get ADC0 Scan conversion status flag
			if (FM3_ADC0->SCFDL_f.INVL == 0) {
				adc_flag = SET;
			}
		} else if (ch == ADC1) {
			// get ADC1 Scan conversion status flag
			if (FM3_ADC1->SCFDL_f.INVL == 0) {
				adc_flag = SET;
			}
		} else {
		}
	}

	return (adc_flag);
}

/**
 * @brief ADC get Conversion Value.
 * @param ch parameter is used to select ADC channels.
 * @return ADC Conversion Value.
 * @note This function should be used to get the ADC Conversion Value.
 *
 */

uint16_t ADC_GetConversionValue(uint8_t ch)
{
	uint16_t conversion_value;
	conversion_value = 0xFFFF;

	if (ch == ADC0) {
		// get ADC0 Scan conversion value
		conversion_value = FM3_ADC0->SCFDH;
	} else if (ch == ADC1) {
		// get ADC1 Scan conversion value
		conversion_value = FM3_ADC1->SCFDH;
	} else {
	}

	return (conversion_value);
}

/***********************************************************************************************//**
 * End Doxygen group.
 * @}
 **************************************************************************************************/
