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
#include "modbusTypedef.h"
#include <modbusSerial.h>
#include <modbusSerialInternal.h>
#include <modbusPortMalloc.h>
#include <modbusPortSerial.h>
#include <modbusPortRtos.h>
#include <modbus_uart.h>
#include <modbus_timer.h>
#include "modbus.h"
#include <rtos_resource_ids.h>
 /*===============================================================================================================================*/
/* G L O B A L  V A R I A B L E S                                                                                                */
/*===============================================================================================================================*/

/**
 * To store the MODBUS application APIs registerd by the user
 */
//p_slave_map_init_t      pt_slave_map_init = NULL;
/**
 * To store serial stack information received from  serial_stack_init_info_t structure provided by the user
 */
serial_stack_info_t gt_serial_stack_info;

/* Table of CRC values for high?order byte */
const uint8_t aru8_crc_hi[] =
{
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81,
    0x40, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0,
    0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01,
    0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81,
    0x40, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0,
    0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01,
    0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81,
    0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0,
    0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01,
    0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81,
    0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0,
    0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01,
    0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81,
    0x40

};

/* Table of CRC values for low?order byte */
const uint8_t aru8_crc_lo[] =
{
    0x00, 0xC0, 0xC1, 0x01, 0xC3, 0x03, 0x02, 0xC2, 0xC6, 0x06, 0x07, 0xC7, 0x05, 0xC5, 0xC4,
    0x04, 0xCC, 0x0C, 0x0D, 0xCD, 0x0F, 0xCF, 0xCE, 0x0E, 0x0A, 0xCA, 0xCB, 0x0B, 0xC9, 0x09,
    0x08, 0xC8, 0xD8, 0x18, 0x19, 0xD9, 0x1B, 0xDB, 0xDA, 0x1A, 0x1E, 0xDE, 0xDF, 0x1F, 0xDD,
    0x1D, 0x1C, 0xDC, 0x14, 0xD4, 0xD5, 0x15, 0xD7, 0x17, 0x16, 0xD6, 0xD2, 0x12, 0x13, 0xD3,
    0x11, 0xD1, 0xD0, 0x10, 0xF0, 0x30, 0x31, 0xF1, 0x33, 0xF3, 0xF2, 0x32, 0x36, 0xF6, 0xF7,
    0x37, 0xF5, 0x35, 0x34, 0xF4, 0x3C, 0xFC, 0xFD, 0x3D, 0xFF, 0x3F, 0x3E, 0xFE, 0xFA, 0x3A,
    0x3B, 0xFB, 0x39, 0xF9, 0xF8, 0x38, 0x28, 0xE8, 0xE9, 0x29, 0xEB, 0x2B, 0x2A, 0xEA, 0xEE,
    0x2E, 0x2F, 0xEF, 0x2D, 0xED, 0xEC, 0x2C, 0xE4, 0x24, 0x25, 0xE5, 0x27, 0xE7, 0xE6, 0x26,
    0x22, 0xE2, 0xE3, 0x23, 0xE1, 0x21, 0x20, 0xE0, 0xA0, 0x60, 0x61, 0xA1, 0x63, 0xA3, 0xA2,
    0x62, 0x66, 0xA6, 0xA7, 0x67, 0xA5, 0x65, 0x64, 0xA4, 0x6C, 0xAC, 0xAD, 0x6D, 0xAF, 0x6F,
    0x6E, 0xAE, 0xAA, 0x6A, 0x6B, 0xAB, 0x69, 0xA9, 0xA8, 0x68, 0x78, 0xB8, 0xB9, 0x79, 0xBB,
    0x7B, 0x7A, 0xBA, 0xBE, 0x7E, 0x7F, 0xBF, 0x7D, 0xBD, 0xBC, 0x7C, 0xB4, 0x74, 0x75, 0xB5,
    0x77, 0xB7, 0xB6, 0x76, 0x72, 0xB2, 0xB3, 0x73, 0xB1, 0x71, 0x70, 0xB0, 0x50, 0x90, 0x91,
    0x51, 0x93, 0x53, 0x52, 0x92, 0x96, 0x56, 0x57, 0x97, 0x55, 0x95, 0x94, 0x54, 0x9C, 0x5C,
    0x5D, 0x9D, 0x5F, 0x9F, 0x9E, 0x5E, 0x5A, 0x9A, 0x9B, 0x5B, 0x99, 0x59, 0x58, 0x98, 0x88,
    0x48, 0x49, 0x89, 0x4B, 0x8B, 0x8A, 0x4A, 0x4E, 0x8E, 0x8F, 0x4F, 0x8D, 0x4D, 0x4C, 0x8C,
    0x44, 0x84, 0x85, 0x45, 0x87, 0x47, 0x46, 0x86, 0x82, 0x42, 0x43, 0x83, 0x41, 0x81, 0x80,
    0x40
};

/*===============================================================================================================================*/
/* S T A T I C  V A R I A B L E S                                                                                                */
/*===============================================================================================================================*/
/**
 * MODBUS request structure pointers
 */
static p_req_read_coils_t spt_req_read_coils = NULL;
static p_req_read_inputs_t spt_req_read_inputs = NULL;
static p_req_read_holding_reg_t spt_req_read_holding_reg = NULL;
static p_req_read_input_reg_t spt_req_read_input_reg = NULL;
static p_req_write_single_coil_t spt_req_write_single_coil = NULL;
static p_req_write_single_reg_t spt_req_write_single_reg = NULL;
static p_req_write_multiple_coils_t spt_req_write_multiple_coils = NULL;
static p_req_write_multiple_reg_t spt_req_write_multiple_reg = NULL;
static p_req_read_write_multiple_reg_t spt_req_read_write_multiple_reg = NULL;

/**
 * MODBUS response structure pointers
 */
static p_resp_read_coils_t spt_resp_read_coils = NULL;
static p_resp_read_inputs_t spt_resp_read_inputs = NULL;
static p_resp_read_holding_reg_t spt_resp_read_holding_reg = NULL;
static p_resp_read_input_reg_t spt_resp_read_input_reg = NULL;
static p_resp_write_single_coil_t spt_resp_write_single_coil = NULL;
static p_resp_write_single_reg_t spt_resp_write_single_reg = NULL;
static p_resp_write_multiple_coils_t spt_resp_write_multiple_coils = NULL;
static p_resp_write_multiple_reg_t spt_resp_write_multiple_reg = NULL;
static p_resp_read_write_multiple_reg_t spt_resp_read_write_multiple_reg = NULL;
static p_resp_invalid_function_code_t spt_resp_invalid_function_code = NULL;

/**
 * To store the slave id to which the master has sent request
 */
static uint8_t su8_req_slave_id;

/**
 * To store the function code for which the master has sent request
 */
static uint8_t su8_req_func_code;

/*****************************************************************************
 Private global variables and functions
 ******************************************************************************/

/** @brief Modbus Serial Stack initialization routine
 *
 *  This function initialises the serial RTU/ASCII stacks.
 *  It initialises the serial port defined by MB_UART_CHANNEL and the required timers.
 *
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
uint32_t Modbus_serial_stack_init(p_serial_stack_init_info_t pt_serial_stack_init_info,
                                  p_serial_gpio_cfg_t pt_serial_gpio_cfg_t,
                                  uint8_t u8_stack_mode,
                                  uint8_t u8_slave_id)
{
    uint32_t u32_status = ERR_OK;
    uint8_t u8_bit_length;
    int32_t s32_flg_status;

    memset (&gt_serial_stack_info, 0, sizeof(gt_serial_stack_info));

    u32_status = Modbus_rtos_create_mailbox(MODBUS_MAILBOX_ID_SERIAL_RECEIVE);
    if(ERR_OK != u32_status)
    {
        DEBUG_PRINT("\n Mailbox create function failed\n");
    }

    s32_flg_status = Modbus_rtos_create_eventgroup(MODBUS_EVENTGROUP_ID_SERIAL);
    if(ERR_OK != s32_flg_status)
    {
        DEBUG_PRINT("\n MODBUS_FLAG_ID_SERIAL event flg don't create \n");
    }
    s32_flg_status = Modbus_rtos_create_eventgroup(MODBUS_EVENTGROUP_ID_RESPONSE_READY);
    if(ERR_OK == s32_flg_status)
    {
        DEBUG_PRINT("\n MODBUS_FLAG_ID_RESPONSE_READY event flg don't create \n");
    }
    s32_flg_status = Modbus_rtos_create_eventgroup(MODBUS_EVENTGROUP_ID_SERIAL_RESPONSE);
    if(ERR_OK == s32_flg_status)
    {
        DEBUG_PRINT("\n MODBUS_FLAG_ID_SERIAL_RESPONSE event flg don't create \n");
    }

    do
    {
        if (((MODBUS_RTU_SLAVE_MODE == u8_stack_mode) || (MODBUS_ASCII_SLAVE_MODE == u8_stack_mode))
                && (NULL == pt_slave_map_init))
        {
            u32_status = ERR_STACK_INIT;
            DEBUG_PRINT("\nSlave map initialisation not done\n");
            break;
        }
        if ((NULL == pt_serial_stack_init_info) || (NULL == pt_serial_gpio_cfg_t))
        {
            u32_status = ERR_INVALID_STACK_INIT_PARAMS;
            DEBUG_PRINT("\nSerial stack initialise paramaters invalid\n");
            break;
        }

        if ((MODBUS_RTU_MASTER_MODE != u8_stack_mode) && (MODBUS_ASCII_MASTER_MODE != u8_stack_mode)
                && (MODBUS_RTU_SLAVE_MODE != u8_stack_mode) && (MODBUS_ASCII_SLAVE_MODE != u8_stack_mode))
        {
            u32_status = ERR_INVALID_STACK_MODE;
            DEBUG_PRINT("\nInvalid stack mode specified\n");
            break;
        }
        else
        {
            gt_serial_stack_info.u8_stack_mode = u8_stack_mode;
        }

        if ((MODBUS_RTU_SLAVE_MODE == u8_stack_mode) || (MODBUS_ASCII_SLAVE_MODE == u8_stack_mode))
        {
            if ((u8_slave_id > MAX_SLAVE_ID) || (u8_slave_id < MIN_SLAVE_ID))
            {
                u32_status = ERR_INVALID_SLAVE_ID;
                DEBUG_PRINT("\nInvalid slave ID (Valid range : 1-247)\n");
                break;
            }
            else
            {
                gt_serial_stack_info.u8_slave_id = u8_slave_id;
            }
        }
        else
        {
            /* Validate response timeout */
            if ((pt_serial_stack_init_info->u32_response_timeout_ms < MIN_RESPONSE_TIMEOUT_MS)
                    || (pt_serial_stack_init_info->u32_response_timeout_ms > MAX_RESPONSE_TIMEOUT_MS))
            {
                u32_status = ERR_INVALID_STACK_INIT_PARAMS;
                DEBUG_PRINT("\nInvalid response timeout (Valid range : 1-60s)\n");
                break;
            }
            else
            {
                gt_serial_stack_info.u32_response_timeout_us = MILLI_TO_MICRO(
                        pt_serial_stack_init_info->u32_response_timeout_ms);
            }

            /* Validate turnaround delay */
            if ((pt_serial_stack_init_info->u32_turnaround_delay_ms < MIN_TURNAROUND_DELAY_MS)
                    || (pt_serial_stack_init_info->u32_turnaround_delay_ms > MAX_TURNAROUND_DELAY_MS))
            {
                u32_status = ERR_INVALID_STACK_INIT_PARAMS;
                DEBUG_PRINT("\nInvalid turnaround timeout (Valid range : 200-300ms)\n");
                break;
            }
            else
            {
                gt_serial_stack_info.u32_turnaround_delay_us = MILLI_TO_MICRO(
                        pt_serial_stack_init_info->u32_turnaround_delay_ms);
            }

            /* Validate retry count */
            if (pt_serial_stack_init_info->u8_retry_count > MAX_RETRY_COUNT)
            {
                u32_status = ERR_INVALID_STACK_INIT_PARAMS;
                DEBUG_PRINT("\nInvalid retry count (Valid range : 0-10)\n");
                break;
            }
            else
            {
                gt_serial_stack_info.u8_retry_count = pt_serial_stack_init_info->u8_retry_count;
            }
        }

        if ((MODBUS_RTU_SLAVE_MODE == u8_stack_mode) || (MODBUS_RTU_MASTER_MODE == u8_stack_mode))
        {
            if (pt_serial_stack_init_info->u32_interframe_timeout_us > MAX_INTER_FRAME_TIME_OUT_US)
            {
                u32_status = ERR_INVALID_STACK_INIT_PARAMS;
                DEBUG_PRINT("\nInvalid interframe timeout (Max value : 5ms)\n");
                break;
            }
            else
            {
                /* For baud rate greater than 19200bps, the values to be set for inter character delay
                 and inter frame delay are specified by the MODBUS specification as 750us and 1.750us
                 respectively. */
                if (UART_BAUD_19200 < (pt_serial_stack_init_info->u32_baud_rate))
                {
                    gt_serial_stack_info.u32_interchar_timeout_us = DELAY_INTR_CHAR;
                    gt_serial_stack_info.u32_interframe_timeout_us = DELAY_INTR_FRAME;
                }
                else
                {
                    gt_serial_stack_info.u32_interchar_timeout_us = (uint32_t) (INTER_CHAR_DELAY_TIMEOUT_US(
                            pt_serial_stack_init_info->u32_baud_rate));

                    if (INTER_FRAME_DELAY_TIMEOUT_US(pt_serial_stack_init_info->u32_baud_rate)
                            > pt_serial_stack_init_info->u32_interframe_timeout_us)
                    {
                        gt_serial_stack_info.u32_interframe_timeout_us = (uint32_t) (INTER_FRAME_DELAY_TIMEOUT_US(
                                pt_serial_stack_init_info->u32_baud_rate));
                    }
                    else
                    {
                        gt_serial_stack_info.u32_interframe_timeout_us =
                                pt_serial_stack_init_info->u32_interframe_timeout_us;
                    }
                }
            }
        }
        else if ((MODBUS_ASCII_SLAVE_MODE == u8_stack_mode) || (MODBUS_ASCII_MASTER_MODE == u8_stack_mode))
        {
            if ((0 == pt_serial_stack_init_info->u32_interchar_timeout_us)
                    || (pt_serial_stack_init_info->u32_interchar_timeout_us > MAX_ASCII_INTER_CHAR_DELAY_US))
            {
                u32_status = ERR_INVALID_STACK_INIT_PARAMS;
                DEBUG_PRINT("\nInvalid interchar timeout (Max value : 4s)\n");
                break;
            }
            else
            {
                gt_serial_stack_info.u32_interchar_timeout_us = pt_serial_stack_init_info->u32_interchar_timeout_us;
            }
        }

        if ((UART_CHANNEL_0 == pt_serial_stack_init_info->u8_uart_channel)
                || (UART_CHANNEL_1 == pt_serial_stack_init_info->u8_uart_channel))
        {
            gt_serial_stack_info.u8_uart_channel = pt_serial_stack_init_info->u8_uart_channel;
        }
        else
        {
            u32_status = ERR_INVALID_STACK_INIT_PARAMS;
            DEBUG_PRINT("\nInvalid UART channel\n");
            break;
        }

        if ((TAU_CHANNEL_0 == pt_serial_stack_init_info->u8_timer_channel)
                || (TAU_CHANNEL_1 == pt_serial_stack_init_info->u8_timer_channel))
        {
            gt_serial_stack_info.u8_timer_channel = pt_serial_stack_init_info->u8_timer_channel;
        }
        else
        {
            u32_status = ERR_INVALID_STACK_INIT_PARAMS;
            DEBUG_PRINT("\nInvalid timer channel\n");
            break;
        }

        if ((pt_serial_gpio_cfg_t->fp_gpio_init_ptr == NULL) || (pt_serial_gpio_cfg_t->fp_gpio_reset_ptr == NULL)
                || (pt_serial_gpio_cfg_t->fp_gpio_set_ptr == NULL))
        {
            u32_status = ERR_INVALID_STACK_INIT_PARAMS;
            DEBUG_PRINT("\nInvalid GPIO configuration\n");
            break;
        }
        else
        {
            gt_serial_stack_info.fp_gpio_init_ptr = pt_serial_gpio_cfg_t->fp_gpio_init_ptr;
            gt_serial_stack_info.fp_gpio_reset_ptr = pt_serial_gpio_cfg_t->fp_gpio_reset_ptr;
            gt_serial_stack_info.fp_gpio_set_ptr = pt_serial_gpio_cfg_t->fp_gpio_set_ptr;
        }

        /** Initialize the GPIO used for RS485 direction control */
        gt_serial_stack_info.fp_gpio_init_ptr ();

        /** Disable the RS485 Transmit. In master mode, Transmit is enabled on demand */
        gt_serial_stack_info.fp_gpio_reset_ptr ();
        if ((MODBUS_RTU_MASTER_MODE == u8_stack_mode) || (MODBUS_ASCII_MASTER_MODE == u8_stack_mode))
        {
            /** Serial data will be accepted only after sending a valid request */
            START_IGNORING_SERIAL_DATA();
        }
        else
        {
            START_ACCEPTING_SERIAL_DATA();
        }

        if ((MODBUS_RTU_SLAVE_MODE == u8_stack_mode) || (MODBUS_RTU_MASTER_MODE == u8_stack_mode))
        {
            u8_bit_length = UART_LEN_8BIT;
        }
        else
        {
            u8_bit_length = UART_LEN_7BIT;
        }

        u32_status = uart_init_modbus (pt_serial_stack_init_info->u32_baud_rate);


        if (ERR_OK != u32_status)
        {
            u32_status = ERR_INVALID_STACK_INIT_PARAMS;
            DEBUG_PRINT("\nUART initialisation failed\n");
            break;
        }

        /** Initialise timer for Inter character and Inter frame delay */
        u32_status = Modbus_timer_init();
        if (ERR_OK != u32_status)
        {
            u32_status = ERR_INVALID_STACK_INIT_PARAMS;
            DEBUG_PRINT("\nTimer initialisation failed\n");
            break;
        }

        /** Activate Serial task */
        u32_status = (uint32_t) Modbus_rtos_create_task (MODBUS_TASK_ID_SERIAL);
        if (ERR_OK != u32_status)
        {
            u32_status = ERR_STACK_INIT;
            DEBUG_PRINT("\nSerial process task activation failed\n");
            break;
        }

        /** Activate Serial receive Task */
        u32_status = (uint32_t) Modbus_rtos_create_task (MODBUS_TASK_ID_SERIAL_RECEIVE);
        if (ERR_OK != u32_status)
        {
            u32_status = ERR_STACK_INIT;
            DEBUG_PRINT("\nSerial process task activation failed\n");
            break;
        }

        /** Clear Serial Event flag */
        u32_status =  Modbus_rtos_clear_eventgroup(MODBUS_EVENTGROUP_ID_SERIAL,ALL_EVENT_FLG);

        if (ERR_OK != u32_status)
        {
            u32_status = ERR_STACK_INIT;
            DEBUG_PRINT("\nSerial flag clear failed\n");
            break;
        }

        /** Initially  no timer is started */
        Modbus_timer_stop ();
    }
    while (0);

    return u32_status;
}

