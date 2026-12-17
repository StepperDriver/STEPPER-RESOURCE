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

#ifndef _USERPORTRTOS_H_
#define _USERPORTRTOS_H_

#include "FreeRTOS.h"
#include "event_groups.h"
#include "queue.h"

/*===============================================================================================================================*/
/* D E F I N E                                                                                                                   */
/*===============================================================================================================================*/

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


/*===============================================================================================================================*/
/* D E F I N E                                                                                                                   */
/*===============================================================================================================================*/
#define TASK_TABLE_END           (-1)       /*!< Task table end ID                      */
#define MAILBOX_TABLE_END        (-1)       /*!< Initialize table end mark              */
#define EVENTGROUP_TABLE_END     (-1)       /*!< Initialize event flag end mark              */

/*===============================================================================================================================*/
/* T Y P E D E F S                                                                                                               */
/*===============================================================================================================================*/

//-------------------------------------
// Task creation information packet
//-------------------------------------
typedef struct _task_table_param
{
    void *                                    pv_parameter;                /*!< Task extended information              */
    void *                                    pv_task_address;             /*!< Task start address                     */
    UBaseType_t                                t_initial_priority;          /*!< Task initial priority                  */
    configSTACK_DEPTH_TYPE                     t_stack_size;                /*!< Task stack size                        */
    TaskHandle_t                               pt_task_handle;              /*!< Task handler                           */
    uint8_t                                    u8_task_name[20];            /*!< Task name                              */
} task_table_param_t;


//-------------------------------------
// Static task table packet
//-------------------------------------
typedef struct _task_table
{
    int32_t                                    s32_task_id;                 /*!< Task ID                                */
    task_table_param_t                         t_task_table;                /*!< Task creation information packet       */
} task_table_t;

//-------------------------------------
// Mailbox creation infomation packet
//-------------------------------------
typedef struct _mailbox_table_param {
    QueueHandle_t                              pt_queue_handle;             /*!< Mailbox creation handle                                             */
    UBaseType_t                                t_queue_length;              /*!< The maximum number of items the mailbox can hold at any one time.   */
} mailbox_table_param_t;


//-------------------------------------
// Static mailbox table packet
//-------------------------------------
typedef struct _mailbox_table
{
    int32_t                                    s32_queue_id;                /*!< Mailbox ID                             */
    mailbox_table_param_t                      t_mailbox_param;             /*!< Mailbox creation information packet     */
}mailbox_table_t;

//-------------------------------------
// event group creation infomation packet
//-------------------------------------
typedef struct _eventgroup_table_param {
    EventGroupHandle_t                         pt_eventgroup_handle;            /*!< Event group creation handle */
} eventgroup_table_param_t;

//-------------------------------------
// Static event group table packet
//-------------------------------------
typedef struct _eventgroup_table
{
    int32_t                                    s32_eventgroup_id;                  /*!< Event flag ID       */
    eventgroup_table_param_t                   t_eventgroup_param;
}eventgroup_table_t;
/*============================================================================*/

/** @brief This function create the task
 *
 *  @param[in]          s32_task_id             Task id number to be started
 *  @param              pv_stacd                Task launch code
 *
 *  @retval             ERR_OK                  Success
 *  @retval             ERR_RTOS_INVALID_ID     Illegal ID number
 */
int32_t ph_rtos_create_task(int32_t s32_task_id,task_table_t *static_task_table);

/** @brief Terminate task
 *
 *  @param[in]          s32_task_id             Task id number to be terminated
 *
 *  @retval             ERR_OK                  Deleted task
 *  @retval             ERR_RTOS_INVALID_ID     Illegal ID number
 */
int32_t ph_rtos_terminate_task(int32_t s32_task_id,task_table_t *static_task_table);

/** @brief Terminate task
 *
 *  This function terminate task.
 *  Passing NULL will cause the calling task to be deleted.
 *
 */
void ph_rtos_exit_task(void);

/** @brief Sleep task with time out
 *
 *  @param[in]          s32_timeout             Time out time
 *
 *  @retval             ERR_OK                  Success
 *  @retval             ERR_RTOS_TIMEOUT        Polling failure or timeout
 */
int32_t ph_rtos_timeout_sleep_task(int32_t s32_timeout);

/** @brief Sleep task without timeout
 *
 *  @param              None
 *
 *  @retval             ERR_OK                  Success
 */
int32_t ph_rtos_sleep_task(void);

/** @brief Wake up task
 *
 *  @param              s32_task_id             Task ID number to wake up
 *
 *  @retval             ERR_OK                  Success
 *  @retval             ERR_RTOS_INVALID_ID     Illegal ID number
 */
int32_t ph_rtos_wakeup_task(int32_t s32_task_id,task_table_t *static_task_table);

/** @brief Create a queue for the mailbox table and add the queue handler to the mailbox table.
 *
 *  @param              u16_mailbox_id          Mailbox ID number
 *
 *  @retval             ERR_OK                  Create queue handler for the mailbox.
 *  @retval             ERR_MAILBOX
 *  @retval             ERR_RTOS_INVALID_ID     Illegal mailbox ID number
 *
 */
uint32_t ph_rtos_create_mailbox(uint16_t u16_mailbox_id,mailbox_table_t *static_mailbox_table);

