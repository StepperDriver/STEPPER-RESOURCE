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

/*===============================================================================================================================*/
/* I N C L U D E                                                                                                                 */
/*===============================================================================================================================*/
#include "modbusSerialInternal.h"
#include "modbusPortSerial.h"
#include "modbus_uart.h"

/*===============================================================================================================================*/
/* P R O G R A M                                                                                                                 */
/*===============================================================================================================================*/
/** @brief MODBUS uart read
 *
 *  This function reads a single character from UART channel specified.
 *  It is a wrapper function to Renesas driver function - uart_read using the
 *  channel number defined by MB_UART_CHANNEL
 *
 *  @param[out] pu8_mb_read_char    Pointer to the location to read the 8 bit character
 *
 *  @retval ERR_OK if uart read is success
 *  @retval ERR_UART_RECV_OPERATION if uart read fails
 */
uint32_t Modbus_uart_read(
                          puint8_t pu8_mb_read_char)
{
    uint32_t u32_status;
    u32_status = uart_read(pu8_mb_read_char);

    if (ERR_OK != u32_status)
    {
        /* Read operation failed */
        u32_status = ERR_UART_RECV_OPERATION;
    }
    else
    {
        u32_status = ERR_OK;
    }
    return u32_status;
}

/** @brief MODBUS uart write
 *
 *  This function writes the specified number of characters to the configured
 *  UART channel. It uses Renesas driver function - uart_write using the
 *  channel number defined by MB_UART_CHANNEL.
 *
 *  @param[in] pu8_mb_snd_data  Starting address of the data buffer to be send
 *  @param[in] u32_data_size    Length of data to send in bytes
 *
 *  @retval void
 */
void_t Modbus_uart_write(
                         puint8_t pu8_mb_snd_data,
                         uint32_t u32_data_size)
{
    /*
     * RS422 wired as RS485 can echo transmitted bytes back into RX.
     * Drop RX during the whole transmit frame and flush the queue once the
     * frame is sent, so the Modbus receive state machine does not parse its
     * own transmit data.
     */
    uart_discard_rx_begin();

    while(u32_data_size)
    {
        uart_write(*pu8_mb_snd_data++);
        u32_data_size--;
    }

    uart_discard_rx_end();
}

/* End of File */