/** @brief Modbus serial frame packet
 *
 *  This function frames a packet with the information provided by the user application.
 *  Depending on the mode of the stack, structure is passed to corresponding functions.
 *  For RTU (both master and slave), Modbus_rtu_frame_pkt() is invoked. Similarly for ASCII (both master and slave),
 *  Modbus_ascii_frame_pkt() is invoked.If the stack is in Slave mode additional framing is needed which is done by
 *  invoking the Modbus_slave_frame_response().
 *
 *  @param[out]     pu8_mb_snd_pkt                  Pointer to the array storing packet to be send.
 *  @param[out]     pu32_snd_pkt_len                Length of the packet framed
 *  @param[in,out]  pt_mbserial_queue_elmnt         Structure pointer containing user information
 *
 *  @retval void
 */
void_t Modbus_serial_frame_pkt(
                               puint8_t                 pu8_mb_snd_pkt,
                               puint32_t                pu32_snd_pkt_len,
                               p_mbserial_queue_elmnt_t pt_mbserial_queue_elmnt)
{
  if ((MODBUS_ASCII_MASTER_MODE == MB_SERIAL_STACK_MODE) ||
      (MODBUS_RTU_MASTER_MODE == MB_SERIAL_STACK_MODE))
  {
    Modbus_master_frame_request(pt_mbserial_queue_elmnt);

    su8_req_slave_id      =  pt_mbserial_queue_elmnt->aru8_data_packet[SLAVE_ID_IDX];
    su8_req_func_code     =  pt_mbserial_queue_elmnt->aru8_data_packet[FUNC_CODE_IDX];
  }
  else if ((MODBUS_ASCII_SLAVE_MODE == MB_SERIAL_STACK_MODE) ||
           (MODBUS_RTU_SLAVE_MODE == MB_SERIAL_STACK_MODE))
  {
    Modbus_slave_frame_response(pt_mbserial_queue_elmnt);
  }

  if ((MODBUS_RTU_MASTER_MODE == MB_SERIAL_STACK_MODE) ||
      (MODBUS_RTU_SLAVE_MODE == MB_SERIAL_STACK_MODE))
  {
    Modbus_rtu_frame_pkt(pu8_mb_snd_pkt, pu32_snd_pkt_len, pt_mbserial_queue_elmnt);
  }
  else if ((MODBUS_ASCII_MASTER_MODE == MB_SERIAL_STACK_MODE) ||
           (MODBUS_ASCII_SLAVE_MODE == MB_SERIAL_STACK_MODE))
  {
    Modbus_ascii_frame_pkt(pu8_mb_snd_pkt, pu32_snd_pkt_len, pt_mbserial_queue_elmnt);
  }
}

/** @brief Modbus RTU frame packet
 *
 *  This function frames a packet for RTU device with the information provided by the user application.
 *  For calculating CRC, Modbus_rtu_crc_calculate() is used.
 *
 *  @param[out]    pu8_mb_snd_pkt              Pointer to the array storing packet to be send.
 *  @param[out]    pu32_snd_pkt_len            Length of the packet framed
 *  @param[in,out] pt_mbserial_queue_elmnt     Structure pointer containing user information
 *
 *  @retval void
 */
void_t Modbus_rtu_frame_pkt(
                            puint8_t                 pu8_mb_snd_pkt,
                            puint32_t                pu32_snd_pkt_len,
                            p_mbserial_queue_elmnt_t pt_mbserial_queue_elmnt)
{
  uint32_t u32_crc_val;
  uint32_t u32_idx;

  for(u32_idx = 0; u32_idx < pt_mbserial_queue_elmnt->u32_num_of_bytes;u32_idx++)
  {
    pu8_mb_snd_pkt[u32_idx] = pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx];
  }
  *pu32_snd_pkt_len = pt_mbserial_queue_elmnt->u32_num_of_bytes; /** Update the length of send packet */

  u32_crc_val = Modbus_rtu_crc_calculate(pu8_mb_snd_pkt, *pu32_snd_pkt_len); /** Calculate 16 bit CRC value */

  pu8_mb_snd_pkt[(*pu32_snd_pkt_len)++] = u32_crc_val & MASK_HIGH;  /** Lower byte  of 16 bit CRC value*/
  pu8_mb_snd_pkt[(*pu32_snd_pkt_len)++] = ((u32_crc_val & MASK_LOW) >> SHIFT_EIGHT_BIT); /** Higher byte of 16 bit CRC value*/
}

/** @brief Modbus ASCII frame packet
 *
 *  This function frames a packet for ASCII device with the information provided by
 *  the user application. For calculating LRC, calculate_lrc() is used.
 *
 *  @param[out]    pu8_mb_snd_pkt          Pointer to the array storing packet to be send.
 *  @param[out]    pu32_snd_pkt_len        Length of the packet framed
 *  @param[in,out] pt_mbserial_queue_elmnt Structure pointer containing user information
 *
 *  @retval void
 */
void_t Modbus_ascii_frame_pkt(
                              puint8_t                 pu8_mb_snd_pkt,
                              puint32_t                pu32_snd_pkt_len,
                              p_mbserial_queue_elmnt_t pt_mbserial_queue_elmnt)
{
  uint8_t u8_lrc_val;

  /** 8 bit LRC is calculated */
  u8_lrc_val = Modbus_ascii_lrc_calculate(pt_mbserial_queue_elmnt->aru8_data_packet, pt_mbserial_queue_elmnt->u32_num_of_bytes);
  /** LRC value is added to data packet */
  pt_mbserial_queue_elmnt->aru8_data_packet[pt_mbserial_queue_elmnt->u32_num_of_bytes++] =  u8_lrc_val;

  /** start character 'COLON ' is added to the send packet */
  pu8_mb_snd_pkt[ASCII_START_CHAR_IDX] = ASCII_START_CHAR;

  /** The data packet is converted to ascii format and stored into the  send packet */
  Modbus_rtu_to_ascii(pt_mbserial_queue_elmnt->aru8_data_packet,
                      pt_mbserial_queue_elmnt->u32_num_of_bytes,
                      (pu8_mb_snd_pkt+ASCII_CONVERT_START_IDX), pu32_snd_pkt_len);

  (*pu32_snd_pkt_len)++;
  /** Adds the terminating characters CR and LF to the end of the send packet */
  pu8_mb_snd_pkt[(*pu32_snd_pkt_len)++] = ASCII_END_CHAR_CR;
  pu8_mb_snd_pkt[(*pu32_snd_pkt_len)++] = ASCII_END_CHAR_LF;
}

/** @brief Modbus serial send packet
 *
 *  This function sends the prepared packet to lower layer (transport layer).
 *
 *  @param[in] pu8_mb_snd_pkt       Pointer to the MODBUS send packet array.
 *  @param[in] u32_snd_pkt_len      Length of the MODBUS send packet
 *
 *  @retval void
 */
void_t Modbus_serial_send_pkt(
                              puint8_t pu8_mb_snd_pkt,
                              uint32_t u32_snd_pkt_len)
{
  Modbus_serial_send(pu8_mb_snd_pkt, u32_snd_pkt_len);
}

/** @brief MODBUS serial send packet
 *
 *  This function sends the prepared packet through UART.
 *  Depending on the mode of the stack, the corresponding functions are invoked.
 *  For RTU (both master and slave), Modbus_rtu_send() is invoked. Similarly for ASCII (both master and slave)
 *  Modbus_ascii_send() is invoked.
 *
 *  @param[in] pu8_mb_snd_pkt       Pointer to the MODBUS send packet array.
 *  @param[in] u32_snd_pkt_len      Length of the MODBUS send packet
 *
 *  @retval void
 */
void_t Modbus_serial_send(
                          puint8_t pu8_mb_snd_pkt,
                          uint32_t u32_snd_pkt_len)
{
  Modbus_RS485_TX_enable();                          /** Transceiver is switched to transmission mode */
  Modbus_uart_write(pu8_mb_snd_pkt,u32_snd_pkt_len); /** Sends data to UART */
  Modbus_RS485_TX_disable();                         /** Transceiver is switched to reception mode */
}

/** @brief MODBUS serial parse packet
 *
 *  This function parse the received packet and updates the structure that contains information to be provided to the user.
 *  Depending on the mode of the stack, the corresponding functions are invoked.
 *  For RTU (both master and slave), Modbus_rtu_parse_pkt() is invoked. Similarly for ASCII (both master and slave)
 *  Modbus_ascii_parse_pkt() is invoked.
 *
 *  @param[in]    pu8_mb_recv_pkt       Pointer to the MODBUS receive packet array
 *  @param[in]    pu32_recv_pkt_len     Length of the MODBUS receive packet
 *  @param[out]  pt_mbserial_queue_elmnt    Structure pointer that contains information to be provided to the user
 *
 *  @retval ERR_OK on parsing of packet received is successful
 *  @retval ERR_MEM_ALLOC if the memory allocation fail
 *  @retval ERR_SLAVE_ID_MISMATCH if master receives a response from another slave (not from the requested slave)
 *  @retval ERR_CRC_CHECK if CRC validation fails for RTU stack mode
 *  @retval ERR_LRC_CHECK if LRC validation fails for ASCII stack mode
 *  @retval ERR_FUN_CODE_MISMATCH if master receives a response for another function code(not for the requested function code)
 *  @retval ERR_ILLEGAL_FUNCTION if the function code is invalid or if function code is disabled in the stack
 *  @retval ERR_INVALID_SLAVE_ID if the slave ID is invalid
 *  @retval ERR_ILLEGAL_DATA_VALUE if data value given is invalid
 *  @retval ERR_OK_WITH_NO_RESPONSE if no response for broadcast packet is required
 *  @retval ERR_MSG_SIZE_OVER if the data size of the message exceeds the maximum length
 */
uint32_t Modbus_serial_parse_pkt(
                                 puint8_t pu8_mb_recv_pkt,
                                 puint32_t pu32_recv_pkt_len,
                                 p_mbserial_queue_elmnt_t pt_mbserial_queue_elmnt)
{
  uint32_t u32_status = ERR_OK;

  if ((MODBUS_RTU_MASTER_MODE == MB_SERIAL_STACK_MODE)
      || (MODBUS_RTU_SLAVE_MODE == MB_SERIAL_STACK_MODE))
  {
    u32_status = Modbus_rtu_parse_pkt(pu8_mb_recv_pkt, pu32_recv_pkt_len, pt_mbserial_queue_elmnt);
  }
  else if ((MODBUS_ASCII_MASTER_MODE == MB_SERIAL_STACK_MODE)
           || (MODBUS_ASCII_SLAVE_MODE == MB_SERIAL_STACK_MODE))
  {
    u32_status = Modbus_ascii_parse_pkt(pu8_mb_recv_pkt, pu32_recv_pkt_len, pt_mbserial_queue_elmnt);
  }

  return u32_status;
}

/** @brief MODBUS RTU parse packet
 *
 *  This function parses the packet received from UART. The structure that contains information to be provided to the user is updated.
 *
 *  @param[in]   pu8_mb_recv_pkt             Pointer to the MODBUS receive packet array.
 *  @param[in]   pu32_recv_pkt_len           Length of the MODBUS receive packet
 *  @param[out]  pt_mbserial_queue_elmnt     Structure pointer that contains information to be provided to the user
 *
 *  @retval ERR_OK on parsing of packet received is successful
 *  @retval ERR_SLAVE_ID_MISMATCH if master receives a response from another slave (not from the requested slave)
 *  @retval ERR_FUN_CODE_MISMATCH if master receives a response for another function code(not for the requested function code)
 *  @retval ERR_CRC_CHECK if CRC validation fails for RTU stack mode
 *  @retval ERR_ILLEGAL_FUNCTION if the function code is invalid or if function code is disabled in the stack
 *  @retval ERR_INVALID_SLAVE_ID if the slave ID is invalid
 *  @retval ERR_ILLEGAL_DATA_VALUE if data value given is invalid
 *  @retval ERR_OK_WITH_NO_RESPONSE if no response for broadcast packet is required
 *  @retval ERR_MSG_SIZE_OVER if the data size of the message exceeds the maximum length
 */
uint32_t Modbus_rtu_parse_pkt(
                              puint8_t pu8_mb_recv_pkt,
                              puint32_t pu32_recv_pkt_len,
                              p_mbserial_queue_elmnt_t pt_mbserial_queue_elmnt)
{
  uint32_t u32_status = ERR_OK;

  if(MAX_DATA_SIZE < *pu32_recv_pkt_len)
  {
    u32_status = ERR_MSG_SIZE_OVER;
    DEBUG_PRINT("\nReceived too long packet.\n");
  }
  else
  {
    if (MODBUS_RTU_MASTER_MODE == MB_SERIAL_STACK_MODE)
    {
      u32_status = Modbus_master_parse_pkt(pu8_mb_recv_pkt, pu32_recv_pkt_len, pt_mbserial_queue_elmnt);
    }
    else
    {
      u32_status = Modbus_slave_parse_pkt(pu8_mb_recv_pkt, pu32_recv_pkt_len, pt_mbserial_queue_elmnt);
    }
  }
  return u32_status;
}

/** @brief MODBUS ASCII parse packet
 *
 *  This function parses the packet received from UART. The structure that contains information to be provided to the user is updated.
 *
 *  @param[in]    pu8_mb_recv_pkt            Pointer to the MODBUS receive packet array.
 *  @param[in]    pu32_recv_pkt_len          Length of the MODBUS receive packet
 *  @param[out]   pt_mbserial_queue_elmnt    Structure pointer that contains information to be provided to the user
 *
 *  @retval ERR_OK on parsing of packet received is successful
 *  @retval ERR_MEM_ALLOC if the memory allocation fail
 *  @retval ERR_SLAVE_ID_MISMATCH if master receives a response from another slave (not from the requested slave)
 *  @retval ERR_FUN_CODE_MISMATCH if master receives a response for another function code(not for the requested function code)
 *  @retval ERR_LRC_CHECK if LRC validation fails for ASCII stack mode
 *  @retval ERR_ILLEGAL_FUNCTION if the function code is invalid or if function code is disabled in the stack
 *  @retval ERR_INVALID_SLAVE_ID if the slave ID is invalid
 *  @retval ERR_ILLEGAL_DATA_VALUE if data value given is invalid
 *  @retval ERR_OK_WITH_NO_RESPONSE if no response for broadcast packet is required
 *  @retval ERR_MSG_SIZE_OVER if the data size of the message exceeds the maximum length
 */
uint32_t Modbus_ascii_parse_pkt(
                                puint8_t pu8_mb_recv_pkt,
                                puint32_t pu32_recv_pkt_len,
                                p_mbserial_queue_elmnt_t pt_mbserial_queue_elmnt)
{
  uint32_t u32_status = ERR_OK;
  puint8_t pu8_rtu_pkt = Modbus_malloc(*(pu32_recv_pkt_len)/2);
  uint32_t u32_rtu_pkt_size;

  if (NULL == pu8_rtu_pkt)
  {
    DEBUG_PRINT("\nMemory allocation failed\n");
    u32_status = ERR_MEM_ALLOC;
  }
  else
  {
    Modbus_ascii_to_rtu(gu8_mb_rcv_pkt, *pu32_recv_pkt_len, pu8_rtu_pkt, &u32_rtu_pkt_size);

    if((MAX_DATA_SIZE - 1) < u32_rtu_pkt_size)
    {
      u32_status = ERR_MSG_SIZE_OVER;
      DEBUG_PRINT("\nReceived too long packet.\n");
    }
    else
    {
      if (MODBUS_ASCII_MASTER_MODE == MB_SERIAL_STACK_MODE)
      {
        u32_status = Modbus_master_parse_pkt(pu8_rtu_pkt, &u32_rtu_pkt_size, pt_mbserial_queue_elmnt);
      }
      else
      {
        u32_status = Modbus_slave_parse_pkt(pu8_rtu_pkt, &u32_rtu_pkt_size, pt_mbserial_queue_elmnt);
      }
      if (NULL == pu8_rtu_pkt)
      {
        DEBUG_PRINT("\nMemory already freed\n");
      }
      else
      {
        Modbus_free(pu8_rtu_pkt);
      }
    }
  }

  return u32_status;
}

/** @brief MODBUS Master parse packet
 *
 *  This function parses the packet received from UART. The structure that contains information to be provided to the user is updated.
 *
 *  @param[in]    pu8_mb_recv_pkt            Pointer to the MODBUS receive packet array.
 *  @param[in]    pu32_recv_pkt_len          Length of the MODBUS receive packet
 *  @param[out]   pt_mbserial_queue_elmnt    Structure pointer that contains information to be provided to the user
 *
 *  @retval ERR_OK on parsing of packet received is successful
 *  @retval ERR_SLAVE_ID_MISMATCH if master receives a response from another slave (not from the requested slave)
 *  @retval ERR_FUN_CODE_MISMATCH if master receives a response for another function code(not for the requested function code)
 *  @retval ERR_LRC_CHECK if LRC validation fails for ASCII master stack mode
 *  @retval ERR_CRC_CHECK if CRC validation fails for RTU master stack mode
 *  @retval ERR_ILLEGAL_FUNCTION if the function code is invalid or if function code is disabled in the stack
 *  @retval ERR_INVALID_SLAVE_ID if the slave ID is invalid
 *  @retval ERR_ILLEGAL_DATA_VALUE if data value given is invalid
 */
