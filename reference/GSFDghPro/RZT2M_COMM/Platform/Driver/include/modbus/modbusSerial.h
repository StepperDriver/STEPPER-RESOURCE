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

#ifndef _MODBUSSERIAL_H_
#define _MODBUSSERIAL_H_

#include "modbusTypedef.h"

/*===============================================================================================================================*/
/* D E F I N E                                                                                                                   */
/*===============================================================================================================================*/

/*===============================================================================================================================*/
/* T Y P E D E F                                                                                                                 */
/*===============================================================================================================================*/

/** @brief Function pointer for GPIO callback functions
 *
 *  Application developer can assign GPIO callback functions using this function pointer type
 *
 *  @retval void
 */
typedef void (*fp_gpio_callback_t)(void_t);

/*===============================================================================================================================*/
/* S T R U C T U R E                                                                                                             */
/*===============================================================================================================================*/
/**
 * Structure for MODBUS stack initialization parameters
 */
typedef struct _stack_init_info
{
  uint32_t u32_baud_rate;                /**< Baud rate for serial port configuration, supported
                                             baud rate values are 9600 to 115200 bps */
  uint8_t  u8_parity;                    /**< Parity for serial port configuration. 0 - no parity, 1 - odd parity, 2 - even parity  */
  uint8_t  u8_stop_bit;                  /**< Stop bit for serial port configuration. 0 - one stop bit  */
  uint8_t  u8_uart_channel;              /**< The hardware UART channel to be used by the MODBUS serial stack */
  uint8_t  u8_timer_channel;             /**< The hardware timer channel to be used by the MODBUS serial stack */
  uint32_t u32_response_timeout_ms;      /**< Response shall be received within this time out */
  uint32_t u32_turnaround_delay_ms;      /**< Delay in between consecutive requests in broadcast mode */
  uint32_t u32_interframe_timeout_us;    /**< Inter frame delay for the RTU packet */
  uint32_t u32_interchar_timeout_us;     /**< Inter char delay for the ASCII packet */
  uint8_t  u8_retry_count;               /**< Number of retries to be done in case of an error */
}serial_stack_init_info_t;

typedef struct _stack_init_info* p_serial_stack_init_info_t;

/**
 * Structure for MODBUS hardware configuration information
 */
typedef struct _serial_gpio_cfg_t
{
  fp_gpio_callback_t fp_gpio_init_ptr;      /**< Callback function pointer to invoke the initialize the GPIO used for RS485 direction control */
  fp_gpio_callback_t fp_gpio_set_ptr;       /**< Callback function pointer to set the GPIO used for RS485 direction control */
  fp_gpio_callback_t fp_gpio_reset_ptr;     /**< Callback function pointer to reset the GPIO used for RS485 direction control  */
}serial_gpio_cfg_t, *p_serial_gpio_cfg_t;

/*===============================================================================================================================*/
/* P R O T O T Y P E S                                                                                                   */
/*===============================================================================================================================*/

/** @brief Modbus Serial Stack initialisation routine
 *
 *  This function initialises the serial RTU/ASCII stacks.
 *  It initialises the serial port defined by MB_UART_CHANNEL and the required timers.
 *  @param[in] pt_serial_stack_init_info Pointer to the structure with serial configuration parameters.
 *  @param[in] pt_serial_gpio_cfg_t      Pointer to the structure with hardware configuration parameters.
 *  @param[in] u8_stack_mode             Mode in which the stack should be initialised(RTU/ASCII master/slave)
 *  @param[in] u8_slave_id               Slave id of device; valid only for slave mode
 *
 *  @retval ERR_OK on successful initialisation of serial stack
 *  @retval ERR_INVALID_STACK_MODE if stack mode specified is invalid
 *  @retval ERR_INVALID_SLAVE_ID if slave id specified is invalid
 *  @retval ERR_INVALID_STACK_INIT_PARAMS if invalid stack init information from user
 *  @retval ERR_STACK_INIT if stack activation or clear flag fails
 */
uint32_t Modbus_serial_stack_init(
                                  p_serial_stack_init_info_t  pt_serial_stack_init_info,
                                  p_serial_gpio_cfg_t         pt_serial_gpio_cfg_t,
                                  uint8_t                     u8_stack_mode,
                                  uint8_t                     u8_slave_id);

/** @brief MODBUS serial task
 *
 *  This task runs either as slave task or as master task depending on the stack mode
 *  When the stack is in master mode, this task waits for a request from the user. Validate the information provided by the user.
 *  If validation is successful, frame the packet and send the packet to the slave device.
 *  It waits for the response from the slave. If the callback is provided by the user, task invokes the callback when the response data is received.
 *  When the stack is in slave mode, this task waits for a request. If so process the packet and send the response.
 *
 *  @retval void
 */
void_t Modbus_serial_task(
                          void_t);

/** @brief MODBUS serial receive task
 *
 *  This task is used for receiving character from UART.
 *  Depending on the mode the corresponding function is invoked
 *
 *  @retval none
 */
void Modbus_serial_recv_task (
                              void_t);

/** @brief MODBUS terminate serial stack API
 *
 *  This API terminate MODBUS serial stack.
 *
 *  @retval ERR_OK on successful termination
 *  @retval ERR_STACK_TERM if stack termination fails
 */
uint32_t Modbus_serial_stack_terminate();

#endif  /* _MODBUSSERIAL_H_ */
/* End of File */
