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
#include <modbusSerial.h>
#include <modbusSerialInternal.h>
#include <modbusPortSerial.h>
#include <modbusPortRtos.h>
#include "modbusTypedef.h"
#include <modbus_timer.h>

/*===============================================================================================================================*/
/* G L O B A L  V A R I A B L E S                                                                                                */
/*===============================================================================================================================*/

/*===============================================================================================================================*/
/* S T A T I C  V A R I A B L E S                                                                                                */
/*===============================================================================================================================*/

/*****************************************************************************
 Private global variables and functions
 ******************************************************************************/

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
void_t Modbus_serial_task(void_t)
{
    uint32_t u32_status = ERR_OK;
    p_mbserial_mlbx_elmnt_t pt_mbserial_mlbx_elment;
    p_mbserial_queue_elmnt_t pt_mb_queue_element;
    uint32_t u32_timeout = MICRO_TO_MILLI(INTER_FRAME_TIMEOUT_US);
    uint8_t u8_retry_count;
    uint32_t ptn;

    for (;;)
    {
        /** Entry point for all messages in either direction */
        u32_status = Modbus_rtos_receive_packet_on_mailbox(MODBUS_MAILBOX_ID_SERIAL_RECEIVE, &pt_mbserial_mlbx_elment);
        if (ERR_OK == u32_status)
        {
            switch (pt_mbserial_mlbx_elment->u32_mailbox_elmnt_type)
            {
                case HDL_MASTER_REQ:

                    /** Hold the queue element until the response is received */
                    pt_mb_queue_element = (p_mbserial_queue_elmnt_t) (pt_mbserial_mlbx_elment->pu8_mailbox_elmnt);

                    Modbus_serial_frame_pkt (gu8_mb_snd_pkt, &gu32_snd_pkt_len, pt_mb_queue_element);

                    Modbus_serial_send_pkt (gu8_mb_snd_pkt, gu32_snd_pkt_len);

                    if (BROADCAST_MODE == (pt_mb_queue_element->u8_cmd_mode))
                    {
                        /** The next frame can be transmitted only after the turn around delay */
                        u32_timeout = MICRO_TO_MILLI(TURNAROUND_DELAY);

                        while(ERR_TIME_OUT != Modbus_rtos_wait_eventgroup_with_timeout(MODBUS_EVENTGROUP_ID_SERIAL_RESPONSE, RECV_FLG,u32_timeout));

                    }
                    else
                    {
                        START_ACCEPTING_SERIAL_DATA();

                        u8_retry_count = RETRY_COUNT;

                        /** Wait until the response timeout */
                        u32_timeout = MICRO_TO_MILLI(RESPONSE_TIME_OUT);

                        do
                        {
                            ptn = Modbus_rtos_wait_eventgroup_with_timeout(MODBUS_EVENTGROUP_ID_SERIAL_RESPONSE,RESP_READY,u32_timeout);
                            if(ptn > 0)
                            {
                                u32_status = ERR_OK;
                            }
                            else
                            {
                                u32_status = ERR_TIME_OUT;
                            }
                            if (ERR_OK == u32_status)
                            {
                                Modbus_rtos_clear_eventgroup(MODBUS_EVENTGROUP_ID_SERIAL_RESPONSE, (ptn & (~RESP_READY)));

                                u32_status = Modbus_serial_parse_pkt (gu8_mb_rcv_pkt, &gu32_recv_pkt_len,
                                                                      pt_mbserial_mlbx_elment->pu8_mailbox_elmnt);
                                break;
                            }
                            else if (ERR_TIME_OUT == (int32_t) (u32_status))
                            {
                                Modbus_serial_send_pkt (gu8_mb_snd_pkt, gu32_snd_pkt_len);

                                START_ACCEPTING_SERIAL_DATA();

                                u32_status = ERR_TIME_OUT;
                            }
                        }
                        while (--u8_retry_count);
                    }

                    START_IGNORING_SERIAL_DATA();

                    /** Note that the response is passed as parameter to the callback function */
                    pt_mb_queue_element->fpt_callback_notify (u32_status);

                    /** Release all the resources */
                    if ((NULL == pt_mbserial_mlbx_elment->pu8_mailbox_elmnt) || (NULL == pt_mbserial_mlbx_elment))
                    {
                        DEBUG_PRINT("\nMemory already freed\n");
                    }
                    else
                    {
                        free (pt_mbserial_mlbx_elment->pu8_mailbox_elmnt);
                    }

                    break;

                case HDL_SLAVE_REQ:

                    u32_status = Modbus_serial_parse_pkt (gu8_mb_rcv_pkt, &gu32_recv_pkt_len,
                                                          pt_mbserial_mlbx_elment->pu8_mailbox_elmnt);

                    /** Hold the queue element until the response is received */
                    pt_mb_queue_element = (p_mbserial_queue_elmnt_t) (pt_mbserial_mlbx_elment->pu8_mailbox_elmnt);

                    if (ERR_OK == u32_status)
                    {
                        Modbus_serial_frame_pkt (gu8_mb_snd_pkt, &gu32_snd_pkt_len,
                                                 pt_mbserial_mlbx_elment->pu8_mailbox_elmnt);
                        Modbus_serial_send_pkt (gu8_mb_snd_pkt, gu32_snd_pkt_len);
                    }

                    START_ACCEPTING_SERIAL_DATA();

                break;
            }
        }
    }
}

/* End of File */