uint32_t Modbus_master_parse_pkt(
                                 puint8_t pu8_mb_recv_pkt,
                                 puint32_t pu32_recv_pkt_len,
                                 p_mbserial_queue_elmnt_t pt_mbserial_queue_elmnt)
{
  uint32_t u32_status = ERR_OK;
  uint32_t u32_idx1;
  uint32_t u32_idx2;
  uint32_t u32_recv_len;
  u32_recv_len = *pu32_recv_pkt_len;

  memset(pt_mbserial_queue_elmnt->aru8_data_packet, 0, MAX_DATA_SIZE);

  for (u32_idx1 = 0; u32_idx1 < u32_recv_len; u32_idx1++)
  {
    pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx1] = pu8_mb_recv_pkt[u32_idx1];
  }

  pt_mbserial_queue_elmnt->u32_num_of_bytes = u32_recv_len;

  u32_status = Modbus_master_validate_pkt(pt_mbserial_queue_elmnt);

  if (ERR_OK == u32_status)
  {
    switch (pt_mbserial_queue_elmnt->aru8_data_packet[FUNC_CODE_IDX])
    {
    case FUNC_CODE_READ_COIL:
    case EXP_CODE_READ_COIL:
      {
        ((p_resp_read_coils_t)pt_mbserial_queue_elmnt->pu8_output_response)->u8_slave_id       =
          pt_mbserial_queue_elmnt->aru8_data_packet[SLAVE_ID_IDX];
          if (EXP_CODE_READ_COIL == pt_mbserial_queue_elmnt->aru8_data_packet[FUNC_CODE_IDX])
          {
            ((p_resp_read_coils_t)pt_mbserial_queue_elmnt->pu8_output_response)->u8_exception_code =
              pt_mbserial_queue_elmnt->aru8_data_packet[EXP_CODE_IDX];
          }
          else
          {
            ((p_resp_read_coils_t)pt_mbserial_queue_elmnt->pu8_output_response)->u8_exception_code = 0;
            ((p_resp_read_coils_t)pt_mbserial_queue_elmnt->pu8_output_response)->u8_num_of_bytes   =
              pt_mbserial_queue_elmnt->aru8_data_packet[NUM_OF_BYT_IDX];
              for (u32_idx1 = DATA_IDX, u32_idx2 = 0;
                   u32_idx2 < pt_mbserial_queue_elmnt->aru8_data_packet[NUM_OF_BYT_IDX];
                   u32_idx1++, u32_idx2++)
              {
                ((p_resp_read_coils_t)pt_mbserial_queue_elmnt->pu8_output_response)->aru8_data[u32_idx2] =
                  pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx1];
              }
          }
      }
      break;
    case FUNC_CODE_READ_INPUT:
    case EXP_CODE_READ_INPUT:
      {
        ((p_resp_read_inputs_t)pt_mbserial_queue_elmnt->pu8_output_response)->u8_slave_id       =
          pt_mbserial_queue_elmnt->aru8_data_packet[SLAVE_ID_IDX];
          if (EXP_CODE_READ_INPUT == pt_mbserial_queue_elmnt->aru8_data_packet[FUNC_CODE_IDX])
          {
            ((p_resp_read_inputs_t)pt_mbserial_queue_elmnt->pu8_output_response)->u8_exception_code =
              pt_mbserial_queue_elmnt->aru8_data_packet[EXP_CODE_IDX];
          }
          else
          {
            ((p_resp_read_inputs_t)pt_mbserial_queue_elmnt->pu8_output_response)->u8_exception_code = 0;
            ((p_resp_read_inputs_t)pt_mbserial_queue_elmnt->pu8_output_response)->u8_num_of_bytes   =
              pt_mbserial_queue_elmnt->aru8_data_packet[NUM_OF_BYT_IDX];
              for (u32_idx1 = DATA_IDX, u32_idx2 = 0;
                   u32_idx2 < pt_mbserial_queue_elmnt->aru8_data_packet[NUM_OF_BYT_IDX];
                   u32_idx1++, u32_idx2++)
              {
                ((p_resp_read_inputs_t)pt_mbserial_queue_elmnt->pu8_output_response)->aru8_data[u32_idx2] =
                  pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx1];
              }
          }
      }
      break;
    case FUNC_CODE_READ_HOLD_REG:
    case EXP_CODE_READ_HOLD_REG:
      {
        ((p_resp_read_holding_reg_t)pt_mbserial_queue_elmnt->pu8_output_response)->u8_slave_id       =
          pt_mbserial_queue_elmnt->aru8_data_packet[SLAVE_ID_IDX];
          if (EXP_CODE_READ_HOLD_REG == pt_mbserial_queue_elmnt->aru8_data_packet[FUNC_CODE_IDX])
          {
            ((p_resp_read_holding_reg_t)pt_mbserial_queue_elmnt->pu8_output_response)->u8_exception_code =
              pt_mbserial_queue_elmnt->aru8_data_packet[EXP_CODE_IDX];
          }
          else
          {
            ((p_resp_read_holding_reg_t)pt_mbserial_queue_elmnt->pu8_output_response)->u8_exception_code = 0;
            ((p_resp_read_holding_reg_t)pt_mbserial_queue_elmnt->pu8_output_response)->u8_num_of_bytes   =
              pt_mbserial_queue_elmnt->aru8_data_packet[NUM_OF_BYT_IDX];
              for (u32_idx1 = DATA_IDX, u32_idx2 = 0;
                   u32_idx2 < (pt_mbserial_queue_elmnt->aru8_data_packet[NUM_OF_BYT_IDX] / 2);
                   u32_idx1 += MB_REGISTER_SIZE, u32_idx2++)
              {
                ((p_resp_read_holding_reg_t)pt_mbserial_queue_elmnt->pu8_output_response)->aru16_data[u32_idx2] =
                  UINT8_TO_UINT16(pt_mbserial_queue_elmnt->aru8_data_packet, u32_idx1);
              }
          }
      }
      break;
    case FUNC_CODE_READ_INPUT_REG:
    case EXP_CODE_READ_INPUT_REG:
      {
        ((p_resp_read_input_reg_t)pt_mbserial_queue_elmnt->pu8_output_response)->u8_slave_id       =
          pt_mbserial_queue_elmnt->aru8_data_packet[SLAVE_ID_IDX];
          if (EXP_CODE_READ_INPUT_REG == pt_mbserial_queue_elmnt->aru8_data_packet[FUNC_CODE_IDX])
          {
            ((p_resp_read_input_reg_t)pt_mbserial_queue_elmnt->pu8_output_response)->u8_exception_code =
              pt_mbserial_queue_elmnt->aru8_data_packet[EXP_CODE_IDX];
          }
          else
          {
            ((p_resp_read_input_reg_t)pt_mbserial_queue_elmnt->pu8_output_response)->u8_exception_code = 0;
            ((p_resp_read_input_reg_t)pt_mbserial_queue_elmnt->pu8_output_response)->u8_num_of_bytes   =
              pt_mbserial_queue_elmnt->aru8_data_packet[NUM_OF_BYT_IDX];
              for (u32_idx1 = DATA_IDX, u32_idx2 = 0;
                   u32_idx2 < (pt_mbserial_queue_elmnt->aru8_data_packet[NUM_OF_BYT_IDX] / 2);
                   u32_idx1 += MB_REGISTER_SIZE, u32_idx2++)
              {
                ((p_resp_read_input_reg_t)pt_mbserial_queue_elmnt->pu8_output_response)->aru16_data[u32_idx2] =
                  UINT8_TO_UINT16(pt_mbserial_queue_elmnt->aru8_data_packet, u32_idx1);
              }
          }
      }
      break;
    case FUNC_CODE_WRITE_SINGLE_COIL:
    case EXP_CODE_WRITE_SINGLE_COIL:
      {
        ((p_resp_write_single_coil_t)pt_mbserial_queue_elmnt->pu8_output_response)->u8_slave_id       =
          pt_mbserial_queue_elmnt->aru8_data_packet[SLAVE_ID_IDX];
          if (EXP_CODE_WRITE_SINGLE_COIL == pt_mbserial_queue_elmnt->aru8_data_packet[FUNC_CODE_IDX])
          {
            ((p_resp_write_single_coil_t)pt_mbserial_queue_elmnt->pu8_output_response)->u8_exception_code =
              pt_mbserial_queue_elmnt->aru8_data_packet[EXP_CODE_IDX];
          }
          else
          {
            ((p_resp_write_single_coil_t)pt_mbserial_queue_elmnt->pu8_output_response)->u8_exception_code = 0;
            (((p_resp_write_single_coil_t)pt_mbserial_queue_elmnt->pu8_output_response)->u16_output_addr) =
              UINT8_TO_UINT16(pt_mbserial_queue_elmnt->aru8_data_packet, ADDRESS_IDX);
              ((p_resp_write_single_coil_t)pt_mbserial_queue_elmnt->pu8_output_response)->u16_output_value  =
                UINT8_TO_UINT16(pt_mbserial_queue_elmnt->aru8_data_packet, REG_VALUE_IDX);
          }
      }
      break;
    case FUNC_CODE_WRITE_SINGLE_REG:
    case EXP_CODE_WRITE_SINGLE_REG:
      {
        ((p_resp_write_single_reg_t)pt_mbserial_queue_elmnt->pu8_output_response)->u8_slave_id         =
          pt_mbserial_queue_elmnt->aru8_data_packet[SLAVE_ID_IDX];
          if (EXP_CODE_WRITE_SINGLE_REG == pt_mbserial_queue_elmnt->aru8_data_packet[FUNC_CODE_IDX])
          {
            ((p_resp_write_single_reg_t)pt_mbserial_queue_elmnt->pu8_output_response)->u8_exception_code   =
              pt_mbserial_queue_elmnt->aru8_data_packet[EXP_CODE_IDX];
          }
          else
          {
            ((p_resp_write_single_reg_t)pt_mbserial_queue_elmnt->pu8_output_response)->u8_exception_code = 0;
            (((p_resp_write_single_reg_t)pt_mbserial_queue_elmnt->pu8_output_response)->u16_register_addr) =
              UINT8_TO_UINT16(pt_mbserial_queue_elmnt->aru8_data_packet, ADDRESS_IDX);
              ((p_resp_write_single_reg_t)pt_mbserial_queue_elmnt->pu8_output_response)->u16_register_value  =
                UINT8_TO_UINT16(pt_mbserial_queue_elmnt->aru8_data_packet, REG_VALUE_IDX);
          }
      }
      break;
    case FUNC_CODE_WRITE_MULTIPLE_COIL:
    case EXP_CODE_WRITE_MULTIPLE_COIL:
      {
        ((p_resp_write_multiple_coils_t)pt_mbserial_queue_elmnt->pu8_output_response)->u8_slave_id        =
          pt_mbserial_queue_elmnt->aru8_data_packet[SLAVE_ID_IDX];
          if (EXP_CODE_WRITE_MULTIPLE_COIL == pt_mbserial_queue_elmnt->aru8_data_packet[FUNC_CODE_IDX])
          {
            ((p_resp_write_multiple_coils_t)pt_mbserial_queue_elmnt->pu8_output_response)->u8_exception_code  =
              pt_mbserial_queue_elmnt->aru8_data_packet[EXP_CODE_IDX];
          }
          else
          {
            ((p_resp_write_multiple_coils_t)pt_mbserial_queue_elmnt->pu8_output_response)->u8_exception_code = 0;
            (((p_resp_write_multiple_coils_t)pt_mbserial_queue_elmnt->pu8_output_response)->u16_start_addr)   =
              UINT8_TO_UINT16(pt_mbserial_queue_elmnt->aru8_data_packet, ADDRESS_IDX);
              ((p_resp_write_multiple_coils_t)pt_mbserial_queue_elmnt->pu8_output_response)->u16_num_of_outputs =
                UINT8_TO_UINT16(pt_mbserial_queue_elmnt->aru8_data_packet, REG_VALUE_IDX);
          }
      }
      break;
    case FUNC_CODE_WRITE_MULTIPLE_REG:
    case EXP_CODE_WRITE_MULTIPLE_REG:
      {
        ((p_resp_write_multiple_reg_t)pt_mbserial_queue_elmnt->pu8_output_response)->u8_slave_id       =
          pt_mbserial_queue_elmnt->aru8_data_packet[SLAVE_ID_IDX];
          if (EXP_CODE_WRITE_MULTIPLE_REG == pt_mbserial_queue_elmnt->aru8_data_packet[FUNC_CODE_IDX])
          {
            ((p_resp_write_multiple_reg_t)pt_mbserial_queue_elmnt->pu8_output_response)->u8_exception_code =
              pt_mbserial_queue_elmnt->aru8_data_packet[EXP_CODE_IDX];
          }
          else
          {
            ((p_resp_write_multiple_reg_t)pt_mbserial_queue_elmnt->pu8_output_response)->u8_exception_code = 0;
            (((p_resp_write_multiple_reg_t)pt_mbserial_queue_elmnt->pu8_output_response)->u16_start_addr)  =
              UINT8_TO_UINT16(pt_mbserial_queue_elmnt->aru8_data_packet, ADDRESS_IDX);
              ((p_resp_write_multiple_reg_t)pt_mbserial_queue_elmnt->pu8_output_response)->u16_num_of_reg    =
                UINT8_TO_UINT16(pt_mbserial_queue_elmnt->aru8_data_packet, REG_VALUE_IDX);
          }
      }
      break;
    case FUNC_CODE_READ_WRITE_MULTIPLE_REG:
    case EXP_CODE_READ_WRITE_MULTIPLE_REG:
      {
        ((p_resp_read_write_multiple_reg_t)pt_mbserial_queue_elmnt->pu8_output_response)->u8_slave_id       =
          pt_mbserial_queue_elmnt->aru8_data_packet[SLAVE_ID_IDX];
          if (EXP_CODE_READ_WRITE_MULTIPLE_REG == pt_mbserial_queue_elmnt->aru8_data_packet[FUNC_CODE_IDX])
          {
            ((p_resp_read_write_multiple_reg_t)pt_mbserial_queue_elmnt->pu8_output_response)->u8_exception_code =
              pt_mbserial_queue_elmnt->aru8_data_packet[EXP_CODE_IDX];
          }
          else
          {
            ((p_resp_read_write_multiple_reg_t)pt_mbserial_queue_elmnt->pu8_output_response)->u8_exception_code = 0;
            ((p_resp_read_write_multiple_reg_t)pt_mbserial_queue_elmnt->pu8_output_response)->u8_num_of_bytes   =
              pt_mbserial_queue_elmnt->aru8_data_packet[NUM_OF_BYT_IDX];
              for(u32_idx1 = DATA_IDX, u32_idx2 = 0;
                  u32_idx2 < (pt_mbserial_queue_elmnt->aru8_data_packet[NUM_OF_BYT_IDX] / 2);
                  u32_idx2++, u32_idx1 += MB_REGISTER_SIZE)
              {
                ((p_resp_read_write_multiple_reg_t)pt_mbserial_queue_elmnt->pu8_output_response)->aru16_read_data[u32_idx2] =
                  UINT8_TO_UINT16(pt_mbserial_queue_elmnt->aru8_data_packet, u32_idx1);
              }
          }
      }
      break;
    default:
      break;
    }
  }
  return u32_status;
}

 /** @brief MODBUS Slave parse packet
 *
 *  This function parses the packet received from UART. The structure that contains information to be provided to the user is updated.
 *
 *  @param[in]    pu8_mb_recv_pkt            Pointer to the MODBUS receive packet array.
 *  @param[in]    pu32_recv_pkt_len          Length of the MODBUS receive packet
 *  @param[out]   pt_mbserial_queue_elmnt    Structure pointer that contains information to be provided to the user
 *
 *  @retval ERR_OK on parsing of packet received is successful
 *  @retval ERR_LRC_CHECK if LRC validation fails for ASCII slave stack mode
 *  @retval ERR_CRC_CHECK if CRC validation fails for RTU slave stack mode
 *  @retval ERR_ILLEGAL_FUNCTION if the function code is invalid or if function code is disabled in the stack
 *  @retval ERR_INVALID_SLAVE_ID if the slave ID is invalid
 *  @retval ERR_MEM_ALLOC if memory allocation fails
 *  @retval ERR_ILLEGAL_DATA_VALUE if data value given is invalid
 *  @retval ERR_OK_WITH_NO_RESPONSE if no response for broadcast packet is required
 */
