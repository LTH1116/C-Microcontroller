/*********************************************************************************************************//**
 *  @file drv_uart.c
 *
 *  @brief U-CAN ARMboard UART implementation file
 *
 *  Copyright (c) 2017 U-CAN, INC.
 *
 * @addtogroup UART
 * @{
 *************************************************************************************************************/

#include "mcu.h"
#include "drv_uart.h"

/**
 * @brief Initialize UART.
 * @param uart_init_type pointer to a structure that holds the settings for the UART.
 * @return none.
 * @note This function should be used to perform the initial set-up of the UART.
 *
 */

void UART_Init(UART_InitTypeDef *uart_init_type)
{
	uint8_t smr = 0;
	uint8_t escr = 0;
	uint16_t baud_rate;

	// Configure the Baudrate.
	baud_rate = (SystemCoreClock / uart_init_type->UART_BaudRate) - 1;

	// OR in the Data bits.
	if (uart_init_type->UART_DataBit == UART_DataBit_7) {
		escr |= 0x03;
	}

	// OR in the Parity.
	if (uart_init_type->UART_ParityBit == UART_OddParity) {
		escr |= 0x08;
	} else if (uart_init_type->UART_ParityBit == UART_EvenParity) {
		escr |= 0x0C;
	} else {
		// Do not process
	}

	// OR in the Stop bits.
	smr = (uint8_t)(uart_init_type->UART_StopBit << 3);

	// UART register initialization
	FM3_MFS0_UART->SMR = smr;
	FM3_MFS0_UART->BGR = baud_rate;
	FM3_MFS0_UART->ESCR = escr;
	FM3_MFS0_UART->SCR = 0x00;
	FM3_MFS0_UART->SMR_f.SOE = 1;	// Enables the serial data output

	return;
}

/**
 * @brief Enable the UART TX.
 * @param enable Enable/Disable the UART TX.
 * @return none.
 * @note This function enables the UART TX.
 *
 */
void UART_TransEnable(uint8_t enable)
{
	FM3_MFS0_UART->SCR_f.TXE = enable;
}

/**
 * @brief Enable the UART RX.
 * @param enable Enable/Disable the UART RX.
 * @return none.
 * @note This function enables the UART RX.
 *
 */
void UART_RecvEnable(uint8_t enable)
{
	FM3_MFS0_UART->SCR_f.RXE = enable;
}

/**
 * @brief Outputs a single character.
 * @param chr Character to send.
 * @return none.
 * @note This function outputs a single character.
 *
 */
void UART_PutChar(char chr)
{
	FM3_MFS0_UART->TDR = chr;
}

/**
 * @brief Receives a character.
 * @return received character.
 * @note This function receives a character.
 *
 */
char UART_GetChar(void)
{
	return ((char)FM3_MFS0_UART->RDR);
}

/**
 * @brief Gets the reception status.
 * @return current reception status.
 * @note This function returns the current reception status.
 *
 */
uint8_t UART_GetRecvStatus(void)
{
	uint8_t err;

	err = FM3_MFS0_UART->SSR;
	err = (uint8_t)((err << 1) & 0x70);
	err |= bFM3_MFS0_UART_SSR_RDRF;

	return (err);
}

/**
 * @brief Gets the transmission status.
 * @return current transmission status.
 * @note This function returns the current transmission status.
 *
 */
uint8_t UART_GetTransStatus(void)
{
	return (FM3_MFS0_UART->SSR_f.TBI);
}

/**
 * @brief Clears the received error flag.
 * @return none.
 * @note This function clears the PE, FRE and ORE error flags.
 *
 */
void UART_RecvErrClear(void)
{
	FM3_MFS0_UART->SSR_f.REC = 1;
}

/***********************************************************************************************//**
 * End Doxygen group.
 * @}
 **************************************************************************************************/
