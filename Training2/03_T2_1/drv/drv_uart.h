/***********************************************************************************************//**
 * @file drv_uart.h
 *
 * @brief U-CAN ARMboard definition header file for UART
 *
 * Copyright (c) 2017 U-CAN, INC.
 *
 * @addtogroup UART
 * @{
 **************************************************************************************************/

#ifndef DRV_UART_H_
#define DRV_UART_H_

//! @brief UART Initialization structure.
typedef struct {
    uint32_t        UART_BaudRate;		//!< Desired Baudrate for the UART.
    uint8_t         UART_DataBit;		//!< Number of data bits.
    uint8_t         UART_ParityBit;		//!< Parity.
    uint8_t         UART_StopBit;		//!< Stop bit length.
} UART_InitTypeDef;

// ===  macros ===
/**
 * @name UART Initialization Macros
 * @brief Macro definitions for available Data bits.
 *
 * They may be used with the \e UART_InitTypeDef structure used by \e
 *  UART_Init().
 *
 * @{
 */

// Data bits defines.
#define UART_DataBit_7		((uint8_t)0)
#define UART_DataBit_8		((uint8_t)1)


// Parity defines.
#define UART_NonParity		((uint8_t)0)
#define UART_OddParity		((uint8_t)1)
#define UART_EvenParity		((uint8_t)2)

// Stop bit defines.
#define UART_StopBit_1		((uint8_t)0)
#define UART_StopBit_2		((uint8_t)1)
/**
 * @}
 */

/**
 * @name UART reception state Macros
 * @brief Macro definitions for UART reception state bits.
 *
 * They may be used with the return value of \e UART_GetRecvStatus().
 *
 * @{
 */

#define UART_RecvDataEmpty		((uint8_t)0x00)
#define UART_RecvBusyContain	((uint8_t)0x01)
#define UART_RecvParityErr		((uint8_t)0x40)
#define UART_RecvFrameErr		((uint8_t)0x20)
#define UART_RecvOverErr		((uint8_t)0x10)
/**
 * @}
 */

/**
 * @name UART transmission state Macros
 * @brief Macro definitions for available Data bits.
 *
 * They may be used with the return value of \e UART_GetTransStatus().
 *
 * @{
 */
#define UART_TransBusy			((uint8_t)0)
#define UART_TransComplete		((uint8_t)1)
/**
 * @}
 */

// === function prototype declarations ===
extern void UART_Init(UART_InitTypeDef *uart_init_type);
extern void UART_TransEnable(uint8_t enable);
extern void UART_RecvEnable(uint8_t enable);
extern void UART_PutChar(char chr);
extern char UART_GetChar(void);
extern uint8_t UART_GetRecvStatus(void);
extern uint8_t UART_GetTransStatus(void);
extern void UART_RecvErrClear(void);

#endif	// DRV_UART_H_

/***********************************************************************************************//**
 * End Doxygen group.
 * @}
 **************************************************************************************************/