uint32_t Modbus_slave_parse_pkt(
                                puint8_t pu8_mb_recv_pkt,
                                puint32_t pu32_recv_pkt_len,
                                p_mbserial_queue_elmnt_t pt_mbserial_queue_elmnt)
{
  uint32_t u32_status = ERR_OK;
  uint32_t u32_idx1;
  uint32_t u32_idx2;
  uint32_t u32_len;
  uint32_t u32_broadcast_packet;

  u32_len = *pu32_recv_pkt_len;
  /** parsing the array to request structure */
  for (u32_idx1 = 0; u32_idx1 < u32_len; u32_idx1++)
  {
    pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx1] = pu8_mb_recv_pkt[u32_idx1];
  }
  u32_broadcast_packet = (BROADCAST_ID == pt_mbserial_queue_elmnt->aru8_data_packet[0]) ? 1:0;
  pt_mbserial_queue_elmnt->u32_num_of_bytes = *pu32_recv_pkt_len;
  u32_status = Modbus_slave_validate_pkt(pt_mbserial_queue_elmnt);

  if (((ERR_CRC_CHECK == u32_status) || (ERR_LRC_CHECK == u32_status)) ||
      (ERR_INVALID_SLAVE_ID == u32_status) || (ERR_OK_WITH_NO_RESPONSE == u32_status))
  {
    /** No need to process */
  }
  else
  {
    switch (pt_mbserial_queue_elmnt->aru8_data_packet[1])
    {
    case FUNC_CODE_READ_COIL:
      {
        spt_req_read_coils = Modbus_malloc(sizeof(req_read_coils_t));
        if (NULL == spt_req_read_coils)
        {
          u32_status = ERR_MEM_ALLOC;
          DEBUG_PRINT("\nMemory allocation failed\n");
        }
        else
        {
          memset(spt_req_read_coils, 0, sizeof(req_read_coils_t));
        }
        spt_resp_read_coils = Modbus_malloc(sizeof(resp_read_coils_t));
        if(NULL == spt_resp_read_coils )
        {
          u32_status = ERR_MEM_ALLOC;
          DEBUG_PRINT("\nMemory allocation failed\n");
        }
        else
        {
          memset(spt_resp_read_coils, 0, sizeof(resp_read_coils_t));
        }
        if (NULL == pt_slave_map_init->fp_function_code1)
        {
          u32_status = ERR_ILLEGAL_FUNCTION;
        }
        if (ERR_OK == u32_status)
        {
          spt_req_read_coils->u8_slave_id      = pt_mbserial_queue_elmnt->aru8_data_packet[SLAVE_ID_IDX];
          spt_req_read_coils->u16_start_addr   = UINT8_TO_UINT16(pt_mbserial_queue_elmnt->aru8_data_packet, REQ_ADDRESS_IDX);
          spt_req_read_coils->u16_num_of_coils = UINT8_TO_UINT16(pt_mbserial_queue_elmnt->aru8_data_packet, REQ_QUANTITY_IDX);
          pt_slave_map_init->fp_function_code1(spt_req_read_coils, spt_resp_read_coils);
        }
        else if ((ERR_ILLEGAL_FUNCTION == u32_status) || (ERR_ILLEGAL_DATA_VALUE == u32_status))
        {
          spt_resp_read_coils->u8_slave_id       = pt_mbserial_queue_elmnt->aru8_data_packet[SLAVE_ID_IDX];
          spt_resp_read_coils->u8_exception_code = u32_status;
          u32_status = ERR_OK;
        }
        else
        {
          /** Discard the packet */
        }
        if (NULL == spt_req_read_coils)
        {
          DEBUG_PRINT("\nMemory already freed\n");
        }
        else
        {
          Modbus_free(spt_req_read_coils);
        }

        /** No need to process broadcast packet here. They are already taken care */
      }
      break;
    case FUNC_CODE_READ_INPUT:
      {
        spt_req_read_inputs = Modbus_malloc(sizeof(req_read_inputs_t));
        if (NULL == spt_req_read_inputs)
        {
          u32_status = ERR_MEM_ALLOC;
          DEBUG_PRINT("\nMemory allocation failed\n");
        }
        else
        {
          memset(spt_req_read_inputs, 0, sizeof(req_read_inputs_t));
        }
        spt_resp_read_inputs = Modbus_malloc(sizeof(resp_read_inputs_t));
        if (NULL == spt_resp_read_inputs)
        {
          u32_status = ERR_MEM_ALLOC;
          DEBUG_PRINT("\nMemory allocation failed\n");
        }
        else
        {
          memset(spt_resp_read_inputs, 0, sizeof(resp_read_inputs_t));
        }
        if (NULL == pt_slave_map_init->fp_function_code2)
        {
          u32_status = ERR_ILLEGAL_FUNCTION;
        }
        if (ERR_OK == u32_status)
        {
          spt_req_read_inputs->u8_slave_id       = pt_mbserial_queue_elmnt->aru8_data_packet[SLAVE_ID_IDX];
          spt_req_read_inputs->u16_start_addr    = UINT8_TO_UINT16(pt_mbserial_queue_elmnt->aru8_data_packet, REQ_ADDRESS_IDX);
          spt_req_read_inputs->u16_num_of_inputs = UINT8_TO_UINT16(pt_mbserial_queue_elmnt->aru8_data_packet, REQ_QUANTITY_IDX);
          pt_slave_map_init->fp_function_code2(spt_req_read_inputs, spt_resp_read_inputs);
        }
        else if ((ERR_ILLEGAL_FUNCTION == u32_status) || (ERR_ILLEGAL_DATA_VALUE == u32_status))
        {
          spt_resp_read_inputs->u8_slave_id       = pt_mbserial_queue_elmnt->aru8_data_packet[SLAVE_ID_IDX];
          spt_resp_read_inputs->u8_exception_code = u32_status;
          u32_status = ERR_OK;
        }
        else
        {
          /** Discard the packet */
        }
        if (NULL == spt_req_read_inputs)
        {
          DEBUG_PRINT("\nMemory already freed\n");
        }
        else
        {
          Modbus_free(spt_req_read_inputs);
        }

        /** No need to process broadcast packet here. They are already taken care */
      }
      break;
    case FUNC_CODE_READ_HOLD_REG:
      {
        spt_req_read_holding_reg = Modbus_malloc(sizeof(req_read_holding_reg_t));
        if (NULL == spt_req_read_holding_reg)
        {
          u32_status = ERR_MEM_ALLOC;
          DEBUG_PRINT("\nMemory allocation failed\n");
        }
        else
        {
          memset(spt_req_read_holding_reg, 0, sizeof(req_read_holding_reg_t));
        }

        spt_resp_read_holding_reg = Modbus_malloc(sizeof(resp_read_holding_reg_t));
        if (NULL == spt_resp_read_holding_reg )
        {
          u32_status = ERR_MEM_ALLOC;
          DEBUG_PRINT("\nMemory allocation failed\n");
        }
        else
        {
          memset(spt_resp_read_holding_reg, 0, sizeof(resp_read_holding_reg_t));
        }
        if (NULL == pt_slave_map_init->fp_function_code3)
        {
          u32_status = ERR_ILLEGAL_FUNCTION;
        }
        if (ERR_OK == u32_status)
        {
          spt_req_read_holding_reg->u8_slave_id    = pt_mbserial_queue_elmnt->aru8_data_packet[SLAVE_ID_IDX];
          
          spt_req_read_holding_reg->u16_start_addr = UINT8_TO_UINT16(pt_mbserial_queue_elmnt->aru8_data_packet, REQ_ADDRESS_IDX);
          spt_req_read_holding_reg->u16_num_of_reg = UINT8_TO_UINT16(pt_mbserial_queue_elmnt->aru8_data_packet, REQ_QUANTITY_IDX);
          
          pt_slave_map_init->fp_function_code3(spt_req_read_holding_reg, spt_resp_read_holding_reg);
        }
        else if ((ERR_ILLEGAL_FUNCTION == u32_status) || (ERR_ILLEGAL_DATA_VALUE == u32_status))
        {
          spt_resp_read_holding_reg->u8_slave_id       = pt_mbserial_queue_elmnt->aru8_data_packet[SLAVE_ID_IDX];
          spt_resp_read_holding_reg->u8_exception_code = u32_status;
          u32_status = ERR_OK;
        }
        else
        {
          /** Discard the packet */
        }
        if (NULL == spt_req_read_holding_reg)
        {
          DEBUG_PRINT("\nMemory already freed\n");
        }
        else
        {
          Modbus_free(spt_req_read_holding_reg);
        }

        /** No need to process broadcast packet here. They are already taken care */
      }
      break;
    case FUNC_CODE_READ_INPUT_REG:
      {
        spt_req_read_input_reg = Modbus_malloc(sizeof(req_read_input_reg_t));
        if (NULL == spt_req_read_input_reg )
        {
          u32_status = ERR_MEM_ALLOC;
          DEBUG_PRINT("\nMemory allocation failed\n");
        }
        else
        {
          memset(spt_req_read_input_reg, 0, sizeof(req_read_input_reg_t));
        }

        spt_resp_read_input_reg = Modbus_malloc(sizeof(resp_read_input_reg_t));
        if (NULL == spt_resp_read_input_reg )
        {
          u32_status = ERR_MEM_ALLOC;
          DEBUG_PRINT("\nMemory allocation failed\n");
        }
        else
        {
          memset(spt_resp_read_input_reg, 0, sizeof(resp_read_input_reg_t));
        }
        if (NULL == pt_slave_map_init->fp_function_code4)
        {
          u32_status = ERR_ILLEGAL_FUNCTION;
        }
        if (ERR_OK == u32_status)
        {
          spt_req_read_input_reg->u8_slave_id    = pt_mbserial_queue_elmnt->aru8_data_packet[SLAVE_ID_IDX];
          spt_req_read_input_reg->u16_start_addr = UINT8_TO_UINT16(pt_mbserial_queue_elmnt->aru8_data_packet, REQ_ADDRESS_IDX);
          spt_req_read_input_reg->u16_num_of_reg = UINT8_TO_UINT16(pt_mbserial_queue_elmnt->aru8_data_packet, REQ_QUANTITY_IDX);
          pt_slave_map_init->fp_function_code4(spt_req_read_input_reg, spt_resp_read_input_reg);
        }
        else if ((ERR_ILLEGAL_FUNCTION == u32_status) || (ERR_ILLEGAL_DATA_VALUE == u32_status))
        {
          spt_resp_read_input_reg->u8_slave_id       = pt_mbserial_queue_elmnt->aru8_data_packet[SLAVE_ID_IDX];
          spt_resp_read_input_reg->u8_exception_code = u32_status;
          u32_status = ERR_OK;
        }
        else
        {
          /** Discard the packet */
        }
        if (NULL == spt_req_read_input_reg)
        {
          DEBUG_PRINT("\nMemory already freed\n");
        }
        else
        {
          Modbus_free(spt_req_read_input_reg);
        }

         /** No need to process broadcast packet here. They are already taken care */
      }
      break;
    case FUNC_CODE_WRITE_SINGLE_COIL:
      {
        spt_req_write_single_coil = Modbus_malloc(sizeof(req_write_single_coil_t));
        if (NULL == spt_req_write_single_coil)
        {
          u32_status = ERR_MEM_ALLOC;
          DEBUG_PRINT("\nMemory allocation failed\n");
        }
        else
        {
          memset(spt_req_write_single_coil, 0, sizeof(req_write_single_coil_t));
        }
        spt_resp_write_single_coil = Modbus_malloc(sizeof(resp_write_single_coil_t));
        if (NULL == spt_resp_write_single_coil )
        {
          u32_status = ERR_MEM_ALLOC;
          DEBUG_PRINT("\nMemory allocation failed\n");
        }
        else
        {
          memset(spt_resp_write_single_coil, 0, sizeof(resp_write_single_coil_t));
        }
        if (NULL == pt_slave_map_init->fp_function_code5)
        {
          u32_status = ERR_ILLEGAL_FUNCTION;
        }
        if (ERR_OK == u32_status)
        {
          spt_req_write_single_coil->u8_slave_id      = pt_mbserial_queue_elmnt->aru8_data_packet[SLAVE_ID_IDX];
          spt_req_write_single_coil->u16_output_addr  = UINT8_TO_UINT16(pt_mbserial_queue_elmnt->aru8_data_packet, REQ_ADDRESS_IDX);
          spt_req_write_single_coil->u16_output_value = UINT8_TO_UINT16(pt_mbserial_queue_elmnt->aru8_data_packet, REQ_QUANTITY_IDX);
          pt_slave_map_init->fp_function_code5(spt_req_write_single_coil, spt_resp_write_single_coil);
        }
        else if ((ERR_ILLEGAL_FUNCTION == u32_status) || (ERR_ILLEGAL_DATA_VALUE == u32_status))
        {
          spt_resp_write_single_coil->u8_slave_id       = pt_mbserial_queue_elmnt->aru8_data_packet[SLAVE_ID_IDX];
          spt_resp_write_single_coil->u8_exception_code = u32_status;
          u32_status = ERR_OK;
        }
        else
        {
          /** Discard the packet */
        }
        if (NULL == spt_req_write_single_coil)
        {
          DEBUG_PRINT("\nMemory already freed\n");
        }
        else
        {
          Modbus_free(spt_req_write_single_coil);
        }

        if (1 == u32_broadcast_packet)
        {
          Modbus_free(spt_resp_write_single_coil);
          u32_status = ERR_OK_WITH_NO_RESPONSE;
        }
      }
      break;
    case FUNC_CODE_WRITE_SINGLE_REG:
      {
        spt_req_write_single_reg = Modbus_malloc(sizeof(req_write_single_reg_t));
        if (NULL == spt_req_write_single_reg)
        {
          u32_status = ERR_MEM_ALLOC;
          DEBUG_PRINT("\nMemory allocation failed\n");
        }
        else
        {
          memset(spt_req_write_single_reg, 0, sizeof(req_write_single_reg_t));
        }
        spt_resp_write_single_reg = Modbus_malloc(sizeof(resp_write_single_reg_t));
        if (NULL == spt_resp_write_single_reg)
        {
          u32_status = ERR_MEM_ALLOC;
          DEBUG_PRINT("\nMemory allocation failed\n");
        }
        else
        {
          memset(spt_resp_write_single_reg, 0, sizeof(resp_write_single_reg_t));
        }
        if (NULL == pt_slave_map_init->fp_function_code6)
        {
          u32_status = ERR_ILLEGAL_FUNCTION;
        }
        if (ERR_OK == u32_status)
        {
          spt_req_write_single_reg->u8_slave_id        = pt_mbserial_queue_elmnt->aru8_data_packet[SLAVE_ID_IDX];
          spt_req_write_single_reg->u16_register_addr  = UINT8_TO_UINT16(pt_mbserial_queue_elmnt->aru8_data_packet, REQ_ADDRESS_IDX);
          spt_req_write_single_reg->u16_register_value = UINT8_TO_UINT16(pt_mbserial_queue_elmnt->aru8_data_packet, REQ_QUANTITY_IDX);
          pt_slave_map_init->fp_function_code6(spt_req_write_single_reg, spt_resp_write_single_reg);
        }
        else if ((ERR_ILLEGAL_FUNCTION == u32_status) || (ERR_ILLEGAL_DATA_VALUE == u32_status))
        {
          spt_resp_write_single_reg->u8_slave_id       = pt_mbserial_queue_elmnt->aru8_data_packet[SLAVE_ID_IDX];
          spt_resp_write_single_reg->u8_exception_code = u32_status;
          u32_status = ERR_OK;
        }
        else
        {
          /** Discard the packet */
        }
        if (NULL == spt_req_write_single_reg)
        {
          DEBUG_PRINT("\nMemory already freed\n");
        }
        else
        {
          Modbus_free(spt_req_write_single_reg);
        }

        if (1 == u32_broadcast_packet)
        {
          Modbus_free(spt_resp_write_single_reg);
          u32_status = ERR_OK_WITH_NO_RESPONSE;
        }
      }
      break;
    case FUNC_CODE_WRITE_MULTIPLE_COIL:
      {

        spt_req_write_multiple_coils = Modbus_malloc(sizeof(req_write_multiple_coils_t));
        if (NULL == spt_req_write_multiple_coils)
        {
          u32_status = ERR_MEM_ALLOC;
          DEBUG_PRINT("\nMemory allocation failed\n");
        }
        else
        {
          memset(spt_req_write_multiple_coils, 0, sizeof(req_write_multiple_coils_t));
        }
        spt_resp_write_multiple_coils = Modbus_malloc(sizeof(resp_write_multiple_coils_t));
        if (NULL == spt_resp_write_multiple_coils)
        {
          u32_status = ERR_MEM_ALLOC;
          DEBUG_PRINT("\nMemory allocation failed\n");
        }
        else
        {
          memset(spt_resp_write_multiple_coils, 0, sizeof(resp_write_multiple_coils_t));
        }
        if (NULL == pt_slave_map_init->fp_function_code15)
        {
          u32_status = ERR_ILLEGAL_FUNCTION;
        }
        if (ERR_OK == u32_status)
        {
          spt_req_write_multiple_coils->u8_slave_id        = pt_mbserial_queue_elmnt->aru8_data_packet[SLAVE_ID_IDX];
          spt_req_write_multiple_coils->u16_start_addr     =
            UINT8_TO_UINT16(pt_mbserial_queue_elmnt->aru8_data_packet, REQ_ADDRESS_IDX);
          spt_req_write_multiple_coils->u16_num_of_outputs =
            UINT8_TO_UINT16(pt_mbserial_queue_elmnt->aru8_data_packet, REQ_QUANTITY_IDX);
          spt_req_write_multiple_coils->u8_num_of_bytes    = pt_mbserial_queue_elmnt->aru8_data_packet[REQ_NUM_BYT_IDX];
          for (u32_idx1 = REQ_OUTPUT_VALUE_IDX,
               u32_idx2 = 0; u32_idx2 < spt_req_write_multiple_coils -> u8_num_of_bytes;
               u32_idx1++, u32_idx2++)
          {
            spt_req_write_multiple_coils->aru8_data[u32_idx2] = pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx1];
          }
          pt_slave_map_init->fp_function_code15(spt_req_write_multiple_coils, spt_resp_write_multiple_coils);
        }
        else if ((ERR_ILLEGAL_FUNCTION == u32_status) || (ERR_ILLEGAL_DATA_VALUE == u32_status))
        {
          spt_resp_write_multiple_coils->u8_slave_id       = pt_mbserial_queue_elmnt->aru8_data_packet[SLAVE_ID_IDX];
          spt_resp_write_multiple_coils->u8_exception_code = u32_status;
          u32_status = ERR_OK;
        }
        else
        {
          /** Discard the packet */
        }
        if (NULL == spt_req_write_multiple_coils)
        {
          DEBUG_PRINT("\nMemory already freed\n");
        }
        else
        {
          Modbus_free(spt_req_write_multiple_coils);
        }

        if (1 == u32_broadcast_packet)
        {
          Modbus_free(spt_resp_write_multiple_coils);
          u32_status = ERR_OK_WITH_NO_RESPONSE;
        }
      }
      break;
    case FUNC_CODE_WRITE_MULTIPLE_REG:
      {
        spt_req_write_multiple_reg = Modbus_malloc(sizeof(req_write_multiple_reg_t));
        if (NULL == spt_req_write_multiple_reg)
        {
          u32_status = ERR_MEM_ALLOC;
          DEBUG_PRINT("\nMemory allocation failed\n");
        }
        else
        {
          memset(spt_req_write_multiple_reg, 0, sizeof(req_write_multiple_reg_t));
        }
        spt_resp_write_multiple_reg = Modbus_malloc(sizeof(resp_write_multiple_reg_t));
        if (NULL == spt_resp_write_multiple_reg)
        {
          u32_status = ERR_MEM_ALLOC;
          DEBUG_PRINT("\nMemory allocation failed\n");
        }
        else
        {
          memset(spt_resp_write_multiple_reg, 0, sizeof(resp_write_multiple_reg_t));
        }
        if (NULL == pt_slave_map_init->fp_function_code16)
        {
          u32_status = ERR_ILLEGAL_FUNCTION;
        }
        if (ERR_OK == u32_status)
        {
          spt_req_write_multiple_reg->u8_slave_id     = pt_mbserial_queue_elmnt->aru8_data_packet[SLAVE_ID_IDX];
          spt_req_write_multiple_reg->u16_start_addr  = UINT8_TO_UINT16(pt_mbserial_queue_elmnt->aru8_data_packet, REQ_ADDRESS_IDX);
          spt_req_write_multiple_reg->u16_num_of_reg  = UINT8_TO_UINT16(pt_mbserial_queue_elmnt->aru8_data_packet, REQ_QUANTITY_IDX);
          spt_req_write_multiple_reg->u8_num_of_bytes = pt_mbserial_queue_elmnt->aru8_data_packet[REQ_NUM_BYT_IDX];
          
//          for (u32_idx1 = REQ_OUTPUT_VALUE_IDX, u32_idx2 = 0;
//               u32_idx2 < (spt_req_write_multiple_reg->u8_num_of_bytes / 2);
//               u32_idx2++, u32_idx1 += MB_REGISTER_SIZE)
//          {
//            spt_req_write_multiple_reg->aru16_data[u32_idx2] = UINT8_TO_UINT16(pt_mbserial_queue_elmnt->aru8_data_packet, u32_idx1);
//          }
          
        if(getModbusDataInv()==1)
        {
          for (u32_idx1 = REQ_OUTPUT_VALUE_IDX, u32_idx2 = 0; 
                 u32_idx2 < (spt_req_write_multiple_reg->u8_num_of_bytes / 2); 
                 u32_idx2++, u32_idx1 += MB_REGISTER_SIZE)
          {
            spt_req_write_multiple_reg->aru16_data[u32_idx2] = UINT8_TO_UINT16(pt_mbserial_queue_elmnt->aru8_data_packet, u32_idx1);
          }
        }
        else
        {
          int32_t i32_idx1,i32_idx2;
          
           for (i32_idx1 = REQ_OUTPUT_VALUE_IDX, i32_idx2 = (spt_req_write_multiple_reg->u8_num_of_bytes>>1)-1; 
               i32_idx2 >=0 ; 
               i32_idx2--, i32_idx1 += MB_REGISTER_SIZE)
            {
            spt_req_write_multiple_reg->aru16_data[i32_idx2] = UINT8_TO_UINT16(pt_mbserial_queue_elmnt->aru8_data_packet, i32_idx1);
            }
        }
        
          pt_slave_map_init->fp_function_code16(spt_req_write_multiple_reg, spt_resp_write_multiple_reg);
        }
        else if ((ERR_ILLEGAL_FUNCTION == u32_status) || (ERR_ILLEGAL_DATA_VALUE == u32_status))
        {
          spt_resp_write_multiple_reg->u8_slave_id       = pt_mbserial_queue_elmnt->aru8_data_packet[SLAVE_ID_IDX];
          spt_resp_write_multiple_reg->u8_exception_code = u32_status;
          u32_status = ERR_OK;
        }
        else
        {
          /** Discard the packet */
        }
        if (NULL == spt_req_write_multiple_reg)
        {
          DEBUG_PRINT("\nMemory already freed\n");
        }
        else
        {
          Modbus_free(spt_req_write_multiple_reg);
        }

        if (1 == u32_broadcast_packet)
        {
          Modbus_free(spt_resp_write_multiple_reg);
          u32_status = ERR_OK_WITH_NO_RESPONSE;
        }
      }
      break;
    case FUNC_CODE_READ_WRITE_MULTIPLE_REG:
      {
        spt_req_read_write_multiple_reg = Modbus_malloc(sizeof(req_read_write_multiple_reg_t));
        if (NULL == spt_req_read_write_multiple_reg)
        {
          u32_status = ERR_MEM_ALLOC;
          DEBUG_PRINT("\nMemory allocation failed\n");
        }
        else
        {
          memset(spt_req_read_write_multiple_reg, 0, sizeof(req_read_write_multiple_reg_t));
        }
        spt_resp_read_write_multiple_reg = Modbus_malloc(sizeof(resp_read_write_multiple_reg_t));/*  */
        if (NULL == spt_resp_read_write_multiple_reg)
        {
          u32_status = ERR_MEM_ALLOC;
          DEBUG_PRINT("\nMemory allocation failed\n");
        }
        else
        {
          memset(spt_resp_read_write_multiple_reg, 0, sizeof(resp_read_write_multiple_reg_t));
        }
        if (NULL == pt_slave_map_init->fp_function_code23)
        {
          u32_status = ERR_ILLEGAL_FUNCTION;
        }
        if (ERR_OK == u32_status)
        {
          spt_req_read_write_multiple_reg->u8_slave_id           =
            pt_mbserial_queue_elmnt->aru8_data_packet[SLAVE_ID_IDX];
          spt_req_read_write_multiple_reg->u16_read_start_addr   =
            UINT8_TO_UINT16(pt_mbserial_queue_elmnt->aru8_data_packet, REQ_ADDRESS_IDX);
          spt_req_read_write_multiple_reg->u16_num_to_read       =
            UINT8_TO_UINT16(pt_mbserial_queue_elmnt->aru8_data_packet, REQ_QUANTITY_IDX);
          spt_req_read_write_multiple_reg->u16_write_start_addr  =
            UINT8_TO_UINT16(pt_mbserial_queue_elmnt->aru8_data_packet, REQ_WRITE_ADDRESS_IDX);
          spt_req_read_write_multiple_reg->u16_num_to_write      =
            UINT8_TO_UINT16(pt_mbserial_queue_elmnt->aru8_data_packet, REQ_NUM_WRITE_IDX);
          spt_req_read_write_multiple_reg->u8_write_num_of_bytes = pt_mbserial_queue_elmnt->aru8_data_packet[REQ_NUM_BYT_WRITE_IDX];
          for (u32_idx1 = REQ_READ_WRITE_VALUE_IDX, u32_idx2 = 0;
               u32_idx2 < (spt_req_read_write_multiple_reg->u16_num_to_write);
               u32_idx2++, u32_idx1 += MB_REGISTER_SIZE)
          {
            spt_req_read_write_multiple_reg->aru16_data[u32_idx2] =
              UINT8_TO_UINT16(pt_mbserial_queue_elmnt->aru8_data_packet, u32_idx1);
          }
          pt_slave_map_init->fp_function_code23(spt_req_read_write_multiple_reg, spt_resp_read_write_multiple_reg);
        }
        else if ((ERR_ILLEGAL_FUNCTION == u32_status) || (ERR_ILLEGAL_DATA_VALUE == u32_status))
        {
          spt_resp_read_write_multiple_reg->u8_slave_id       = pt_mbserial_queue_elmnt->aru8_data_packet[SLAVE_ID_IDX];
          spt_resp_read_write_multiple_reg->u8_exception_code = u32_status;
          u32_status = ERR_OK;
        }
        else
        {
          /** Discard the packet */
        }
        if (NULL == spt_req_read_write_multiple_reg)
        {
          DEBUG_PRINT("\nMemory already freed\n");
        }
        else
        {
          Modbus_free(spt_req_read_write_multiple_reg);
        }

        /** No need to process broadcast packet here. They are already taken care */
      }
      break;
    default:

      spt_resp_invalid_function_code = Modbus_malloc(sizeof(resp_invalid_function_code_t));
      if (NULL == spt_resp_invalid_function_code)
      {
        u32_status = ERR_MEM_ALLOC;
      }
      else
      {
        memset(spt_resp_invalid_function_code, 0, sizeof(resp_invalid_function_code_t));

        spt_resp_invalid_function_code->u8_slave_id       = pt_mbserial_queue_elmnt->aru8_data_packet[SLAVE_ID_IDX];
        spt_resp_invalid_function_code->u8_exception_code = ERR_ILLEGAL_FUNCTION;
        u32_status = ERR_OK;
      }

      /** No need to process broadcast packet here. They are already taken care */

      break;
    }
  }

  return u32_status;
}

