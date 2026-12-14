/*********************************************************************************************************//**
 *  @file drv_gpio.c
 *
 *  @brief U-CAN ARMboard GPIO implementation file
 *
 *  Copyright (c) 2017 U-CAN, INC.
 *
 * @addtogroup GPIO
 * @{
 *************************************************************************************************************/

#include "mcu.h"
#include "drv_gpio.h"
#include "drv_common.h"

/**
 * @name GPIO register address Macros
 * @brief Macro definitions for GPIO registers.
 *
 * @{
 */
// GPIO base address
#define BASE_ADDRESS		((uint32_t)0x40033000)
// offset address
#define OFFSET_ADDRESS		((uint32_t)0x004)
// PFR register offset address
#define PFR_OFFSET_ADDRESS	((uint32_t)0x000)
// DDR register offset address
#define PCR_OFFSET_ADDRESS	((uint32_t)0x100)
// DDR register offset address
#define DDR_OFFSET_ADDRESS	((uint32_t)0x200)
// PDIR register offset address
#define PDIR_OFFSET_ADDRESS	((uint32_t)0x300)
// PDOR register offset address
#define PDOR_OFFSET_ADDRESS	((uint32_t)0x400)
// ADE register offset address
#define ADE_OFFSET_ADDRESS	((uint32_t)0x500)
/**
 * @}
 */

/**
 * @brief Initialize GPIO.
 * @param port parameter is used to select GPIO ports
 * @param init_type pointer is used to a structure that holds the settings for the GPIO.
 * @return none.
 * @note This function should be used to perform the initial set-up of the GPIO.
 * @note If GPIO_Pin_0 to GPIO_Pin_4 of GPIO0 is specified, the setting is invalid.
 *
 */
void GPIO_Init(uint8_t port, GPIO_InitTypeDef *init_type)
{
	if (port == GPIO1) {
		// Uses an external pin not as analog input but digital input/output
		*(volatile uint32_t *)(BASE_ADDRESS + ADE_OFFSET_ADDRESS) &= (uint32_t)~init_type->GPIO_Pin;
	}
	// Uses a pin as a GPIO pin
		// TCK/TDI input direction only
	if (port == GPIO0){
		if((init_type->GPIO_Pin & (GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_2 | GPIO_Pin_3 | GPIO_Pin_4)) == 0x0000){
			*(volatile uint32_t *)(BASE_ADDRESS + PFR_OFFSET_ADDRESS + (OFFSET_ADDRESS * port)) &= (uint32_t)~init_type->GPIO_Pin;
		} else {
			return;
		}
	} else {
		*(volatile uint32_t *)(BASE_ADDRESS + PFR_OFFSET_ADDRESS + (OFFSET_ADDRESS * port)) &= (uint32_t)~init_type->GPIO_Pin;
	}
			
	if (init_type->GPIO_Mode == GPIO_Mode_IN_FLOATING) {
		// Uses GPIO in input direction
		*(volatile uint32_t *)(BASE_ADDRESS + DDR_OFFSET_ADDRESS + (OFFSET_ADDRESS * port)) &= (uint32_t)~init_type->GPIO_Pin;
	}
	if (init_type->GPIO_Mode == GPIO_Mode_IPU) {
		// Set as input port with pull-up resistor
		*(volatile uint32_t *)(BASE_ADDRESS + DDR_OFFSET_ADDRESS + (OFFSET_ADDRESS * port)) &= (uint32_t)~init_type->GPIO_Pin;
		*(volatile uint32_t *)(BASE_ADDRESS + PCR_OFFSET_ADDRESS + (OFFSET_ADDRESS * port)) |= (uint32_t)init_type->GPIO_Pin;
	}
	if (init_type->GPIO_Mode == GPIO_Mode_Out_PP) {
 		// Uses GPIO in output direction
  	*(volatile uint32_t *)(BASE_ADDRESS + DDR_OFFSET_ADDRESS + (OFFSET_ADDRESS * port)) |= (uint32_t)init_type->GPIO_Pin;
	}

	return;
}

/**
 * @brief Write data to GPIO outputs.
 * @param port parameter is used to select GPIO ports.
 * @param bits parameter is used to set GPIO output levels
 * @return none.
 * @note This function should be used to perform the output levels set-up of the GPIO.
 *
 */
void GPIO_Write(uint8_t port, uint16_t bits)
{
	// write Outputs level to GPIO
	*(volatile uint32_t *)(BASE_ADDRESS + PDOR_OFFSET_ADDRESS + (OFFSET_ADDRESS * port)) = (uint32_t)bits;

	return;
}

/**
 * @brief Read data of GPIO inputs.
 * @param port parameter is used to select GPIO ports.
 * @return input data of GPIO port.
 * @note This function should be used to Read the input data of the GPIO.
 *
 */
uint16_t GPIO_ReadInputData(uint8_t port)
{
	uint16_t u16_gpio_revel;

	// read Inputs level of GPIO
	u16_gpio_revel = (uint16_t)*(volatile uint32_t *)(BASE_ADDRESS + PDIR_OFFSET_ADDRESS + (OFFSET_ADDRESS * port));

	return (u16_gpio_revel);
}

/**
 * @brief Remap the GPIO pins.
 * @param pin parameter is used to select GPIO pins.
 * @param enable parameter is used  to enable pins
 * @return none.
 * @note This function should be used to Remap the GPIO pins.
 *
 */
void GPIO_PinRemapConfig(uint8_t pin, uint8_t enable)
{
	if (enable == ENABLE) {
		switch(pin) {
		case GPIO_FullRemap_ADC0:
			// set AN00 as ADC ch0 pin
			bFM3_GPIO_ADE_AN0 = ENABLE;
			break;
		case GPIO_FullRemap_ADC1:
			// set AN01 as ADC ch1 pin
			bFM3_GPIO_ADE_AN1 = ENABLE;
			break;
		case GPIO_FullRemap_TIM6:
			// set TIOA6_1 as BaseTimer ch6 output port
			bFM3_GPIO_PFR0_PC = ENABLE;
			bFM3_GPIO_EPFR05_TIOA6E0 = DISABLE;
			bFM3_GPIO_EPFR05_TIOA6E1 = ENABLE;
			break;
		case GPIO_FullRemap_TIM7:
			// set TIOA7_1 as BaseTimer ch7 output port
			FM3_GPIO -> PFR2_f.P3 = ENABLE;
			bFM3_GPIO_EPFR05_TIOA7E0= DISABLE;
			bFM3_GPIO_EPFR05_TIOA7E1 = ENABLE;
			break;
		case GPIO_FullRemap_UART0:
			// set SOT0_0 as UART ch0 output port
			bFM3_GPIO_PFR2_P2 = ENABLE;
			bFM3_GPIO_EPFR07_SOT0B1= DISABLE;
			bFM3_GPIO_EPFR07_SOT0B0 = ENABLE;
			// set SIN0_0 as UART ch0 input port
			bFM3_GPIO_PFR2_P1 = ENABLE;
			bFM3_GPIO_EPFR07_SIN0S1 = DISABLE;
			bFM3_GPIO_EPFR07_SIN0S0 = DISABLE;
			break;
		default:
			break;
		}
	}

	return;
}

/***********************************************************************************************//**
 * End Doxygen group.
 * @}
 **************************************************************************************************/
