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
#include <modbusSerialInternal.h>
#include <modbusPortSerial.h>
#include <modbusPortRtos.h>
#include <modbus_timer.h>
#include <modbus_uart.h>

/*===============================================================================================================================*/
/* G L O B A L  V A R I A B L E S                                                                                                */
/*===============================================================================================================================*/
/**
 * Array to store received packet
 */
uint8_t gu8_mb_rcv_pkt[MAX_RECV_DATA_SIZE];

/**
 * Variable to store received length
 */
uint32_t gu32_recv_pkt_len;

/**
 * Array to store send packet
 */
uint8_t gu8_mb_snd_pkt[MAX_SND_DATA_SIZE];

/**
 * Variable to store send length
 */
uint32_t gu32_snd_pkt_len;

/**
 * Variable to discard data received after inter character delay
 */
uint8_t gu8_discard_data;

uint8_t gu8_read_char;

/*===============================================================================================================================*/
/* S T A T I C  V A R I A B L E S                                                                                                */
/*===============================================================================================================================*/

/**
 * Variable to store timer state
 */
static TIMER_STATE se_timer_state = INTER_CHAR_DELAY;

/**
 *
 */
static uint32_t su32_uart_recv_count = 0;

/**
 * Variable to specify validity of packet
 */
static uint8_t su8_frame_ok = 1;

/**
 * Variable to indicate end of ascii packet
 */
static uint8_t su8_end_of_ascii_frame = 0;

/**
 * Structure variable of serial mailbox element
 */
static mbserial_mlbx_elmnt_t mbserial_mlbx_elmnt;

/**
 * Structure variable of serial queue element
 */
static mbserial_queue_elmnt_t mbserial_queue_elmnt;


/*===============================================================================================================================*/
/* P R O G R A M                                                                                                                 */
/*===============================================================================================================================*/

/** @brief Modbus timer Interrupt Handler
 *
 *  This function handles timer ISR
 *
 *  @retval none
 *
 */
void Modbus_timer_handler(void)
{
    uint32_t u32_delay_diff;
    Modbus_timer_stop ();

    if (INTER_CHAR_DELAY == se_timer_state) /** t1.5 */
    {
        if ((MODBUS_ASCII_MASTER_MODE == MB_SERIAL_STACK_MODE) || (MODBUS_ASCII_SLAVE_MODE == MB_SERIAL_STACK_MODE))
        {
            /* Clear the received packet length so that the packet is discarded */
            su32_uart_recv_count = 0;
            su8_end_of_ascii_frame = 0;
        }
        else
        {
            se_timer_state = INTER_FRAME_DELAY;

            u32_delay_diff = INTER_FRAME_TIMEOUT_US - INTER_CHAR_TIMEOUT_US;
            Modbus_timer_update (u32_delay_diff);
            Modbus_timer_start ();
        }
    }
    else /** t3.5 */
    {
        se_timer_state = INTER_CHAR_DELAY;

        gu32_recv_pkt_len = su32_uart_recv_count;
        su32_uart_recv_count = 0;

        if ((1 == su8_frame_ok) && (IS_DATA_TO_BE_ACCEPTED()))
        {
            if (MODBUS_RTU_MASTER_MODE == MB_SERIAL_STACK_MODE)
            {
                START_IGNORING_SERIAL_DATA();
                Modbus_rtos_set_eventgroup (MODBUS_EVENTGROUP_ID_SERIAL_RESPONSE, RESP_READY);
            }
            else if (MODBUS_RTU_SLAVE_MODE == MB_SERIAL_STACK_MODE)
            {
                START_IGNORING_SERIAL_DATA();
                mbserial_mlbx_elmnt.u32_mailbox_elmnt_type = HDL_SLAVE_REQ;
                mbserial_mlbx_elmnt.pu8_mailbox_elmnt = (void*) (&mbserial_queue_elmnt);

                if (ERR_OK != Modbus_rtos_send_packet_on_mailbox (MODBUS_MAILBOX_ID_SERIAL_RECEIVE, &mbserial_mlbx_elmnt))
                {
                    /** Log error */
                    DEBUG_PRINT("\nSend mailbox failed\n");
                }
                else
                {
                    START_ACCEPTING_SERIAL_DATA();
                }
            }
            else
            {
                /** Oops!! the code should not reach here */
            }
        }
        else
        {
            su8_frame_ok = 1;
        }
    }
}

/** @brief MODBUS serial receive task
 *
 *  This task is used for receiving character from UART. Depending on the mode the corresponding function is invoked
 *
 *  @retval none
 */