/** @brief MODBUS master validate packet
 *
 *  This function validates the packet received from UART and returns error if validation fails.
 *
 *  @param[in] pt_mbserial_queue_elmnt  Structure pointer that contains information to be provided to the user
 *
 *  @retval ERR_OK on validation of packet received is successful
 *  @retval ERR_SLAVE_ID_MISMATCH if master receives a response from another slave (not from the requested slave)
 *  @retval ERR_FUN_CODE_MISMATCH if master receives a response for another function code(not for the requested function code)
 *  @retval ERR_LRC_CHECK if LRC validation fails for ASCII master stack mode
 *  @retval ERR_CRC_CHECK if CRC validation fails for RTU master stack mode
 *  @retval ERR_ILLEGAL_FUNCTION if the function code is invalid or if function code is disabled in the stack
 *  @retval ERR_INVALID_SLAVE_ID if the slave ID is invalid
 *  @retval ERR_ILLEGAL_DATA_VALUE if data value given is invalid
 */
uint32_t Modbus_master_validate_pkt(
                                    p_mbserial_queue_elmnt_t pt_mbserial_queue_elmnt)
{
  uint32_t u32_status;

  if (MODBUS_ASCII_MASTER_MODE == MB_SERIAL_STACK_MODE)
  {
    u32_status = Modbus_ascii_lrc_validate(pt_mbserial_queue_elmnt->aru8_data_packet,
                                           pt_mbserial_queue_elmnt->u32_num_of_bytes);
  }
  else if (MODBUS_RTU_MASTER_MODE == MB_SERIAL_STACK_MODE)
  {
    u32_status = Modbus_rtu_crc_validate(pt_mbserial_queue_elmnt->aru8_data_packet,
                                         pt_mbserial_queue_elmnt->u32_num_of_bytes);
  }

  if (ERR_OK == u32_status)
  {
    if (pt_mbserial_queue_elmnt->aru8_data_packet[SLAVE_ID_IDX] == su8_req_slave_id)
    {
      if ((pt_mbserial_queue_elmnt->aru8_data_packet[FUNC_CODE_IDX] == su8_req_func_code) ||
          (pt_mbserial_queue_elmnt->aru8_data_packet[FUNC_CODE_IDX] == (EXP_INVALID_FUNC | su8_req_func_code)))
      {
        u32_status = Modbus_master_frame_check(pt_mbserial_queue_elmnt->aru8_data_packet,
                                               pt_mbserial_queue_elmnt->u32_num_of_bytes);
      }
      else
      {
        u32_status = ERR_FUN_CODE_MISMATCH;
      }
    }
    else
    {
      u32_status = ERR_SLAVE_ID_MISMATCH;
    }
  }

  return u32_status;
}

/** @brief MODBUS slave validate packet
 *
 *  This function validates the packet received from UART and returns error if validation fails.
 *
 *  @param[in] pt_mbserial_queue_elmnt   Structure pointer that contains informaion to be provided to the user
 *
 *  @retval ERR_OK on validation of packet received is successful
 *  @retval ERR_LRC_CHECK if LRC validation fails for ASCII slave stack mode
 *  @retval ERR_ILLEGAL_FUNCTION if the function code is invalid or if function code is disabled in the stack
 *  @retval ERR_INVALID_SLAVE_ID if the slave ID is invalid
 *  @retval ERR_SLAVE_ID_MISMATCH if the slave id in the request is not its own slave id or broadcast id
 *  @retval ERR_CRC_CHECK if CRC validation fails for RTU slave stack mode
 *  @retval ERR_ILLEGAL_DATA_VALUE if data value given is invalid
 *  @retval ERR_OK_WITH_NO_RESPONSE if no response for broadcast packet is required
 */
uint32_t Modbus_slave_validate_pkt(
                                   p_mbserial_queue_elmnt_t pt_mbserial_queue_elmnt)
{
  uint32_t u32_status = ERR_OK;

  if ((MB_SERIAL_SLAVE_ID == pt_mbserial_queue_elmnt->aru8_data_packet[0]) ||
      (BROADCAST_ID == pt_mbserial_queue_elmnt->aru8_data_packet[0]))
  {
    if (MODBUS_RTU_SLAVE_MODE == MB_SERIAL_STACK_MODE)
    {
      u32_status = Modbus_rtu_crc_validate(pt_mbserial_queue_elmnt->aru8_data_packet, pt_mbserial_queue_elmnt->u32_num_of_bytes);
      if (ERR_OK != u32_status)
      {
        u32_status = ERR_CRC_CHECK;
      }
    }
    else if (MODBUS_ASCII_SLAVE_MODE == MB_SERIAL_STACK_MODE)
    {
      u32_status = Modbus_ascii_lrc_validate(pt_mbserial_queue_elmnt->aru8_data_packet, pt_mbserial_queue_elmnt->u32_num_of_bytes);
    }

    if (ERR_OK == u32_status)
    {
      u32_status = Modbus_slave_frame_check(pt_mbserial_queue_elmnt->aru8_data_packet, pt_mbserial_queue_elmnt->u32_num_of_bytes);
    }
  }
  else
  {
    u32_status = ERR_INVALID_SLAVE_ID;
  }

  return u32_status;
}

/** @brief MODBUS serial cyclic Redundancy check calculation
 *
 *  This function calculates the CRC of the packet.
 *
 *  @param[in] pu8_mb_pkt           Pointer to the MODBUS packet array.
 *  @param[in] u32_pkt_len          Length of the MODBUS packet
 *
 *  @retval calculated CRC value
 */
uint32_t Modbus_rtu_crc_calculate(
                                  puint8_t pu8_mb_pkt, uint32_t u32_pkt_len)
{
  /** calculate crc */
  uint8_t u8_crc_hi = CRC_INIT_VAL ;     /** high byte of CRC initialized */
  uint8_t u8_crc_lo = CRC_INIT_VAL ;     /** low byte of CRC initialized */
  uint32_t u32_idx ;                     /** will index into CRC lookup table */
  while (u32_pkt_len--)                  /** pass through data packet */
  {
    u32_idx   = u8_crc_lo ^ *pu8_mb_pkt++ ; /** calculate the CRC */
    u8_crc_lo = u8_crc_hi ^ aru8_crc_hi[u32_idx] ;
    u8_crc_hi = aru8_crc_lo[u32_idx] ;
  }

  return (u8_crc_hi << SHIFT_EIGHT_BIT | u8_crc_lo);
}

 /** @brief MODBUS serial cyclic Redundancy check validation
 *
 *  This function validates the CRC of the received packet. The CRC of the received
 *  packet is calculated and compared with the value present in the packet. If both
 *  values are same, CRC validation is successful.
 *
 *  @param[in] pu8_mb_pkt           Pointer to the MODBUS packet array.
 *  @param[in] u32_pkt_len          length of the MODBUS packet
 *
 *  @retval ERR_OK if validation of CRC is successful
 *  @retval ERR_CRC_CHECK if validation fails
 */
uint32_t Modbus_rtu_crc_validate(
                                 puint8_t pu8_mb_pkt,
                                 uint32_t u32_pkt_len)
{
  uint16_t u16_crc_val;
  uint16_t u16_crc_val_pkt;
  uint32_t u32_status;

  if (u32_pkt_len >= CRC_LEN)
  {
    u16_crc_val = Modbus_rtu_crc_calculate(pu8_mb_pkt, u32_pkt_len - CRC_LEN);
    /** compare the value */
    u16_crc_val_pkt = (pu8_mb_pkt[u32_pkt_len - IDX_ONE] << SHIFT_EIGHT_BIT) | pu8_mb_pkt[u32_pkt_len - IDX_TWO];
    if (u16_crc_val == u16_crc_val_pkt)
    {
      u32_status =  ERR_OK;
    }
    else
    {
      u32_status =  ERR_CRC_CHECK;
    }
  }
  else
  {
    u32_status = ERR_CRC_CHECK;
  }

  return u32_status;
}

 /** @brief MODBUS serial longitudinal Redundancy check calculation
 *
 *  This function calculates the LRC of the packet.
 *
 *  @param[in] pu8_mb_pkt           Pointer to the MODBUS packet array.
 *  @param[in] u32_pkt_len          Length of the MODBUS packet
 *
 *  @retval calculated LRC value
 */
uint8_t Modbus_ascii_lrc_calculate(
                                   puint8_t pu8_mb_pkt,
                                   uint32_t u32_pkt_len)
{
  uint8_t u8_lrc_val = LRC_INIT_VAL;            /** LRC char initialized */
  /** calculate lrc */
  while(u32_pkt_len)                            /** pass through data packet */
  {
    u8_lrc_val = u8_lrc_val +  *pu8_mb_pkt++;   /** add data byte without carry */
    u32_pkt_len--;
  }
  u8_lrc_val = ((uint8_t)(-((char_t)u8_lrc_val)));

  return u8_lrc_val;                            /** return two's complement */
}

/** @brief MODBUS serial longitudinal Redundancy check validation
 *
 *  This function validates the LRC of the received packet. The LRC of the received
 *  packet is calculated and compared with the value present in the packet. If both
 *  values are same, LRC validation is successful.
 *
 *  @param[in] pu8_mb_pkt           Pointer to the MODBUS packet array.
 *  @param[in] u32_pkt_len          Length of the MODBUS packet
 *
 *  @retval ERR_OK on validation of LRC is successful
 *  @retval ERR_LRC_CHECK if LRC validation fails for ASCII stack mode
 */
uint32_t Modbus_ascii_lrc_validate(
                                   puint8_t pu8_mb_pkt,
                                   uint32_t u32_pkt_len)
{
  uint8_t u8_lrc_val;
  uint32_t u32_status;

  if (u32_pkt_len >= LRC_LEN)
  {
    u8_lrc_val = Modbus_ascii_lrc_calculate(pu8_mb_pkt, u32_pkt_len - LRC_LEN);
    /** Compare the value */
    if (u8_lrc_val != pu8_mb_pkt[u32_pkt_len - IDX_ONE])
    {
      u32_status =  ERR_LRC_CHECK;
    }
    else
    {
      u32_status =  ERR_OK;
    }
  }
  else
  {
    u32_status = ERR_LRC_CHECK;
  }

  return u32_status;
}

 /** @brief MODBUS RTU to ASCII Conversion
 *
 *  This function converts the modbus PDU in hex form to its ASCII values.
 *
 *  @param[in] pu8_rtu_pkt           Pointer to the input RTU array.
 *  @param[in] u32_rtu_pkt_size      Number of bytes in the in the input RTU array.
 *  @param[out] pu8_ascii_pkt        Pointer to the output ASCII array.
 *  @param[out] pu32_ascii_pkt_size  Pointer to return number of bytes in the in the output ASCII array.
 *
 *  @retval void
 */
void_t Modbus_rtu_to_ascii(
                           puint8_t pu8_rtu_pkt,
                           uint32_t u32_rtu_pkt_size,
                           puint8_t pu8_ascii_pkt,
                           puint32_t pu32_ascii_pkt_size)
{
  uint32_t u32_idx;

  /** Convert RTU to ASCII */
  for(u32_idx = IDX_ZERO; u32_idx < u32_rtu_pkt_size; u32_idx++)
  {
    sprintf((char*)pu8_ascii_pkt+u32_idx*IDX_TWO, "%02X", pu8_rtu_pkt[u32_idx]);
  }
  *(pu32_ascii_pkt_size) = (u32_rtu_pkt_size * IDX_TWO);
}

 /** @brief MODBUS ASCII to RTU Conversion
 *
 *  This function converts the array of ASCII values to its equivalent hex values.
 *
 *  @param[in] pu8_ascii_pkt         Pointer to the input ASCII array.
 *  @param[in] u32_ascii_pkt_size    Number of bytes in the input ASCII array.
 *  @param[out] pu8_rtu_pkt          Pointer to return the output RTU array.
 *  @param[out] pu32_rtu_pkt_size    Pointer to return the number of bytes in the in the output RTU array.
 *
 *  @retval void
 */
void_t Modbus_ascii_to_rtu(
                           puint8_t pu8_ascii_pkt,
                           uint32_t u32_ascii_pkt_size,
                           puint8_t pu8_rtu_pkt,
                           puint32_t pu32_rtu_pkt_size)
{
  uint32_t u32_idx;
  uint32_t u32_len;
  uint8_t u8_hi;
  uint8_t u8_lo;

  /** Convert ASCII to RTU */
  for (u32_len = IDX_ZERO, u32_idx = IDX_ZERO; u32_idx < u32_ascii_pkt_size; u32_idx+=IDX_TWO, ++u32_len)
  {
    if (pu8_ascii_pkt[u32_idx] > CHAR_NINE)
    {
      u8_hi = (pu8_ascii_pkt[u32_idx]|DECIMAL_THIRTY_TWO) - CHAR_A + DECIMAL_TEN ;
    }
    else
    {
      u8_hi = pu8_ascii_pkt[u32_idx] - CHAR_ZERO;
    }
    if (pu8_ascii_pkt[u32_idx+IDX_ONE] > CHAR_NINE)
    {
      u8_lo = (pu8_ascii_pkt[u32_idx+IDX_ONE]|DECIMAL_THIRTY_TWO) - CHAR_A + DECIMAL_TEN ;
    }
    else
    {
      u8_lo = pu8_ascii_pkt[u32_idx+IDX_ONE] - CHAR_ZERO;
    }
    pu8_rtu_pkt[u32_len] = (u8_hi << SHIFT_FOUR_BIT ) | u8_lo;
  }
  *pu32_rtu_pkt_size = u32_len;
}

/** @brief Modbus Master frame check
 *
 *  This function validates the slave id and function code.
 *
 *  @param[in] pu8_mb_recv_pkt      Pointer to the MODBUS receive packet array.
 *  @param[in] u32_recv_pkt_len     Length of the MODBUS receive packet
 *
 *  @retval ERR_OK on success
 *  @retval ERR_ILLEGAL_FUNCTION if the function code is invalid or if function code is disabled in the stack
 *  @retval ERR_INVALID_SLAVE_ID if the slave ID is invalid
 *  @retval ERR_ILLEGAL_DATA_VALUE if data value given is invalid
 */