/** @brief Send packet to the mailbox.
 *
 *  @param[in]          u16_mailbox_id          Mailbox ID number
 *  @param[in]          pt_req_received         Pointer to the structure containing request information.
 *
 *  @retval[out]        u32_return              Returns pdTRUE if the data was successfully sent.
 *                                              Returns err code if the data was failed sent.
 *
 */
uint32_t ph_rtos_send_packet_on_mailbox(uint16_t u16_mailbox_id, mailbox_table_t *static_mailbox_table,void * pt_request_received);

/** @brief Send packet to the mailbox from ISR.
 *
 *  @param[in]          u16_mailbox_id          Mailbox ID number
 *  @param[in]          pt_req_received         Pointer to the structure containing request information.
 *
 *  @retval[out]        u32_return              Returns pdTRUE if the data was successfully sent.
 *                                              Returns err code if the data was failed sent.
 *
 */
uint32_t ph_rtos_send_packet_on_mailbox_from_ISR(uint16_t u16_mailbox_id,mailbox_table_t *static_mailbox_table, void * pt_request_received);

/** @brief receive data from the mailbox.
 *
 *  @param[in]          u16_mailbox_id          Mailbox ID number
 *  @param[in]          pt_request_received     Pointer to the structure containing request information.
 *
 *  @retval[out]        u32_return              Returns pdTRUE if the data was successfully receive.
 *                                              Returns err code if the data was failed receive.
 *
 */
uint32_t ph_rtos_receive_packet_on_mailbox(uint16_t u16_mailbox_id, mailbox_table_t *static_mailbox_table,void * pt_request_received);

/** @brief Delete mailbox.
 *
 *  @param[in]          u16_mailbox_id          Mailbox ID number
 *
 *  @retval[out]        u32_return              Returns ERR_OK if delete the mailbox successfully.
 *                                              Returns err code if delete the mailbox failed.
 *
 */
uint32_t ph_rtos_delete_mailbox(uint16_t u16_mailbox_id,mailbox_table_t *static_mailbox_table);

/** @brief Create a event group for the event group table and add the queue handler to the mailbox table.
 *
 *  @param              s32_event_id            Event ID number
 *
 *  @retval             ERR_OK                  Create event group handler for the event group.
 *  @retval             ERR_RTOS_ABORTED
 *  @retval             ERR_RTOS_INVALID_ID     Illegal event ID number
 *
 */
int32_t ph_rtos_create_eventgroup(int32_t s32_event_id,eventgroup_table_t *static_eventgroup_table);

/** @brief Set bits (flags) within an RTOS event group.
 *
 *  @param              s32_event_id            Event ID number
 *  @param              u32_uxBitstoSet         A bitwise value that indicates the bit or bits to set in the event group.
 *
 *  @retval             ERR_OK                  Create event group handler for the event group.
 *  @retval             ERR_RTOS_INVALID_ID     Illegal event ID number
 *
 */
uint32_t ph_rtos_set_eventgroup(int32_t s32_event_id,eventgroup_table_t *static_eventgroup_table,uint32_t uxBitsToSet);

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
uint32_t ph_rtos_set_eventgroup_from_ISR(int32_t s32_event_id,eventgroup_table_t *static_eventgroup_table,uint32_t u32_uxBitsToSet);

/** @brief Clear bits (flags) within an RTOS event group.
 *
 *  @param              s32_event_id            Event ID number
 *  @param              u32_uxBitstoClear       The event group in which the bits are to be cleared.
 *
 *  @return             The value of the event group before the specified bits were cleared.
 *
 */
uint32_t ph_rtos_clear_eventgroup(int32_t s32_event_id, eventgroup_table_t *static_eventgroup_table,uint32_t uxBitsToClear);

/** @brief Read bits within an RTOS event group, optionally entering the Blocked state to wait for a bit or group of bits to become set.
 *
 *  @param              s32_event_id            Event ID number
 *  @param              u32_uxBitsToWaitFor     A bitwise value that indicates the bit or bits to set in the event group.
 *
 *  @return             The value of the event group at the time either the event bits being waited for became set, or the block time expired.
 *
 */
uint32_t ph_rtos_wait_eventgroup(int32_t s32_event_id, eventgroup_table_t *static_eventgroup_table,uint32_t uxBitsToWaitFor);

/** @brief Read bits within an RTOS event group, optionally entering the Blocked state with a timeout to wait for a bit or group of bits to become set.
 *
 *  @param              s32_event_id            Event ID number
 *  @param              u32_uxBitsToWaitFor     A bitwise value that indicates the bit or bits to set in the event group.
 *  @param              u32_timeout             Time out time
 *
 *  @return             The value of the event group at the time either the event bits being waited for became set, or the block time expired.
 *
 */
uint32_t ph_rtos_wait_eventgroup_with_timeout(int32_t s32_event_id, eventgroup_table_t *static_eventgroup_table,uint32_t uxBitsToWaitFor,uint32_t timeout);

/** @brief Delete a event group handler for the event group table.
 *
 *  @param              s32_event_id            Event ID number
 *
 *  @retval             ERR_OK                  Delete event group handler for the event group.
 *
 */
uint32_t ph_rtos_delete_eventgroup(int32_t s32_event_id,eventgroup_table_t *static_eventgroup_table);


void ph_rtos_sleepms(int32_t ms);

#endif /* _MODBUSPORTRTOS_H_ */
