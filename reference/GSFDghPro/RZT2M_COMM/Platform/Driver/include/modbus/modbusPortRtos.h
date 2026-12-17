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

#ifndef _MODBUSPORTRTOS_H_
#define _MODBUSPORTRTOS_H_

/*===============================================================================================================================*/
/* D E F I N E                                                                                                                   */
/*===============================================================================================================================*/



#define MODBUS_MAILBOX_ID_SERIAL_RECEIVE  (7)        /*!< Modbus SERIAL communication mailbox ID    */
#define MODBUS_MAILBOX_ID_TCP_RECEIVE     (8)        /*!< Modbus TCP communication mailbox ID    */

#define MODBUS_SERIAL_MAILBOX_RECEIVE_MAX_ELEMENTS (8)        /*!< Modbus serial communication mailbox receive max elements */

/**
 * Modbus event group
 */
#define MODBUS_EVENTGROUP_ID_SERIAL              7
#define MODBUS_EVENTGROUP_ID_RESPONSE_READY      8
#define MODBUS_EVENTGROUP_ID_SERIAL_RESPONSE     9

/**
* Service Call Opetational Mode
*/
#define TWF_ANDW    0x00                /*!< AND waiting condition for an eventflag                     */
#define TWF_ORW     0x01                /*!< OR  waiting condition for an eventflag                     */

/**
 * For setting and clearing event flags
 */
#define RESP_READY           (1<<0)
#define RECV_FLG             (1<<1)
#define TIMER_FLG            (1<<2)
#define UART_STS_FLG         (1<<3)
#define ALL_EVENT_FLG     (RESP_READY | RECV_FLG | TIMER_FLG | UART_STS_FLG)

/*===============================================================================================================================*/
/* T Y P E D E F S                                                                                                               */
/*===============================================================================================================================*/
typedef void            (*cb_func)(void);    /*!< Processing unit start address (pointer to a function) */

/*===============================================================================================================================*/
/* P R O T O T Y P E S                                                                                                           */
/*===============================================================================================================================*/

/** @brief This function create the task
 *
 *  @param[in]          s32_task_id             Task id number to be started
 *  @param              pv_stacd                Task launch code
 *
 *  @retval             ERR_OK                  Success
 *  @retval             ERR_RTOS_INVALID_ID     Illegal ID number
 */
int32_t Modbus_rtos_create_task(int32_t s32_task_id);

/** @brief Terminate task
 *
 *  @param[in]          s32_task_id             Task id number to be terminated
 *
 *  @retval             ERR_OK                  Deleted task
 *  @retval             ERR_RTOS_INVALID_ID     Illegal ID number
 */
int32_t Modbus_rtos_terminate_task(int32_t s32_task_id);

/** @brief Terminate task
 *
 *  This function terminate task.
 *  Passing NULL will cause the calling task to be deleted.
 *
 */
void Modbus_rtos_exit_task(void);

/** @brief Sleep task with time out
 *
 *  @param[in]          s32_timeout             Time out time
 *
 *  @retval             ERR_OK                  Success
 *  @retval             ERR_RTOS_TIMEOUT        Polling failure or timeout
 */
int32_t Modbus_rtos_timeout_sleep_task(int32_t s32_timeout);

/** @brief Sleep task without timeout
 *
 *  @param              None
 *
 *  @retval             ERR_OK                  Success
 */
int32_t Modbus_rtos_sleep_task(void);

/** @brief Wake up task
 *
 *  @param              s32_task_id             Task ID number to wake up
 *
 *  @retval             ERR_OK                  Success
 *  @retval             ERR_RTOS_INVALID_ID     Illegal ID number
 */
int32_t Modbus_rtos_wakeup_task(int32_t s32_task_id);

/** @brief Create a queue for the mailbox table and add the queue handler to the mailbox table.
 *
 *  @param              u16_mailbox_id          Mailbox ID number
 *
 *  @retval             ERR_OK                  Create queue handler for the mailbox.
 *  @retval             ERR_MAILBOX
 *  @retval             ERR_RTOS_INVALID_ID     Illegal mailbox ID number
 *
 */
uint32_t Modbus_rtos_create_mailbox(uint16_t u16_mailbox_id);

/** @brief Send packet to the mailbox.
 *
 *  @param[in]          u16_mailbox_id          Mailbox ID number
 *  @param[in]          pt_req_received         Pointer to the structure containing request information.
 *
 *  @retval[out]        u32_return              Returns pdTRUE if the data was successfully sent.
 *                                              Returns err code if the data was failed sent.
 *
 */
uint32_t Modbus_rtos_send_packet_on_mailbox(uint16_t u16_mailbox_id, void * pt_request_received);