uint32_t Modbus_master_frame_check(
                                   puint8_t pu8_mb_recv_pkt,
                                   uint32_t u32_recv_pkt_len)
{
  uint32_t u32_return = ERR_OK;
  uint8_t u8_byte_cnt;
  int32_t s32_slave_id_low_range = SLAVE_ID_LOW_RANGE;
  uint32_t u32_pdu_len;

  if ((pu8_mb_recv_pkt[SLAVE_ID_IDX] >= s32_slave_id_low_range) && (pu8_mb_recv_pkt[SLAVE_ID_IDX] <= SLAVE_ID_HI_RANGE) )
  {
    switch (pu8_mb_recv_pkt[FUNC_CODE_IDX])
    {
    case FUNC_CODE_READ_COIL:
      {
        if (MODBUS_ASCII_MASTER_MODE == MB_SERIAL_STACK_MODE)
        {
          /** LRC value is only 1 byte */
          u8_byte_cnt = pu8_mb_recv_pkt[NUM_OF_BYT_IDX]; /** Byte index of read response */
          u32_pdu_len = (READ_COIL_RESP_PKT_SIZE_CONST - 1) + u8_byte_cnt;
        }
        else if (MODBUS_RTU_MASTER_MODE == MB_SERIAL_STACK_MODE)
        {
          u8_byte_cnt = pu8_mb_recv_pkt[NUM_OF_BYT_IDX]; /** Byte index of read response */
          u32_pdu_len = READ_COIL_RESP_PKT_SIZE_CONST + u8_byte_cnt;
        }
        if (u32_pdu_len != u32_recv_pkt_len)
        {
          u32_return = ERR_ILLEGAL_DATA_VALUE;
        }
      }
      break;
    case FUNC_CODE_READ_INPUT:
      {
        if (MODBUS_ASCII_MASTER_MODE == MB_SERIAL_STACK_MODE)
        {
          /** LRC value is only 1 byte */
          u8_byte_cnt = pu8_mb_recv_pkt[NUM_OF_BYT_IDX]; /** Byte index of read response */
          u32_pdu_len = (READ_DISCRETE_INPUT_RESP_PKT_SIZE_CONST - 1) + u8_byte_cnt;
        }
        else if (MODBUS_RTU_MASTER_MODE == MB_SERIAL_STACK_MODE)
        {
          u8_byte_cnt = pu8_mb_recv_pkt[NUM_OF_BYT_IDX]; /** Byte index of read response */
          u32_pdu_len = READ_DISCRETE_INPUT_RESP_PKT_SIZE_CONST + u8_byte_cnt;
        }
        if (u32_pdu_len != u32_recv_pkt_len)
        {
          u32_return = ERR_ILLEGAL_DATA_VALUE;
        }
      }

      break;

    case FUNC_CODE_READ_HOLD_REG:
      {
        if (MODBUS_ASCII_MASTER_MODE == MB_SERIAL_STACK_MODE)
        {
          /** LRC value is only 1 byte */
          u8_byte_cnt = pu8_mb_recv_pkt[NUM_OF_BYT_IDX]; /** Byte index of read response */
          u32_pdu_len = (READ_HOLDING_REG_RESP_PKT_SIZE_CONST - 1) + u8_byte_cnt;
        }
        else if (MODBUS_RTU_MASTER_MODE == MB_SERIAL_STACK_MODE)
        {
          u8_byte_cnt = pu8_mb_recv_pkt[NUM_OF_BYT_IDX]; /** Byte index of read response */
          u32_pdu_len = READ_HOLDING_REG_RESP_PKT_SIZE_CONST + u8_byte_cnt;
        }
        if (u32_pdu_len != u32_recv_pkt_len)
        {
          u32_return = ERR_ILLEGAL_DATA_VALUE;
        }
      }
      break;

    case FUNC_CODE_READ_INPUT_REG:
      {
        if (MODBUS_ASCII_MASTER_MODE == MB_SERIAL_STACK_MODE)
        {
          /** LRC value is only 1 byte */
          u8_byte_cnt = pu8_mb_recv_pkt[NUM_OF_BYT_IDX]; /** Byte index of read response */
          u32_pdu_len = (READ_INPUT_REG_RESP_PKT_SIZE_CONST - 1) + u8_byte_cnt;
        }
        else if (MODBUS_RTU_MASTER_MODE == MB_SERIAL_STACK_MODE)
        {
          u8_byte_cnt = pu8_mb_recv_pkt[NUM_OF_BYT_IDX]; /** Byte index of read response */
          u32_pdu_len = READ_INPUT_REG_RESP_PKT_SIZE_CONST + u8_byte_cnt;
        }
        if (u32_pdu_len != u32_recv_pkt_len)
        {
          u32_return = ERR_ILLEGAL_DATA_VALUE;
        }
      }
      break;

    case FUNC_CODE_WRITE_SINGLE_COIL:
      {
        if (MODBUS_ASCII_MASTER_MODE == MB_SERIAL_STACK_MODE)
        {
          /** LRC value is only 1 byte */
          u32_pdu_len = (WRITE_SINGLE_COIL_RESP_PKT_SIZE_CONST - 1);
        }
        else if (MODBUS_RTU_MASTER_MODE == MB_SERIAL_STACK_MODE)
        {
          u32_pdu_len = WRITE_SINGLE_COIL_RESP_PKT_SIZE_CONST;
        }
        if (u32_pdu_len != u32_recv_pkt_len)
        {
          u32_return = ERR_ILLEGAL_DATA_VALUE;
        }
      }
      break;

    case FUNC_CODE_WRITE_SINGLE_REG:
      {
        if (MODBUS_ASCII_MASTER_MODE == MB_SERIAL_STACK_MODE)
        {
          /** LRC value is only 1 byte */
          u32_pdu_len = (WRITE_SINGLE_REG_RESP_PKT_SIZE_CONST - 1);
        }
        else if (MODBUS_RTU_MASTER_MODE == MB_SERIAL_STACK_MODE)
        {
          u32_pdu_len = WRITE_SINGLE_REG_RESP_PKT_SIZE_CONST;
        }
        if (u32_pdu_len != u32_recv_pkt_len)
        {
          u32_return = ERR_ILLEGAL_DATA_VALUE;
        }
      }
      break;

    case FUNC_CODE_WRITE_MULTIPLE_COIL:
      {
        if (MODBUS_ASCII_MASTER_MODE == MB_SERIAL_STACK_MODE)
        {
          /** LRC value is only 1 byte */
          u32_pdu_len = (WRITE_MULTIPLE_COIL_RESP_PKT_SIZE_CONST - 1);
        }
        else if (MODBUS_RTU_MASTER_MODE == MB_SERIAL_STACK_MODE)
        {
          u32_pdu_len = WRITE_MULTIPLE_COIL_RESP_PKT_SIZE_CONST;
        }
        if (u32_pdu_len != u32_recv_pkt_len)
        {
          u32_return = ERR_ILLEGAL_DATA_VALUE;
        }
      }
      break;

    case FUNC_CODE_WRITE_MULTIPLE_REG:
      {
        if (MODBUS_ASCII_MASTER_MODE == MB_SERIAL_STACK_MODE)
        {
          /** LRC value is only 1 byte */
          u32_pdu_len = (WRITE_MULTIPLE_REG_RESP_PKT_SIZE_CONST - 1);
        }
        else if (MODBUS_RTU_MASTER_MODE == MB_SERIAL_STACK_MODE)
        {
          u32_pdu_len = WRITE_MULTIPLE_REG_RESP_PKT_SIZE_CONST;
        }
        if (u32_pdu_len != u32_recv_pkt_len)
        {
          u32_return = ERR_ILLEGAL_DATA_VALUE;
        }
      }
      break;

    case FUNC_CODE_READ_WRITE_MULTIPLE_REG:
      {
        if (MODBUS_ASCII_MASTER_MODE == MB_SERIAL_STACK_MODE)
        {
          /** LRC value is only 1 byte */
          u8_byte_cnt = pu8_mb_recv_pkt[NUM_OF_BYT_IDX]; /** Byte index of read response */
          u32_pdu_len = (READ_WRITE_MULTIPLE_REG_RESP_PKT_SIZE_CONST - 1) + u8_byte_cnt;
        }
        else if (MODBUS_RTU_MASTER_MODE == MB_SERIAL_STACK_MODE)
        {
          u8_byte_cnt = pu8_mb_recv_pkt[NUM_OF_BYT_IDX]; /** Byte index of read response */
          u32_pdu_len = READ_WRITE_MULTIPLE_REG_RESP_PKT_SIZE_CONST + u8_byte_cnt;
        }
        if (u32_pdu_len != u32_recv_pkt_len)
        {
          u32_return = ERR_ILLEGAL_DATA_VALUE;
        }
      }
      break;

    case EXP_CODE_READ_COIL:
    case EXP_CODE_READ_INPUT:
    case EXP_CODE_READ_HOLD_REG:
    case EXP_CODE_READ_INPUT_REG:
    case EXP_CODE_WRITE_SINGLE_COIL:
    case EXP_CODE_WRITE_SINGLE_REG:
    case EXP_CODE_WRITE_MULTIPLE_COIL:
    case EXP_CODE_WRITE_MULTIPLE_REG:
    case EXP_CODE_READ_WRITE_MULTIPLE_REG:
      /** Exception handled afterwards */
      u32_return = ERR_OK;
      break;

    default:
      u32_return = ERR_ILLEGAL_FUNCTION;
    }
  }
  else
  {
    u32_return = ERR_INVALID_SLAVE_ID;
  }

  return u32_return;
}

/** @brief Modbus Slave frame check
 *
 *  This function validates the slave id and function code.
 *
 *  @param[in] pu8_mb_recv_pkt      Pointer to the MODBUS receive packet array.
 *  @param[in] u32_recv_pkt_len     Length of the MODBUS receive packet
 *
 *  @retval ERR_OK on success
 *  @retval ERR_ILLEGAL_FUNCTION if the function code is invalid or if function code is disabled in the stack
 *  @retval ERR_INVALID_SLAVE_ID if the slave ID is invalid
 *  @retval ERR_ILLEGAL_DATA_VALUE if data value given is invalid
 *  @retval ERR_OK_WITH_NO_RESPONSE if no response for broadcast packet is required
 */
uint32_t Modbus_slave_frame_check(
                                  puint8_t pu8_mb_recv_pkt,
                                  uint32_t u32_recv_pkt_len)
{
  uint32_t u32_return = ERR_OK;
  uint16_t u16_cnt;
  uint8_t u8_byte_cnt;
  uint8_t u8_temp;
  int32_t s32_slave_id_low_range = SLAVE_ID_LOW_RANGE;
  uint32_t u32_pdu_len_const;

  switch (pu8_mb_recv_pkt[FUNC_CODE_IDX])
  {
  case FUNC_CODE_READ_COIL:
    {
      if (MODBUS_ASCII_SLAVE_MODE == MB_SERIAL_STACK_MODE)
      {
        /* LRC value is only 1 byte */
        u32_pdu_len_const = READ_COIL_PKT_SIZE_CONST - 1;
      }
      else if (MODBUS_RTU_SLAVE_MODE == MB_SERIAL_STACK_MODE)
      {
        u32_pdu_len_const = READ_COIL_PKT_SIZE_CONST;
      }

    }
    break;
  case FUNC_CODE_READ_INPUT:
    {
      if (MODBUS_ASCII_SLAVE_MODE == MB_SERIAL_STACK_MODE)
      {
        /* LRC value is only 1 byte */
        u32_pdu_len_const = READ_DISCRETE_INPUT_PKT_SIZE_CONST - 1;
      }
      else if (MODBUS_RTU_SLAVE_MODE == MB_SERIAL_STACK_MODE)
      {
        u32_pdu_len_const = READ_DISCRETE_INPUT_PKT_SIZE_CONST;
      }
    }

    break;

  case FUNC_CODE_READ_HOLD_REG:
    {
      if (MODBUS_ASCII_SLAVE_MODE == MB_SERIAL_STACK_MODE)
      {
        /* LRC value is only 1 byte */
        u32_pdu_len_const = READ_HOLDING_REG_PKT_SIZE_CONST - 1;
      }
      else if (MODBUS_RTU_SLAVE_MODE == MB_SERIAL_STACK_MODE)
      {
        u32_pdu_len_const = READ_HOLDING_REG_PKT_SIZE_CONST;
      }
    }
    break;

  case FUNC_CODE_READ_INPUT_REG:
    {
      if (MODBUS_ASCII_SLAVE_MODE == MB_SERIAL_STACK_MODE)
      {
        /* LRC value is only 1 byte */
        u32_pdu_len_const = READ_INPUT_REG_PKT_SIZE_CONST - 1;
      }
      else if (MODBUS_RTU_SLAVE_MODE == MB_SERIAL_STACK_MODE)
      {
        u32_pdu_len_const = READ_INPUT_REG_PKT_SIZE_CONST;
      }
    }
    break;

  case FUNC_CODE_WRITE_SINGLE_COIL:
    {
      if (MODBUS_ASCII_SLAVE_MODE == MB_SERIAL_STACK_MODE)
      {
        /* LRC value is only 1 byte */
        u32_pdu_len_const = WRITE_SINGLE_COIL_PKT_SIZE_CONST - 1;
      }
      else if (MODBUS_RTU_SLAVE_MODE == MB_SERIAL_STACK_MODE)
      {
        u32_pdu_len_const = WRITE_SINGLE_COIL_PKT_SIZE_CONST;
      }
    }
    break;

  case FUNC_CODE_WRITE_SINGLE_REG:
    {
      if (MODBUS_ASCII_SLAVE_MODE == MB_SERIAL_STACK_MODE)
      {
        /* LRC value is only 1 byte */
        u32_pdu_len_const = WRITE_SINGLE_REG_PKT_SIZE_CONST - 1;
      }
      else if (MODBUS_RTU_SLAVE_MODE == MB_SERIAL_STACK_MODE)
      {
        u32_pdu_len_const = WRITE_SINGLE_REG_PKT_SIZE_CONST;
      }
    }
    break;

  case FUNC_CODE_WRITE_MULTIPLE_COIL:
    {
      if (MODBUS_ASCII_SLAVE_MODE == MB_SERIAL_STACK_MODE)
      {
        /* LRC value is only 1 byte */
        u32_pdu_len_const = WRITE_MULTIPLE_COIL_PKT_SIZE_CONST - 1;
      }
      else if (MODBUS_RTU_SLAVE_MODE == MB_SERIAL_STACK_MODE)
      {
        u32_pdu_len_const = WRITE_MULTIPLE_COIL_PKT_SIZE_CONST;
      }
    }
    break;

  case FUNC_CODE_WRITE_MULTIPLE_REG:
    {
      if (MODBUS_ASCII_SLAVE_MODE == MB_SERIAL_STACK_MODE)
      {
        /* LRC value is only 1 byte */
        u32_pdu_len_const = WRITE_MULTIPLE_REG_PKT_SIZE_CONST - 1;
      }
      else if (MODBUS_RTU_SLAVE_MODE == MB_SERIAL_STACK_MODE)
      {
        u32_pdu_len_const = WRITE_MULTIPLE_REG_PKT_SIZE_CONST;
      }
    }
    break;

  case FUNC_CODE_READ_WRITE_MULTIPLE_REG:
    {
      if (MODBUS_ASCII_SLAVE_MODE == MB_SERIAL_STACK_MODE)
      {
        /* LRC value is only 1 byte */
        u32_pdu_len_const = READ_WRITE_MULTIPLE_REG_PKT_SIZE_CONST - 1;
      }
      else if (MODBUS_RTU_SLAVE_MODE == MB_SERIAL_STACK_MODE)
      {
        u32_pdu_len_const = READ_WRITE_MULTIPLE_REG_PKT_SIZE_CONST;
      }
    }
    break;

  default:
    u32_return = ERR_ILLEGAL_FUNCTION;
  }

  if ((pu8_mb_recv_pkt[SLAVE_ID_IDX] >= s32_slave_id_low_range) && (pu8_mb_recv_pkt[SLAVE_ID_IDX] <= SLAVE_ID_HI_RANGE) )
  {
    switch(pu8_mb_recv_pkt[FUNC_CODE_IDX])
    {
    case FUNC_CODE_READ_COIL:
      {
        if (u32_pdu_len_const != u32_recv_pkt_len)
        {
          u32_return = ERR_ILLEGAL_DATA_VALUE;
        }
        else
        {
          u16_cnt  = UINT8_TO_UINT16(pu8_mb_recv_pkt, REQ_QUANTITY_IDX);
          if ((MIN_READ_DISCRETE_CNT > u16_cnt) || (MAX_READ_DISCRETE_CNT < u16_cnt))
          {
            u32_return = ERR_ILLEGAL_DATA_VALUE;
          }
        }
      }
      break;
    case FUNC_CODE_READ_INPUT:
      {
        if (u32_pdu_len_const != u32_recv_pkt_len)
        {
          u32_return = ERR_ILLEGAL_DATA_VALUE;
        }
        else
        {
          u16_cnt  = UINT8_TO_UINT16(pu8_mb_recv_pkt, REQ_QUANTITY_IDX);
          if ((MIN_READ_DISCRETE_CNT > u16_cnt) || (MAX_READ_DISCRETE_CNT < u16_cnt))
          {
            u32_return = ERR_ILLEGAL_DATA_VALUE;
          }
        }
      }

      break;

    case FUNC_CODE_READ_HOLD_REG:
      {
        if (u32_pdu_len_const != u32_recv_pkt_len)
        {
          u32_return = ERR_ILLEGAL_DATA_VALUE;
        }
        else
        {
          u16_cnt  = UINT8_TO_UINT16(pu8_mb_recv_pkt, REQ_QUANTITY_IDX);
          if ((MIN_READ_REG_CNT > u16_cnt) || (MAX_READ_REG_CNT < u16_cnt))
          {
            u32_return = ERR_ILLEGAL_DATA_VALUE;
          }
        }
      }
      break;

    case FUNC_CODE_READ_INPUT_REG:
      {
        if (u32_pdu_len_const != u32_recv_pkt_len)
        {
          u32_return = ERR_ILLEGAL_DATA_VALUE;
        }
        else
        {
          u16_cnt  = UINT8_TO_UINT16(pu8_mb_recv_pkt, REQ_QUANTITY_IDX);
          if ((MIN_READ_REG_CNT > u16_cnt) || (MAX_READ_REG_CNT < u16_cnt))
          {
            u32_return = ERR_ILLEGAL_DATA_VALUE;
          }
        }
      }
      break;

    case FUNC_CODE_WRITE_SINGLE_COIL:
      {
        if (u32_pdu_len_const != u32_recv_pkt_len)
        {
          u32_return = ERR_ILLEGAL_DATA_VALUE;
        }
        else
        {
          u16_cnt  = UINT8_TO_UINT16(pu8_mb_recv_pkt, REQ_QUANTITY_IDX);
          if ((MIN_WRITE_COIL_VALUE != u16_cnt) && (MAX_WRITE_COIL_VALUE != u16_cnt))
          {
            u32_return = ERR_ILLEGAL_DATA_VALUE;
          }
        }
      }
      break;

    case FUNC_CODE_WRITE_SINGLE_REG:
      {
        if (u32_pdu_len_const != u32_recv_pkt_len)
        {
          u32_return = ERR_ILLEGAL_DATA_VALUE;
        }
      }
      break;

    case FUNC_CODE_WRITE_MULTIPLE_COIL:
      {
        u8_byte_cnt = pu8_mb_recv_pkt[REQ_NUM_BYT_IDX];

        if ((u32_pdu_len_const + u8_byte_cnt) != u32_recv_pkt_len)
        {
          u32_return = ERR_ILLEGAL_DATA_VALUE;
        }
        else
        {
          u16_cnt  = UINT8_TO_UINT16(pu8_mb_recv_pkt, REQ_QUANTITY_IDX);
          if (0 != (u16_cnt % 8))
          {
            u8_temp = (u16_cnt / 8) + 1;
          }
          else
          {
            u8_temp = (u16_cnt / 8);
          }
          if ((MIN_MULTIPLE_DISCRETE_WRITE_CNT > u16_cnt) || (MAX_MULTIPLE_DISCRETE_WRITE_CNT < u16_cnt) || (u8_byte_cnt != u8_temp))
          {
            u32_return = ERR_ILLEGAL_DATA_VALUE;
          }
        }
      }
      break;

    case FUNC_CODE_WRITE_MULTIPLE_REG:
      {
        u8_byte_cnt = pu8_mb_recv_pkt[REQ_NUM_BYT_IDX];

        if ((u32_pdu_len_const + u8_byte_cnt) != u32_recv_pkt_len)
        {
          u32_return = ERR_ILLEGAL_DATA_VALUE;
        }
        else
        {
          u16_cnt  = UINT8_TO_UINT16(pu8_mb_recv_pkt,REQ_QUANTITY_IDX);
          if ((MIN_MULTIPLE_REG_WRITE_CNT > u16_cnt) || (MAX_MULTIPLE_REG_WRITE_CNT < u16_cnt) || (u8_byte_cnt != (2 * u16_cnt)))
          {
            u32_return = ERR_ILLEGAL_DATA_VALUE;
          }
        }
      }
      break;

    case FUNC_CODE_READ_WRITE_MULTIPLE_REG:
      {
        u8_byte_cnt = pu8_mb_recv_pkt[REQ_NUM_BYT_WRITE_IDX];

        if ((u32_pdu_len_const + u8_byte_cnt) != u32_recv_pkt_len)
        {
          u32_return = ERR_ILLEGAL_DATA_VALUE;
        }
        else
        {
          u16_cnt     = UINT8_TO_UINT16(pu8_mb_recv_pkt, REQ_QUANTITY_IDX);
          if ((MIN_READ_REG_CNT > u16_cnt) || (MAX_READ_REG_CNT < u16_cnt))
          {
            u32_return = ERR_ILLEGAL_DATA_VALUE;
          }
          else
          {
            u16_cnt  = UINT8_TO_UINT16(pu8_mb_recv_pkt, REQ_NUM_WRITE_IDX);
            if ((MIN_MULTIPLE_READ_WRITE_CNT > u16_cnt) || (MAX_MULTIPLE_READ_WRITE_CNT < u16_cnt) || (u8_byte_cnt != (2 * u16_cnt)))
            {
              u32_return = ERR_ILLEGAL_DATA_VALUE;
            }
          }
        }
      }
      break;

    default:
      u32_return = ERR_ILLEGAL_FUNCTION;
    }
  }
  else
  {
    u32_return = ERR_INVALID_SLAVE_ID;
  }

  if ((BROADCAST_ID == pu8_mb_recv_pkt[SLAVE_ID_IDX]) &&
      ((FUNC_CODE_WRITE_SINGLE_COIL != pu8_mb_recv_pkt[FUNC_CODE_IDX] &&
        FUNC_CODE_WRITE_SINGLE_REG != pu8_mb_recv_pkt[FUNC_CODE_IDX] &&
        FUNC_CODE_WRITE_MULTIPLE_COIL != pu8_mb_recv_pkt[FUNC_CODE_IDX] &&
        FUNC_CODE_WRITE_MULTIPLE_REG != pu8_mb_recv_pkt[FUNC_CODE_IDX])))
  {
    u32_return = ERR_OK_WITH_NO_RESPONSE;
  }

  return u32_return;
}

