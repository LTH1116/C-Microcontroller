/***********************************************************************************************//**
 * @file drv_gpio.h
 *
 * @brief U-CAN ARMboard definition header file for GPIO
 *
 * Copyright (c) 2017 U-CAN, INC.
 *
 * @addtogroup GPIO
 * @{
 **************************************************************************************************/
#ifndef DRV_GPIO_H_
#define DRV_GPIO_H_

//! @brief GPIO selection structure.
typedef struct {
	uint16_t GPIO_Pin;	//!< GPIO pin number
	uint8_t GPIO_Mode;	//!< GPIO mode
}GPIO_InitTypeDef;

// ===  macros ===
/**
 * @name GPIO Port Macros
 * @brief Macro definitions for GPIO's Port.
 *
 * @{
 */
// GPIO port0
#define GPIO0	((uint8_t)0)
// GPIO port1
#define GPIO1	((uint8_t)1)
// GPIO port2
#define GPIO2	((uint8_t)2)
// GPIO port3
#define GPIO3	((uint8_t)3)
// GPIO port4
#define GPIO4	((uint8_t)4)
// GPIO port5
#define GPIO5	((uint8_t)5)
// GPIO port6
#define GPIO6	((uint8_t)6)
// GPIO port8
#define GPIO8	((uint8_t)8)
// GPIO portE
#define GPIOE	((uint8_t)14)
/**
 * @}
 */

/**
 * @name GPIO Pin Macros
 * @brief Macro definitions for GPIO pins.
 *
 * @{
 */
// GPIO pin0
#define GPIO_Pin_0	((uint16_t)0x0001)
// GPIO pin1
#define GPIO_Pin_1	((uint16_t)0x0002)
// GPIO pin2
#define GPIO_Pin_2	((uint16_t)0x0004)
// GPIO pin3
#define GPIO_Pin_3	((uint16_t)0x0008)
// GPIO pin4
#define GPIO_Pin_4	((uint16_t)0x0010)
// GPIO pin5
#define GPIO_Pin_5	((uint16_t)0x0020)
// GPIO pin6
#define GPIO_Pin_6	((uint16_t)0x0040)
// GPIO pin7
#define GPIO_Pin_7	((uint16_t)0x0080)
// GPIO pin8
#define GPIO_Pin_8	((uint16_t)0x0100)
// GPIO pin9
#define GPIO_Pin_9	((uint16_t)0x0200)
// GPIO pin10
#define GPIO_Pin_10	((uint16_t)0x0400)
// GPIO pin11
#define GPIO_Pin_11	((uint16_t)0x0800)
// GPIO pin12
#define GPIO_Pin_12	((uint16_t)0x1000)
// GPIO pin13
#define GPIO_Pin_13	((uint16_t)0x2000)
// GPIO pin14
#define GPIO_Pin_14	((uint16_t)0x4000)
// GPIO pin15
#define GPIO_Pin_15	((uint16_t)0x8000)
/**
 * @}
 */

/**
 * @name GPIO Mode Initialization Macros
 * @brief Macro definitions for GPIO mode.
 *
 * They may be used with the \e GPIO_InitTypeDef structure used by \e
 *  GPIO_Init().
 * @{
 */
// GPIO input mode
#define GPIO_Mode_IN_FLOATING	((uint8_t)0)
// GPIO input port pull-up mode
#define GPIO_Mode_IPU			((uint8_t)1)
// GPIO push-pull output mode
#define GPIO_Mode_Out_PP		((uint8_t)2)
/**
 * @}
 */

/**
 * @name GPIO Remap Pin's Macros
 * @brief Macro definitions for Remap pin.
 *
 * @{
 */
// Select BaseTimer ch6 pin(TIOA6_1)
#define GPIO_FullRemap_TIM6		((uint8_t)0)
// Select BaseTimer ch7 pin(TIOA7_1)
#define GPIO_FullRemap_TIM7		((uint8_t)1)
// Select ADC ch0 pin(AN00)
#define GPIO_FullRemap_ADC0		((uint8_t)2)
// Select ADC ch1 pin(AN01)
#define GPIO_FullRemap_ADC1		((uint8_t)3)
// Select UART ch0 pin(SOT0_0,SIN0_0)
#define GPIO_FullRemap_UART0	((uint8_t)4)
/**
 * @}
 */

// === function prototyoe declaration ===
void GPIO_Init(uint8_t port, GPIO_InitTypeDef *init_type);
void GPIO_Write(uint8_t port, uint16_t bits);
uint16_t GPIO_ReadInputData(uint8_t port);
void GPIO_PinRemapConfig(uint8_t pin, uint8_t enable);

#endif  // DRV_GPIO_H_

/***********************************************************************************************//**
 * End Doxygen group.
 * @}
 **************************************************************************************************/