/** @brief Send packet to the mailbox from ISR.
 *
 *  @param[in]          u16_mailbox_id          Mailbox ID number
 *  @param[in]          pt_req_received         Pointer to the structure containing request information.
 *
 *  @retval[out]        u32_return              Returns pdTRUE if the data was successfully sent.
 *                                              Returns err code if the data was failed sent.
 *
 */
uint32_t Modbus_rtos_send_packet_on_mailbox_from_ISR(uint16_t u16_mailbox_id, void * pt_request_received);

/** @brief receive data from the mailbox.
 *
 *  @param[in]          u16_mailbox_id          Mailbox ID number
 *  @param[in]          pt_request_received     Pointer to the structure containing request information.
 *
 *  @retval[out]        u32_return              Returns pdTRUE if the data was successfully receive.
 *                                              Returns err code if the data was failed receive.
 *
 */
uint32_t Modbus_rtos_receive_packet_on_mailbox(uint16_t u16_mailbox_id, void * pt_request_received);

/** @brief Delete mailbox.
 *
 *  @param[in]          u16_mailbox_id          Mailbox ID number
 *
 *  @retval[out]        u32_return              Returns ERR_OK if delete the mailbox successfully.
 *                                              Returns err code if delete the mailbox failed.
 *
 */
uint32_t Modbus_rtos_delete_mailbox(uint16_t u16_mailbox_id);

/** @brief Create a event group for the event group table and add the queue handler to the mailbox table.
 *
 *  @param              s32_event_id            Event ID number
 *
 *  @retval             ERR_OK                  Create event group handler for the event group.
 *  @retval             ERR_RTOS_ABORTED
 *  @retval             ERR_RTOS_INVALID_ID     Illegal event ID number
 *
 */
int32_t Modbus_rtos_create_eventgroup(int32_t s32_event_id);

/** @brief Set bits (flags) within an RTOS event group.
 *
 *  @param              s32_event_id            Event ID number
 *  @param              u32_uxBitstoSet         A bitwise value that indicates the bit or bits to set in the event group.
 *
 *  @retval             ERR_OK                  Create event group handler for the event group.
 *  @retval             ERR_RTOS_INVALID_ID     Illegal event ID number
 *
 */
uint32_t Modbus_rtos_set_eventgroup(int32_t s32_event_id,uint32_t uxBitsToSet);

/** @brief Set bits (flags) within an RTOS event group. Can be called from interrupt service routine(ISR).
 *
 *  @param              s32_event_id            Event ID number
 *  @param              u32_uxBitstoSet         A bitwise value that indicates the bit or bits to set in the event group.
 *
 *  @retval             ERR_OK                  Create event group handler for the event group.
 *  @retval             ERR_RTOS_ABORTED
 *  @retval             ERR_RTOS_INVALID_ID     Illegal event ID number
 *
 */
uint32_t Modbus_rtos_set_eventgroup_from_ISR(int32_t s32_event_id,uint32_t u32_uxBitsToSet);

/** @brief Clear bits (flags) within an RTOS event group.
 *
 *  @param              s32_event_id            Event ID number
 *  @param              u32_uxBitstoClear       The event group in which the bits are to be cleared.
 *
 *  @return             The value of the event group before the specified bits were cleared.
 *
 */
uint32_t Modbus_rtos_clear_eventgroup(int32_t s32_event_id, uint32_t uxBitsToClear);

/** @brief Read bits within an RTOS event group, optionally entering the Blocked state to wait for a bit or group of bits to become set.
 *
 *  @param              s32_event_id            Event ID number
 *  @param              u32_uxBitsToWaitFor     A bitwise value that indicates the bit or bits to set in the event group.
 *
 *  @return             The value of the event group at the time either the event bits being waited for became set, or the block time expired.
 *
 */
uint32_t Modbus_rtos_wait_eventgroup(int32_t s32_event_id, uint32_t uxBitsToWaitFor);

/** @brief Read bits within an RTOS event group, optionally entering the Blocked state with a timeout to wait for a bit or group of bits to become set.
 *
 *  @param              s32_event_id            Event ID number
 *  @param              u32_uxBitsToWaitFor     A bitwise value that indicates the bit or bits to set in the event group.
 *  @param              u32_timeout             Time out time
 *
 *  @return             The value of the event group at the time either the event bits being waited for became set, or the block time expired.
 *
 */
uint32_t Modbus_rtos_wait_eventgroup_with_timeout(int32_t s32_event_id, uint32_t uxBitsToWaitFor,uint32_t timeout);

/** @brief Delete a event group handler for the event group table.
 *
 *  @param              s32_event_id            Event ID number
 *
 *  @retval             ERR_OK                  Delete event group handler for the event group.
 *
 */
uint32_t Modbus_rtos_delete_eventgroup(int32_t s32_event_id);

#endif /* _MODBUSPORTRTOS_H_ */