/** @brief RS485 Transmit enable
 *
 *  This function switches RS485 transceiver to transmission mode.
 *
 *  @retval void
 */
void_t Modbus_RS485_TX_enable( )
{
  GPIO_SET();
}

 /** @brief RS485 Transmit disable
 *
 *  This function switches RS485 transceiver to reception mode.
 *
 *  @retval void
 */
void_t Modbus_RS485_TX_disable( )
{
  uart_rxdata_ready(MB_UART_CHANNEL);

  GPIO_RESET();
}

/** @brief MODBUS terminate serial stack API
 *
 *  This API terminate MODBUS serial stack.
 *
 *  @retval ERR_OK on successful termination
 *  @retval ERR_STACK_TERM if stack termination fails
 */
uint32_t Modbus_serial_stack_terminate()
{
    uint32_t u32_status = ERR_OK;
    do
    {
        u32_status = Modbus_rtos_terminate_task(MODBUS_TASK_ID_SERIAL_RECEIVE);
        if (ERR_OK != u32_status)
        {
            DEBUG_PRINT("\nSerial receive task termination failed\n");
            break;
        }
        u32_status = Modbus_rtos_terminate_task(MODBUS_TASK_ID_SERIAL);
        if (ERR_OK != u32_status)
        {
            DEBUG_PRINT("\nSerial process task termination failed\n");
            break;
        }
        u32_status = Modbus_rtos_delete_mailbox(MODBUS_MAILBOX_ID_SERIAL_RECEIVE);
        if (ERR_OK != u32_status)
        {
            DEBUG_PRINT("\nSerial mailbox deletion failed\n");
            break;
        }
        u32_status = Modbus_rtos_delete_eventgroup(MODBUS_EVENTGROUP_ID_SERIAL);
        if (ERR_OK != u32_status)
        {
            DEBUG_PRINT("\nSerial flag deletion failed\n");
            break;
        }

        u32_status = Modbus_rtos_delete_eventgroup(MODBUS_EVENTGROUP_ID_SERIAL_RESPONSE);
        if (ERR_OK != u32_status)
        {
          DEBUG_PRINT("\nSerial response flag deletion failed\n");
        }
    }while(0);

    if ((MODBUS_RTU_SLAVE_MODE == MB_SERIAL_STACK_MODE) || (MODBUS_ASCII_SLAVE_MODE == MB_SERIAL_STACK_MODE))
    {
        Modbus_free(pt_slave_map_init);
    }

    if (ERR_OK != u32_status)
    {
        u32_status = ERR_STACK_TERM;
    }
    return(u32_status);
}

/** @brief Modbus Slave frame response
 *
 *  This function is invoked when the stack is in slave mode(RTU or ASCII).
 *  The mb_serial structure is updated using the information from response structure provided by the user Application.
 *
 *  @param[out] pt_mbserial_queue_elmnt     Structure pointer containing user information
 *
 *  @retval void
 */
void_t Modbus_slave_frame_response(
                                   p_mbserial_queue_elmnt_t pt_mbserial_queue_elmnt)
{
  uint32_t u32_idx1;
  uint32_t u32_idx2;
  uint8_t u8_func_code;

  u8_func_code = pt_mbserial_queue_elmnt->aru8_data_packet[FUNC_CODE_IDX];
  memset(pt_mbserial_queue_elmnt->aru8_data_packet, 0, MAX_DATA_SIZE);

  /** Slave Side */
  switch (u8_func_code)
  {
  case FUNC_CODE_READ_COIL:
    {
      pt_mbserial_queue_elmnt->aru8_data_packet[SLAVE_ID_IDX]     = (spt_resp_read_coils->u8_slave_id);
      if (SUCCESS_EXP_CODE == spt_resp_read_coils->u8_exception_code)
      {
        pt_mbserial_queue_elmnt->aru8_data_packet[FUNC_CODE_IDX]  = FUNC_CODE_READ_COIL;
        pt_mbserial_queue_elmnt->aru8_data_packet[NUM_OF_BYT_IDX] = spt_resp_read_coils->u8_num_of_bytes;
        for(u32_idx1 = DATA_IDX, u32_idx2 = 0; u32_idx2 < spt_resp_read_coils->u8_num_of_bytes; u32_idx1++, u32_idx2++)
        {
          pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx1] = spt_resp_read_coils->aru8_data[u32_idx2];
        }
        pt_mbserial_queue_elmnt->u32_num_of_bytes = DATA_IDX + (spt_resp_read_coils->u8_num_of_bytes);
      }
      else
      {
        pt_mbserial_queue_elmnt->aru8_data_packet[FUNC_CODE_IDX] = EXP_CODE_READ_COIL;
        pt_mbserial_queue_elmnt->aru8_data_packet[EXP_CODE_IDX]  = spt_resp_read_coils->u8_exception_code;
        pt_mbserial_queue_elmnt->u32_num_of_bytes                = EXP_NUM_BYTES;
      }
      if (NULL == spt_resp_read_coils)
      {
        DEBUG_PRINT("\nMemory already freed\n");
      }
      else
      {
        Modbus_free(spt_resp_read_coils);
      }
    }
    break;
  case FUNC_CODE_READ_INPUT:
    {
      pt_mbserial_queue_elmnt->aru8_data_packet[SLAVE_ID_IDX]     = spt_resp_read_inputs->u8_slave_id;
      if (SUCCESS_EXP_CODE == spt_resp_read_inputs->u8_exception_code)
      {
        pt_mbserial_queue_elmnt->aru8_data_packet[FUNC_CODE_IDX]  = FUNC_CODE_READ_INPUT;
        pt_mbserial_queue_elmnt->aru8_data_packet[NUM_OF_BYT_IDX] = spt_resp_read_inputs->u8_num_of_bytes;
        for (u32_idx1 = DATA_IDX, u32_idx2 = 0; u32_idx2 < spt_resp_read_inputs->u8_num_of_bytes; u32_idx1++, u32_idx2++)
        {
          pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx1] = spt_resp_read_inputs->aru8_data[u32_idx2];
        }
        pt_mbserial_queue_elmnt->u32_num_of_bytes = DATA_IDX + (spt_resp_read_inputs->u8_num_of_bytes);
      }
      else
      {
        pt_mbserial_queue_elmnt->aru8_data_packet[FUNC_CODE_IDX] = EXP_CODE_READ_INPUT;
        pt_mbserial_queue_elmnt->aru8_data_packet[EXP_CODE_IDX]  = spt_resp_read_inputs->u8_exception_code;
        pt_mbserial_queue_elmnt->u32_num_of_bytes                = EXP_NUM_BYTES;
      }
      if (NULL == spt_resp_read_inputs)
      {
        DEBUG_PRINT("\nMemory already freed\n");
      }
      else
      {
        Modbus_free(spt_resp_read_inputs);
      }
    }
    break;
  case FUNC_CODE_READ_HOLD_REG:
    {
      pt_mbserial_queue_elmnt->aru8_data_packet[SLAVE_ID_IDX]      = spt_resp_read_holding_reg->u8_slave_id;
      if (SUCCESS_EXP_CODE == spt_resp_read_holding_reg->u8_exception_code)
      {
        pt_mbserial_queue_elmnt->aru8_data_packet[FUNC_CODE_IDX]   = FUNC_CODE_READ_HOLD_REG;
        pt_mbserial_queue_elmnt->aru8_data_packet[NUM_OF_BYT_IDX]  = spt_resp_read_holding_reg->u8_num_of_bytes;

//        for (u32_idx1 = DATA_IDX, u32_idx2 = 0; u32_idx2 < (spt_resp_read_holding_reg->u8_num_of_bytes / 2); u32_idx2++)
//        {
//          pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx1++] = GET_MSB(spt_resp_read_holding_reg->aru16_data[u32_idx2]);
//          pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx1++] = GET_LSB(spt_resp_read_holding_reg->aru16_data[u32_idx2]);
//        }
        
        if((getModbusDataInv()==1))
        {
          for (u32_idx1 = DATA_IDX, u32_idx2 = 0; u32_idx2 < (spt_resp_read_holding_reg->u8_num_of_bytes>>1); u32_idx2++)
          {
            pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx1++] = GET_MSB(spt_resp_read_holding_reg->aru16_data[u32_idx2]);
            pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx1++] = GET_LSB(spt_resp_read_holding_reg->aru16_data[u32_idx2]);
          }
        }
        else
        {
           //u32_idx1 数值从2开始的。 
            int32_t i32_idx2;
             for (u32_idx1 = DATA_IDX, i32_idx2 = (spt_resp_read_holding_reg->u8_num_of_bytes>>1)-1; i32_idx2 >=0 ; i32_idx2--)
            {
              pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx1++] = GET_MSB(spt_resp_read_holding_reg->aru16_data[i32_idx2]);
              pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx1++] = GET_LSB(spt_resp_read_holding_reg->aru16_data[i32_idx2]);
            }
        }
        
        pt_mbserial_queue_elmnt->u32_num_of_bytes = DATA_IDX + spt_resp_read_holding_reg->u8_num_of_bytes;
      }
      else
      {
        pt_mbserial_queue_elmnt->aru8_data_packet[FUNC_CODE_IDX] = EXP_CODE_READ_HOLD_REG;
        pt_mbserial_queue_elmnt->aru8_data_packet[EXP_CODE_IDX]  = spt_resp_read_holding_reg->u8_exception_code;
        pt_mbserial_queue_elmnt->u32_num_of_bytes                = EXP_NUM_BYTES;
      }
      if (NULL == spt_resp_read_holding_reg)
      {
        DEBUG_PRINT("\nMemory already freed\n");
      }
      else
      {
        Modbus_free(spt_resp_read_holding_reg);
      }
    }
    break;
  case FUNC_CODE_READ_INPUT_REG:
    {
      pt_mbserial_queue_elmnt->aru8_data_packet[SLAVE_ID_IDX]     = spt_resp_read_input_reg->u8_slave_id;
      if (SUCCESS_EXP_CODE == spt_resp_read_input_reg->u8_exception_code)
      {
        pt_mbserial_queue_elmnt->aru8_data_packet[FUNC_CODE_IDX]  = FUNC_CODE_READ_INPUT_REG;
        pt_mbserial_queue_elmnt->aru8_data_packet[NUM_OF_BYT_IDX] = spt_resp_read_input_reg->u8_num_of_bytes;
        for (u32_idx1 = DATA_IDX,u32_idx2 = 0; u32_idx2 < (spt_resp_read_input_reg->u8_num_of_bytes / 2); u32_idx2++)
        {
          pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx1++] = GET_MSB(spt_resp_read_input_reg->aru16_data[u32_idx2]);
          pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx1++] = GET_LSB(spt_resp_read_input_reg->aru16_data[u32_idx2]);
        }
        pt_mbserial_queue_elmnt->u32_num_of_bytes = DATA_IDX +  spt_resp_read_input_reg->u8_num_of_bytes;
      }
      else
      {
        pt_mbserial_queue_elmnt->aru8_data_packet[FUNC_CODE_IDX] = EXP_CODE_READ_INPUT_REG;
        pt_mbserial_queue_elmnt->aru8_data_packet[EXP_CODE_IDX]  = spt_resp_read_input_reg->u8_exception_code;
        pt_mbserial_queue_elmnt->u32_num_of_bytes                = EXP_NUM_BYTES;
      }
      if (NULL == spt_resp_read_input_reg)
      {
        DEBUG_PRINT("\nMemory already freed\n");
      }
      else
      {
        Modbus_free(spt_resp_read_input_reg);
      }
    }
    break;
  case FUNC_CODE_WRITE_SINGLE_COIL:
    {
      pt_mbserial_queue_elmnt->aru8_data_packet[SLAVE_ID_IDX]     = spt_resp_write_single_coil->u8_slave_id;
      if (SUCCESS_EXP_CODE == spt_resp_write_single_coil->u8_exception_code)
      {
        pt_mbserial_queue_elmnt->aru8_data_packet[FUNC_CODE_IDX]  = FUNC_CODE_WRITE_SINGLE_COIL;
        pt_mbserial_queue_elmnt->aru8_data_packet[ADDRESS_IDX]    = GET_MSB(spt_resp_write_single_coil->u16_output_addr);
        pt_mbserial_queue_elmnt->aru8_data_packet[ADDRESS_IDX_LO] = GET_LSB(spt_resp_write_single_coil->u16_output_addr);
        pt_mbserial_queue_elmnt->aru8_data_packet[VALUE_IDX]      = GET_MSB(spt_resp_write_single_coil->u16_output_value);
        pt_mbserial_queue_elmnt->aru8_data_packet[VALUE_IDX_LO]   = GET_LSB(spt_resp_write_single_coil->u16_output_value);
        pt_mbserial_queue_elmnt->u32_num_of_bytes                 = WRITE_NUM_BYTES;
      }
      else
      {
        pt_mbserial_queue_elmnt->aru8_data_packet[FUNC_CODE_IDX]  = EXP_CODE_WRITE_SINGLE_COIL;
        pt_mbserial_queue_elmnt->aru8_data_packet[EXP_CODE_IDX]   = spt_resp_write_single_coil->u8_exception_code;
        pt_mbserial_queue_elmnt->u32_num_of_bytes                 = EXP_NUM_BYTES;
      }
      if (NULL == spt_resp_write_single_coil)
      {
        DEBUG_PRINT("\nMemory already freed\n");
      }
      else
      {
        Modbus_free(spt_resp_write_single_coil);
      }
    }
    break;
  case FUNC_CODE_WRITE_SINGLE_REG:
    {
      pt_mbserial_queue_elmnt->aru8_data_packet[SLAVE_ID_IDX]     = spt_resp_write_single_reg->u8_slave_id;
      if (SUCCESS_EXP_CODE == spt_resp_write_single_reg->u8_exception_code)
      {
        pt_mbserial_queue_elmnt->aru8_data_packet[FUNC_CODE_IDX]  = FUNC_CODE_WRITE_SINGLE_REG;
        pt_mbserial_queue_elmnt->aru8_data_packet[ADDRESS_IDX]    = GET_MSB(spt_resp_write_single_reg->u16_register_addr);
        pt_mbserial_queue_elmnt->aru8_data_packet[ADDRESS_IDX_LO] = GET_LSB(spt_resp_write_single_reg->u16_register_addr);
        pt_mbserial_queue_elmnt->aru8_data_packet[VALUE_IDX]      = GET_MSB(spt_resp_write_single_reg->u16_register_value);
        pt_mbserial_queue_elmnt->aru8_data_packet[VALUE_IDX_LO]   = GET_LSB(spt_resp_write_single_reg->u16_register_value);
        pt_mbserial_queue_elmnt->u32_num_of_bytes                 = WRITE_NUM_BYTES;
      }
      else
      {
        pt_mbserial_queue_elmnt->aru8_data_packet[FUNC_CODE_IDX]  = EXP_CODE_WRITE_SINGLE_REG;
        pt_mbserial_queue_elmnt->aru8_data_packet[EXP_CODE_IDX]   = spt_resp_write_single_reg->u8_exception_code;
        pt_mbserial_queue_elmnt->u32_num_of_bytes                 = EXP_NUM_BYTES;
      }
      if (NULL == spt_resp_write_single_reg)
      {
        DEBUG_PRINT("\nMemory already freed\n");
      }
      else
      {
        Modbus_free(spt_resp_write_single_reg);
      }
    }
    break;
  case FUNC_CODE_WRITE_MULTIPLE_COIL:
    {
      pt_mbserial_queue_elmnt->aru8_data_packet[SLAVE_ID_IDX]     = spt_resp_write_multiple_coils->u8_slave_id;
      if (SUCCESS_EXP_CODE == spt_resp_write_multiple_coils->u8_exception_code)
      {
        pt_mbserial_queue_elmnt->aru8_data_packet[FUNC_CODE_IDX]  = FUNC_CODE_WRITE_MULTIPLE_COIL;
        pt_mbserial_queue_elmnt->aru8_data_packet[ADDRESS_IDX]    = GET_MSB(spt_resp_write_multiple_coils->u16_start_addr);
        pt_mbserial_queue_elmnt->aru8_data_packet[ADDRESS_IDX_LO] = GET_LSB(spt_resp_write_multiple_coils->u16_start_addr);
        pt_mbserial_queue_elmnt->aru8_data_packet[VALUE_IDX]      = GET_MSB(spt_resp_write_multiple_coils->u16_num_of_outputs);
        pt_mbserial_queue_elmnt->aru8_data_packet[VALUE_IDX_LO]   = GET_LSB(spt_resp_write_multiple_coils->u16_num_of_outputs);
        pt_mbserial_queue_elmnt->u32_num_of_bytes                 = WRITE_NUM_BYTES;
      }
      else
      {
        pt_mbserial_queue_elmnt->aru8_data_packet[FUNC_CODE_IDX]  = EXP_CODE_WRITE_MULTIPLE_COIL;
        pt_mbserial_queue_elmnt->aru8_data_packet[EXP_CODE_IDX]   = spt_resp_write_multiple_coils->u8_exception_code;
        pt_mbserial_queue_elmnt->u32_num_of_bytes                 = EXP_NUM_BYTES;
      }
      if (NULL == spt_resp_write_multiple_coils)
      {
        DEBUG_PRINT("\nMemory already freed\n");
      }
      else
      {
        Modbus_free(spt_resp_write_multiple_coils);
      }
    }
    break;
  case FUNC_CODE_WRITE_MULTIPLE_REG:
    {
      pt_mbserial_queue_elmnt->aru8_data_packet[SLAVE_ID_IDX]     = spt_resp_write_multiple_reg->u8_slave_id;
      if (SUCCESS_EXP_CODE == spt_resp_write_multiple_reg->u8_exception_code)
      {
        pt_mbserial_queue_elmnt->aru8_data_packet[FUNC_CODE_IDX]  = FUNC_CODE_WRITE_MULTIPLE_REG;
        pt_mbserial_queue_elmnt->aru8_data_packet[ADDRESS_IDX]    = GET_MSB(spt_resp_write_multiple_reg->u16_start_addr);
        pt_mbserial_queue_elmnt->aru8_data_packet[ADDRESS_IDX_LO] = GET_LSB(spt_resp_write_multiple_reg->u16_start_addr);
        pt_mbserial_queue_elmnt->aru8_data_packet[VALUE_IDX]      = GET_MSB(spt_resp_write_multiple_reg->u16_num_of_reg);
        pt_mbserial_queue_elmnt->aru8_data_packet[VALUE_IDX_LO]   = GET_LSB(spt_resp_write_multiple_reg->u16_num_of_reg);
        pt_mbserial_queue_elmnt->u32_num_of_bytes                 = WRITE_NUM_BYTES;
      }
      else
      {
        pt_mbserial_queue_elmnt->aru8_data_packet[FUNC_CODE_IDX]  = EXP_CODE_WRITE_MULTIPLE_REG;
        pt_mbserial_queue_elmnt->aru8_data_packet[EXP_CODE_IDX]   = spt_resp_write_multiple_reg->u8_exception_code;
        pt_mbserial_queue_elmnt->u32_num_of_bytes                 = EXP_NUM_BYTES;
      }
      if (NULL == spt_resp_write_multiple_reg)
      {
        DEBUG_PRINT("\nMemory already freed\n");
      }
      else
      {
        Modbus_free(spt_resp_write_multiple_reg);
      }
    }
    break;
  case FUNC_CODE_READ_WRITE_MULTIPLE_REG:
    {
      pt_mbserial_queue_elmnt->aru8_data_packet[SLAVE_ID_IDX]     = spt_resp_read_write_multiple_reg->u8_slave_id;
      if (SUCCESS_EXP_CODE == spt_resp_read_write_multiple_reg->u8_exception_code)
      {
        pt_mbserial_queue_elmnt->aru8_data_packet[FUNC_CODE_IDX]  = FUNC_CODE_READ_WRITE_MULTIPLE_REG;
        pt_mbserial_queue_elmnt->aru8_data_packet[NUM_OF_BYT_IDX] = spt_resp_read_write_multiple_reg->u8_num_of_bytes;
        for(u32_idx1 = DATA_IDX,u32_idx2 = 0; u32_idx2 < (spt_resp_read_write_multiple_reg->u8_num_of_bytes/2); u32_idx2++)
        {
          pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx1++]   = GET_MSB(spt_resp_read_write_multiple_reg->aru16_read_data[u32_idx2]);
          pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx1++]   = GET_LSB(spt_resp_read_write_multiple_reg->aru16_read_data[u32_idx2]);
        }
        pt_mbserial_queue_elmnt->u32_num_of_bytes = DATA_IDX + spt_resp_read_write_multiple_reg->u8_num_of_bytes;
      }
      else
      {
        pt_mbserial_queue_elmnt->aru8_data_packet[FUNC_CODE_IDX]  = EXP_CODE_READ_WRITE_MULTIPLE_REG;
        pt_mbserial_queue_elmnt->aru8_data_packet[EXP_CODE_IDX]   = spt_resp_read_write_multiple_reg->u8_exception_code;
        pt_mbserial_queue_elmnt->u32_num_of_bytes                 = EXP_NUM_BYTES;
      }
      if (NULL == spt_resp_read_write_multiple_reg)
      {
        DEBUG_PRINT("\nMemory already freed\n");
      }
      else
      {
        Modbus_free(spt_resp_read_write_multiple_reg);
      }
    }
    break;
  default:

    pt_mbserial_queue_elmnt->aru8_data_packet[SLAVE_ID_IDX]  = spt_resp_invalid_function_code->u8_slave_id;
    pt_mbserial_queue_elmnt->aru8_data_packet[FUNC_CODE_IDX] = (u8_func_code | EXP_INVALID_FUNC);
    pt_mbserial_queue_elmnt->aru8_data_packet[EXP_CODE_IDX]  = spt_resp_invalid_function_code->u8_exception_code;
    pt_mbserial_queue_elmnt->u32_num_of_bytes                = EXP_NUM_BYTES;
    if (NULL == spt_resp_invalid_function_code)
    {
      DEBUG_PRINT("\nMemory already freed\n");
    }
    else
    {
      Modbus_free(spt_resp_invalid_function_code);
    }

    break;
  }
}

