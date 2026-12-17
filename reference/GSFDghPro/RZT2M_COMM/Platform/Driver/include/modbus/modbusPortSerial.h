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


#ifndef _MODBUSPORTSERIAL_H_
#define _MODBUSPORTSERIAL_H_

#include "modbusTypedef.h"

/*===============================================================================================================================*/
/* D E F I N E                                                                                                                   */
/*===============================================================================================================================*/


/*===============================================================================================================================*/
/* P R O T O T Y P E S                                                                                                           */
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
                           puint8_t pu8_mb_read_char);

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
                          uint32_t u32_data_size);


#endif  /* _MODBUSPORTSERIAL_H_ */
/* End of File */
