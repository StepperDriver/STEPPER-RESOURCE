/***********************************************************************************************************************
 * DISCLAIMER
 * This software is supplied by Renesas Electronics Corporation and is only intended for use with Renesas products. No
 * other uses are authorized. This software is owned by Renesas Electronics Corporation and is protected under all
 * applicable laws, including copyright laws.
 * THIS SOFTWARE IS PROVIDED "AS IS" AND RENESAS MAKES NO WARRANTIES REGARDING
 * THIS SOFTWARE, WHETHER EXPRESS, IMPLIED OR STATUTORY, INCLUDING BUT NOT LIMITED TO WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NON-INFRINGEMENT. ALL SUCH WARRANTIES ARE EXPRESSLY DISCLAIMED. TO THE MAXIMUM
 * EXTENT PERMITTED NOT PROHIBITED BY LAW, NEITHER RENESAS ELECTRONICS CORPORATION NOR ANY OF ITS AFFILIATED COMPANIES
 * SHALL BE LIABLE FOR ANY DIRECT, INDIRECT, SPECIAL, INCIDENTAL OR CONSEQUENTIAL DAMAGES FOR ANY REASON RELATED TO THIS
 * SOFTWARE, EVEN IF RENESAS OR ITS AFFILIATES HAVE BEEN ADVISED OF THE POSSIBILITY OF SUCH DAMAGES.
 * Renesas reserves the right, without notice, to make changes to this software and to discontinue the availability of
 * this software. By using this software, you agree to the additional terms and conditions found by accessing the
 * following link:
 * http://www.renesas.com/disclaimer
 *
 * Copyright (C) 2023 Renesas Electronics Corporation. All rights reserved.
 ***********************************************************************************************************************/

#ifndef _MODBUS_UART_H_
#define _MODBUS_UART_H_

/*==========================================================================*/
/* I N C L U D E                                                            */
/*==========================================================================*/
#include "modbusTypedef.h"
#include "bsp_api.h"
#include "FreeRTOS.h"
#include "queue.h"
/*===============================================================================================================================*/
/* D E F I N E                                                                                                                   */
/*===============================================================================================================================*/
/**
 * UART channel No.
 */
#define UART_CHANNEL_0          (3)
#define UART_CHANNEL_1          (1)

/**
 * Baud rate values
 */
#define UART_BAUD_9600          (9600)
#define UART_BAUD_19200         (19200)
#define UART_BAUD_31250         (31250)
#define UART_BAUD_38400         (38400)
#define UART_BAUD_76800         (76800)
#define UART_BAUD_115200        (115200)
#define UART_BAUD_153600        (153600)

/**
 * Parity values
 */
#define UART_PARITY_NONE        (0)
//#define UART_PARITY_ODD         (1)
//#define UART_PARITY_EVEN        (2)

/**
 * Stop bit values
 */
#define UART_STOPBIT_1          (1)
#define UART_STOPBIT_2          (2)

/**
 * Data length values
 */
#define UART_LEN_7BIT           (1)
#define UART_LEN_8BIT           (2)

/**
 * UART data write length
 */
#define TRANSFER_LENGTH (1)

/*===============================================================================================================================*/
/* T Y P E D E F                                                                                                                 */
/*===============================================================================================================================*/
extern QueueHandle_t gt_serial_data_queue_handle;
/*===============================================================================================================================*/
/* S T R U C T U R E                                                                                                             */
/*===============================================================================================================================*/

/*===============================================================================================================================*/
/* P R O T O T Y P E S                                                                                                           */
/*===============================================================================================================================*/
uint32_t uart_init_modbus( uint32_t u32_baud_rate);
uint32_t Modbus_uart_handler();
uint32_t uart_write(uint8_t data);
uint32_t uart_read(uint8_t* data );
uint32_t uart_rxdata_ready( uint8_t ch );
uint32_t uart_clear_sts();
uint32_t uart_discard_rx_begin(void);
uint32_t uart_discard_rx_end(void);
#endif  /* _MODBUS_UART_H_ */