/** @brief Modbus Master frame request
 *
 *  This function is invoked when the stack is in master mode(RTU or ASCII).
 *  The mb_serial structure is updated using the information from request structure provided by the user Application.
 *
 *  @param[out] pt_mbserial_queue_elmnt     Structure pointer containing user information
 *
 *  @retval void
 */
void_t Modbus_master_frame_request(
                                   p_mbserial_queue_elmnt_t pt_mbserial_queue_elmnt)
{
  uint32_t u32_idx  = 0;
  uint32_t u32_idx2 = 0;

  memset(pt_mbserial_queue_elmnt->aru8_data_packet, 0, MAX_DATA_SIZE);

  switch(pt_mbserial_queue_elmnt->u8_func_code)
  {
  case FUNC_CODE_READ_COIL:
    pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx++]      =
      ((p_req_read_coils_t)pt_mbserial_queue_elmnt->pu8_input_request)->u8_slave_id;
    pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx++]      = FUNC_CODE_READ_COIL;
    pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx++]      =
      GET_MSB(((p_req_read_coils_t)pt_mbserial_queue_elmnt->pu8_input_request)->u16_start_addr);
    pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx++]      =
      GET_LSB(((p_req_read_coils_t)pt_mbserial_queue_elmnt->pu8_input_request)->u16_start_addr);
    pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx++]      =
      GET_MSB(((p_req_read_coils_t)pt_mbserial_queue_elmnt->pu8_input_request)->u16_num_of_coils);
    pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx]        =
      GET_LSB(((p_req_read_coils_t)pt_mbserial_queue_elmnt->pu8_input_request)->u16_num_of_coils);
    pt_mbserial_queue_elmnt->u32_num_of_bytes                 = SERIAL_FUNC_CODE_READ_PKT_LEN;
    break;
  case FUNC_CODE_READ_INPUT:
    pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx++]      =
      ((p_req_read_inputs_t)pt_mbserial_queue_elmnt->pu8_input_request)->u8_slave_id;
    pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx++]      = FUNC_CODE_READ_INPUT;
    pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx++]      =
      GET_MSB(((p_req_read_inputs_t)pt_mbserial_queue_elmnt->pu8_input_request)->u16_start_addr);
    pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx++]      =
      GET_LSB(((p_req_read_inputs_t)pt_mbserial_queue_elmnt->pu8_input_request)->u16_start_addr);
    pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx++]      =
      GET_MSB(((p_req_read_inputs_t)pt_mbserial_queue_elmnt->pu8_input_request)->u16_num_of_inputs);
    pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx]        =
      GET_LSB(((p_req_read_inputs_t)pt_mbserial_queue_elmnt->pu8_input_request)->u16_num_of_inputs);
    pt_mbserial_queue_elmnt->u32_num_of_bytes                 = SERIAL_FUNC_CODE_READ_PKT_LEN;
    break;
  case FUNC_CODE_READ_HOLD_REG:
    pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx++]      =
      ((p_req_read_holding_reg_t)pt_mbserial_queue_elmnt->pu8_input_request)->u8_slave_id;
    pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx++]      = FUNC_CODE_READ_HOLD_REG;
    pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx++]      =
      GET_MSB(((p_req_read_holding_reg_t)pt_mbserial_queue_elmnt->pu8_input_request)->u16_start_addr);
    pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx++]      =
      GET_LSB(((p_req_read_holding_reg_t)pt_mbserial_queue_elmnt->pu8_input_request)->u16_start_addr);
    pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx++]      =
      GET_MSB(((p_req_read_holding_reg_t)pt_mbserial_queue_elmnt->pu8_input_request)->u16_num_of_reg);
    pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx]        =
      GET_LSB(((p_req_read_holding_reg_t)pt_mbserial_queue_elmnt->pu8_input_request)->u16_num_of_reg);
    pt_mbserial_queue_elmnt->u32_num_of_bytes                 = SERIAL_FUNC_CODE_READ_PKT_LEN;
    break;
  case FUNC_CODE_READ_INPUT_REG:
    pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx++]      =
      ((p_req_read_input_reg_t)pt_mbserial_queue_elmnt->pu8_input_request)->u8_slave_id;
    pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx++]      = FUNC_CODE_READ_INPUT_REG;
    pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx++]      =
      GET_MSB(((p_req_read_input_reg_t)pt_mbserial_queue_elmnt->pu8_input_request)->u16_start_addr);
    pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx++]      =
      GET_LSB(((p_req_read_input_reg_t)pt_mbserial_queue_elmnt->pu8_input_request)->u16_start_addr);
    pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx++]      =
      GET_MSB(((p_req_read_input_reg_t)pt_mbserial_queue_elmnt->pu8_input_request)->u16_num_of_reg);
    pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx]        =
      GET_LSB(((p_req_read_input_reg_t)pt_mbserial_queue_elmnt->pu8_input_request)->u16_num_of_reg);
    pt_mbserial_queue_elmnt->u32_num_of_bytes                 = SERIAL_FUNC_CODE_READ_PKT_LEN;
    break;
  case FUNC_CODE_WRITE_SINGLE_COIL:
    pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx++]      =
      ((p_req_write_single_coil_t)pt_mbserial_queue_elmnt->pu8_input_request)->u8_slave_id;
    pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx++]      = FUNC_CODE_WRITE_SINGLE_COIL;
    pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx++]      =
      GET_MSB(((p_req_write_single_coil_t)pt_mbserial_queue_elmnt->pu8_input_request)->u16_output_addr);
    pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx++]      =
      GET_LSB(((p_req_write_single_coil_t)pt_mbserial_queue_elmnt->pu8_input_request)->u16_output_addr);
    pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx++]      =
      GET_MSB(((p_req_write_single_coil_t)pt_mbserial_queue_elmnt->pu8_input_request)->u16_output_value);
    pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx]        =
      GET_LSB(((p_req_write_single_coil_t)pt_mbserial_queue_elmnt->pu8_input_request)->u16_output_value);
    pt_mbserial_queue_elmnt->u32_num_of_bytes                 = SERIAL_FUNC_CODE_READ_PKT_LEN;
    break;
  case FUNC_CODE_WRITE_SINGLE_REG:
    pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx++]      =
      ((p_req_write_single_reg_t)pt_mbserial_queue_elmnt->pu8_input_request)->u8_slave_id;
    pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx++]      = FUNC_CODE_WRITE_SINGLE_REG;
    pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx++]      =
      GET_MSB(((p_req_write_single_reg_t)pt_mbserial_queue_elmnt->pu8_input_request)->u16_register_addr);
    pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx++]      =
      GET_LSB(((p_req_write_single_reg_t)pt_mbserial_queue_elmnt->pu8_input_request)->u16_register_addr);
    pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx++]      =
      GET_MSB(((p_req_write_single_reg_t)pt_mbserial_queue_elmnt->pu8_input_request)->u16_register_value);
    pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx]        =
      GET_LSB(((p_req_write_single_reg_t)pt_mbserial_queue_elmnt->pu8_input_request)->u16_register_value);
    pt_mbserial_queue_elmnt->u32_num_of_bytes                 = SERIAL_FUNC_CODE_READ_PKT_LEN;
    break;
  case FUNC_CODE_WRITE_MULTIPLE_COIL:
    pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx++]      =
      ((p_req_write_multiple_coils_t)pt_mbserial_queue_elmnt->pu8_input_request)->u8_slave_id;
    pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx++]      = FUNC_CODE_WRITE_MULTIPLE_COIL;
    pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx++]      =
      GET_MSB(((p_req_write_multiple_coils_t)pt_mbserial_queue_elmnt->pu8_input_request)->u16_start_addr);
    pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx++]      =
      GET_LSB(((p_req_write_multiple_coils_t)pt_mbserial_queue_elmnt->pu8_input_request)->u16_start_addr);
    pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx++]      =
      GET_MSB(((p_req_write_multiple_coils_t)pt_mbserial_queue_elmnt->pu8_input_request)->u16_num_of_outputs);
    pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx++]      =
      GET_LSB(((p_req_write_multiple_coils_t)pt_mbserial_queue_elmnt->pu8_input_request)->u16_num_of_outputs);
    pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx++]      =
      ((p_req_write_multiple_coils_t)pt_mbserial_queue_elmnt->pu8_input_request)->u8_num_of_bytes;
    for (u32_idx2 = 0; u32_idx2 < ((p_req_write_multiple_coils_t)pt_mbserial_queue_elmnt->pu8_input_request)->u8_num_of_bytes; u32_idx2++)
    {
      pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx++] =
        ((p_req_write_multiple_coils_t)pt_mbserial_queue_elmnt->pu8_input_request)->aru8_data[u32_idx2];
    }
    pt_mbserial_queue_elmnt->u32_num_of_bytes = SERIAL_FUNC_CODE_WRITE_PKT_LEN +
      ((p_req_write_multiple_coils_t)pt_mbserial_queue_elmnt->pu8_input_request)->u8_num_of_bytes;

    break;
  case FUNC_CODE_WRITE_MULTIPLE_REG:
    pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx++]      =
      ((p_req_write_multiple_reg_t)pt_mbserial_queue_elmnt->pu8_input_request)->u8_slave_id;
    pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx++]      = FUNC_CODE_WRITE_MULTIPLE_REG;
    pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx++]      =
      GET_MSB(((p_req_write_multiple_reg_t)pt_mbserial_queue_elmnt->pu8_input_request)->u16_start_addr);
    pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx++]      =
      GET_LSB(((p_req_write_multiple_reg_t)pt_mbserial_queue_elmnt->pu8_input_request)->u16_start_addr);
    pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx++]      =
      GET_MSB(((p_req_write_multiple_reg_t)pt_mbserial_queue_elmnt->pu8_input_request)->u16_num_of_reg);
    pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx++]      =
      GET_LSB(((p_req_write_multiple_reg_t)pt_mbserial_queue_elmnt->pu8_input_request)->u16_num_of_reg);
    pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx++]      =
      ((p_req_write_multiple_reg_t)pt_mbserial_queue_elmnt->pu8_input_request)->u8_num_of_bytes;
    for (u32_idx2 = 0; u32_idx2 < (((p_req_write_multiple_reg_t)pt_mbserial_queue_elmnt->pu8_input_request)->u8_num_of_bytes / 2); u32_idx2++)
    {
      pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx++] =
        GET_MSB(((p_req_write_multiple_reg_t)pt_mbserial_queue_elmnt->pu8_input_request)->aru16_data[u32_idx2]);
      pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx++] =
        GET_LSB(((p_req_write_multiple_reg_t)pt_mbserial_queue_elmnt->pu8_input_request)->aru16_data[u32_idx2]);
    }
    pt_mbserial_queue_elmnt->u32_num_of_bytes = SERIAL_FUNC_CODE_WRITE_PKT_LEN +
      ((p_req_write_multiple_reg_t)pt_mbserial_queue_elmnt->pu8_input_request)->u8_num_of_bytes;

    break;
  case FUNC_CODE_READ_WRITE_MULTIPLE_REG:
    pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx++]      =
      ((p_req_read_write_multiple_reg_t)pt_mbserial_queue_elmnt->pu8_input_request)->u8_slave_id;
    pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx++]      = FUNC_CODE_READ_WRITE_MULTIPLE_REG;
    pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx++]      =
      GET_MSB(((p_req_read_write_multiple_reg_t)pt_mbserial_queue_elmnt->pu8_input_request)->u16_read_start_addr);
    pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx++]      =
      GET_LSB(((p_req_read_write_multiple_reg_t)pt_mbserial_queue_elmnt->pu8_input_request)->u16_read_start_addr);
    pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx++]      =
      GET_MSB(((p_req_read_write_multiple_reg_t)pt_mbserial_queue_elmnt->pu8_input_request)->u16_num_to_read);
    pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx++]      =
      GET_LSB(((p_req_read_write_multiple_reg_t)pt_mbserial_queue_elmnt->pu8_input_request)->u16_num_to_read);
    pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx++]      =
      GET_MSB(((p_req_read_write_multiple_reg_t)pt_mbserial_queue_elmnt->pu8_input_request)->u16_write_start_addr);
    pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx++]      =
      GET_LSB(((p_req_read_write_multiple_reg_t)pt_mbserial_queue_elmnt->pu8_input_request)->u16_write_start_addr);
    pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx++]      =
      GET_MSB(((p_req_read_write_multiple_reg_t)pt_mbserial_queue_elmnt->pu8_input_request)->u16_num_to_write);
    pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx++]      =
      GET_LSB(((p_req_read_write_multiple_reg_t)pt_mbserial_queue_elmnt->pu8_input_request)->u16_num_to_write);
    pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx++]      =
      ((p_req_read_write_multiple_reg_t)pt_mbserial_queue_elmnt->pu8_input_request)->u8_write_num_of_bytes;
    for (u32_idx2 = 0;
         u32_idx2 < (((p_req_read_write_multiple_reg_t)pt_mbserial_queue_elmnt->pu8_input_request)->u8_write_num_of_bytes / 2);
         u32_idx2++)
    {
      pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx++] =
        GET_MSB(((p_req_read_write_multiple_reg_t)pt_mbserial_queue_elmnt->pu8_input_request)->aru16_data[u32_idx2]);
      pt_mbserial_queue_elmnt->aru8_data_packet[u32_idx++] =
        GET_LSB(((p_req_read_write_multiple_reg_t)pt_mbserial_queue_elmnt->pu8_input_request)->aru16_data[u32_idx2]);
    }
    pt_mbserial_queue_elmnt->u32_num_of_bytes = SERIAL_FUNC_CODE_READ_WRITE_PKT_LEN +
      ((p_req_read_write_multiple_reg_t)pt_mbserial_queue_elmnt->pu8_input_request)->u8_write_num_of_bytes;

    break;
  default:
    break;
  }
}

/* End of File */