void Modbus_serial_recv_task(void)
{
    uint8_t u8_read_char;
    uint32_t u32_ptn;

    for (;;)
    {
        u32_ptn = Modbus_rtos_wait_eventgroup (MODBUS_EVENTGROUP_ID_SERIAL, RECV_FLG | TIMER_FLG | UART_STS_FLG);
        if (u32_ptn > 0)
        {
            if (RECV_FLG & u32_ptn)
            {

                Modbus_rtos_clear_eventgroup (MODBUS_EVENTGROUP_ID_SERIAL, RECV_FLG);
                /** Read the data received character by character from UART receive buffer */

                if (ERR_OK == Modbus_uart_read (&u8_read_char))
                {
                    if ((MODBUS_ASCII_MASTER_MODE == MB_SERIAL_STACK_MODE)
                            || (MODBUS_ASCII_SLAVE_MODE == MB_SERIAL_STACK_MODE))
                    {
                        /** MODBUS_ASCII_MASTER | MODBUS_ASCII_SLAVE */
                        Modbus_ascii_recv_char (u8_read_char);
                    }
                    else if ((MODBUS_RTU_SLAVE_MODE == MB_SERIAL_STACK_MODE)
                            || (MODBUS_RTU_MASTER_MODE == MB_SERIAL_STACK_MODE))
                    {
                        /** MODBUS_RTU_MASTER | MODBUS_RTU_SLAVE */
                        Modbus_rtu_recv_char (u8_read_char);
                    }
                    else
                    {
                        /** Oops!! Should not reach here*/
                    }

                }
                else
                {

                }


            }
            if (TIMER_FLG & u32_ptn)
            {
                Modbus_rtos_clear_eventgroup (MODBUS_EVENTGROUP_ID_SERIAL, TIMER_FLG);
                Modbus_timer_handler ();
            }
            if (UART_STS_FLG & u32_ptn)
            {
                Modbus_rtos_clear_eventgroup (MODBUS_EVENTGROUP_ID_SERIAL, UART_STS_FLG);
                Modbus_rtos_clear_eventgroup (MODBUS_EVENTGROUP_ID_SERIAL, RECV_FLG);
                Modbus_uart_handler ();
            }
        }
        else
        {
            /** nothing to do; wait for next event */
        }
}
}

/** @brief MODBUS ASCII receive character
 *
 *  This function is invoked if the stack mode is ASCII master or slave when a character is received
 *
 *  @param u8_read_char received character
 *
 *  @retval none
 */
void_t Modbus_ascii_recv_char(uint8_t u8_read_char)
{
    Modbus_timer_stop ();
    se_timer_state = INTER_CHAR_DELAY;

    Modbus_timer_update (INTER_CHAR_TIMEOUT_US);
    Modbus_timer_start ();
    if (IS_DATA_TO_BE_ACCEPTED())
    {
        if ((1 == su8_end_of_ascii_frame) && (su32_uart_recv_count > 0) && (ASCII_END_CHAR_LF == u8_read_char))
        {
            Modbus_timer_stop ();
            su8_end_of_ascii_frame = 0;

            gu32_recv_pkt_len = su32_uart_recv_count;
            su32_uart_recv_count = 0;

            if (MODBUS_ASCII_MASTER_MODE == MB_SERIAL_STACK_MODE)
            {
                START_IGNORING_SERIAL_DATA();
                Modbus_rtos_set_eventgroup (MODBUS_EVENTGROUP_ID_SERIAL_RESPONSE, RESP_READY);
            }
            else if (MODBUS_ASCII_SLAVE_MODE == MB_SERIAL_STACK_MODE)
            {
                START_IGNORING_SERIAL_DATA();
                mbserial_mlbx_elmnt.u32_mailbox_elmnt_type = HDL_SLAVE_REQ;
                mbserial_mlbx_elmnt.pu8_mailbox_elmnt = (void*) (&mbserial_queue_elmnt);

                if (ERR_OK != Modbus_rtos_send_packet_on_mailbox (MODBUS_MAILBOX_ID_SERIAL_RECEIVE, &mbserial_mlbx_elmnt))
                {
                    START_ACCEPTING_SERIAL_DATA();
                    DEBUG_PRINT("\nSend mailbox failed\n");
                    /** Log error */

                }
            }
            else
            {
                /** Oops!! the code should not reach here */
            }
        }
        else if (ASCII_START_CHAR == u8_read_char)
        {
            su32_uart_recv_count = 0;
            su8_end_of_ascii_frame = 0;
        }
        else if (su32_uart_recv_count > (MAX_ASCII_PACKET_LEN - 1))
        {
            /** This is the maximum length that can be processed. Do nothing here.
             The packet will either timeout or will be restarted on receving a : */
        }
        else if (ASCII_END_CHAR_CR == u8_read_char)
        {
            su8_end_of_ascii_frame = 1;
        }
        else
        {
            gu8_mb_rcv_pkt[su32_uart_recv_count++] = u8_read_char;
        }
    }
}

/** @brief MODBUS RTU request receive state machine
 *
 *  This function is invoked when a character is received in MODBUS RTU mode (master & slave)
 *
 *  @param u8_recv_char received character
 *
 *  @retval none
 */
void_t Modbus_rtu_recv_char(uint8_t u8_recv_char)
{
    Modbus_timer_stop ();
    if ((INTER_FRAME_DELAY == se_timer_state) || (su32_uart_recv_count > (MAX_RTU_PACKET_LEN - 1)))
    {
        su8_frame_ok = 0;
    }

    se_timer_state = INTER_CHAR_DELAY;

    Modbus_timer_update (INTER_CHAR_TIMEOUT_US);
    Modbus_timer_start ();

    if ((IS_DATA_TO_BE_ACCEPTED()) && (1 == su8_frame_ok))
    {
        gu8_mb_rcv_pkt[su32_uart_recv_count++] = u8_recv_char;
    }


}
/* End of File */
