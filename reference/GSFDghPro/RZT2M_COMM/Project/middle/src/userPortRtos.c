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
#include "d_bsp_api.h"
#include <userPortRtos.h>
//#include <serial/modbusSerial.h>


/*============================================================================*/
/* S T A T I C   F U N C T I O N   P R O T O T Y P E                          */
/*============================================================================*/
static int32_t ph_rtos_check_task_table_index(int32_t s32_task_id,task_table_t *static_task_table);
static int32_t ph_rtos_check_mailbox_table_index(uint16_t u16_mailbox_id,mailbox_table_t *static_mailbox_table);
static void * ph_rtos_get_mailbox_handle_from_table(uint16_t u16_mailbox_id,mailbox_table_t *static_mailbox_table);
static int32_t ph_rtos_check_eventgroup_table_index(int32_t s32_event_id,eventgroup_table_t *static_eventgroup_table);
static void * ph_rtos_get_eventgroup_handle_from_table(int32_t s32_event_id,eventgroup_table_t *static_eventgroup_table);
/*============================================================================*/
/* P R O G R A M                                                              */
/*============================================================================*/
/** @brief This function create the task
 *
 *  @param[in]          s32_task_id   			Task id number to be started
 *  @param              pv_stacd   				Task launch code
 *
 *  @retval             DRIVER_SUCCESS    				Success
 *  @retval             RTOS_ERR_INVALID_ID    	Illegal ID number
 */
int32_t ph_rtos_create_task(int32_t s32_task_id,task_table_t *static_task_table)
{
    /** The result of xTaskCreate()  */
    BaseType_t t_return;

    /** Arguments of xTaskCreate() */
    TaskHandle_t t_task_handle = NULL;

    /** static_task_table array subscript */
    int32_t s32_index = 0;

    /** Find the static_task_table ID that matches s32_task_id */
    s32_index = ph_rtos_check_task_table_index(s32_task_id,static_task_table);

    /** Check if the task_id is static_task_table.id matched. */
    if (TASK_TABLE_END != static_task_table[s32_index].s32_task_id)
    {
        t_return = xTaskCreate ((TaskFunction_t )static_task_table[s32_index].t_task_table.pv_task_address,
                                 (char*) static_task_table[s32_index].t_task_table.u8_task_name,
                                 static_task_table[s32_index].t_task_table.t_stack_size,
                                 static_task_table[s32_index].t_task_table.pv_parameter,
                                 static_task_table[s32_index].t_task_table.t_initial_priority,
                                 &t_task_handle);

        /** Add task handler to static_task_table */
        static_task_table[s32_index].t_task_table.pt_task_handle = t_task_handle;

        /** Check if the task is created. */
        if (t_return == pdPASS)
        {
            t_return = DRIVER_SUCCESS;
        }
        else
        {
        	t_return = RTOS_ERR_ABORTED;
        }
    }
    else
    {
        t_return = RTOS_ERR_INVALID_ID;
    }
    /** Returns whether the task has been generated. */
    return (int32_t) t_return;
}

/** @brief Terminate task
 *
 *  @param[in]          s32_task_id   			Task id number to be terminated
 *
 *  @retval             DRIVER_SUCCESS    				Deleted task
 *  @retval             RTOS_ERR_INVALID_ID    	Illegal ID number
 */
int32_t ph_rtos_terminate_task(int32_t s32_task_id,task_table_t *static_task_table)
{
    /** static_task_table array subscript */
    int32_t s32_index = 0;

    BaseType_t t_return;

    /** Find the static_task_table ID that matches task_id */
    s32_index = ph_rtos_check_task_table_index(s32_task_id,static_task_table);
    /** Check if the task_id is static_task_table.id matched. */
    if (TASK_TABLE_END != static_task_table[s32_index].s32_task_id)
    {
    	/** Delete the task static_task_table that matches task_id */
        vTaskDelete (static_task_table[s32_index].t_task_table.pt_task_handle);
        t_return = DRIVER_SUCCESS;
    }
    else
    {
        t_return = RTOS_ERR_INVALID_ID;
    }

    /** Returns whether the task has been deleted. */
    return t_return;
}

/** @brief Terminate task
 *
 *  This function terminate task.
 *  Passing NULL will cause the calling task to be deleted.
 *
 */
void ph_rtos_exit_task(void)
{
    vTaskDelete (NULL);
}

/** @brief Sleep task with time out
 *
 *  @param[in]          s32_timeout    			Time out time
 *
 *  @retval             DRIVER_SUCCESS     				Success
 *  @retval             ERR_RTOS_TIMEOUT  		Polling failure or timeout
 */
int32_t ph_rtos_timeout_sleep_task(int32_t s32_timeout)
{
    uint32_t u32_return;
    TickType_t t_ticks_to_wait;

    /** Convert timeout time to tick time. */
    t_ticks_to_wait = (TickType_t) (s32_timeout * configTICK_RATE_HZ / 1000);

    u32_return = ulTaskNotifyTake(pdTRUE, t_ticks_to_wait);
    if (u32_return != 0)
    {
        return DRIVER_SUCCESS;
    }
    return RTOS_ERR_TIMEOUT;
}

/** @brief Sleep task without timeout
 *
 *  @param              None
 *
 *  @retval             DRIVER_SUCCESS        			Success
 */
int32_t ph_rtos_sleep_task(void)
{
    uint32_t u32_return;
    u32_return = ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
    if (u32_return != 0)
    {
        /** This section can not be reached */
    }
    return DRIVER_SUCCESS;
}

/** @brief Wake up task
 *
 *  @param              s32_task_id       		Task ID number to wake up
 *
 *  @retval             DRIVER_SUCCESS        			Success
 *  @retval             RTOS_ERR_INVALID_ID     Illegal ID number
 */
int32_t ph_rtos_wakeup_task(int32_t s32_task_id,task_table_t *static_task_table)
{
    /** static_task_table array subscript */
    int32_t s32_index = 0;

    for (s32_index = 0; TASK_TABLE_END != static_task_table[s32_index].s32_task_id; s32_index++)
    {
        if (s32_task_id == static_task_table[s32_index].s32_task_id)
        {
            /** Wake up the task specified by task_handle */
            xTaskNotifyGive(static_task_table[s32_index].t_task_table.pt_task_handle);
            return DRIVER_SUCCESS;
        }
    }
    /** Failed to find the specified task ID in task table. */
    return RTOS_ERR_INVALID_ID;
}

/** @brief Check task table index matches the task id.
 *
 *  @param              s32_task_id       		Task ID number
 *
 *  @retval             s_32_index     			If s32_task_id matches static_task_tabl.id, the subscript of static_task_table is returned.
 *  											However, if there is no match, the TASK_TBL_END subscript is returned.
 *
 */
static int32_t ph_rtos_check_task_table_index(int32_t s32_task_id,task_table_t *static_task_table)
{
	int32_t s32_index;

	for (s32_index = 0; TASK_TABLE_END != static_task_table[s32_index].s32_task_id; s32_index++)
	{
		if (s32_task_id == static_task_table[s32_index].s32_task_id)
		{
			break;
		}
	}
	return s32_index;
}

/** @brief Create a queue for the mailbox table and add the queue handler to the mailbox table.
 *
 *  @param              u16_mailbox_id      	Mailbox ID number
 *
 *  @retval 			DRIVER_SUCCESS					Create queue handler for the mailbox.
 *  @retval				ERR_MAILBOX
 *  @retval				RTOS_ERR_INVALID_ID		Illegal mailbox ID number
 *
 */
uint32_t ph_rtos_create_mailbox(uint16_t u16_mailbox_id,mailbox_table_t *static_mailbox_table)
{
	int32_t s32_index;
	s32_index = ph_rtos_check_mailbox_table_index(u16_mailbox_id,static_mailbox_table);
	/** Generate queue handler for mailbox */
	if (MAILBOX_TABLE_END != static_mailbox_table[s32_index].s32_queue_id)
	{
		static_mailbox_table[s32_index].t_mailbox_param.pt_queue_handle = xQueueCreate(static_mailbox_table[s32_index].t_mailbox_param.t_queue_length, sizeof(void *));
		if (NULL == static_mailbox_table[s32_index].t_mailbox_param.pt_queue_handle)
		{
			return RTOS_ERR_ABORTED;
		}
	}
    else
    {
    	 /** Failed to find the specified mailbox ID in mailbox table. */
    	return RTOS_ERR_INVALID_ID;
    }
	return DRIVER_SUCCESS;
}

/** @brief Check mailbox table index matches the mailbox id.
 *
 *  @param              u16_mailbox_id      	Mailbox ID number
 *
 *  @retval             s_32_index      		If u16_mbx_id matches static_mailbox_tabl.id, the subscript of static_mailbox_table is returned.
 *  											However, if there is no match, the MAILBOX_TBL_END subscript is returned.
 *
 */
static int32_t ph_rtos_check_mailbox_table_index(uint16_t u16_mailbox_id,mailbox_table_t *static_mailbox_table)
{
	int32_t s32_index;
	for (s32_index = 0; MAILBOX_TABLE_END != static_mailbox_table[s32_index].s32_queue_id; s32_index++)
	{
		if (u16_mailbox_id == static_mailbox_table[s32_index].s32_queue_id)
		{
			break;
		}
	}
	return s32_index;
}

/** @brief Get queue handler of mailbox table.
 *
 *  @param              u16_mailbox_id      	Mailbox ID number
 *
 *  @retval             t_queue_handle  		If u16_mbx_id matches static_mailbox_tabl.id, the queue handler of static_mailbox_table is returned.
 *  											However, if there is no match, the queue handler is NULL.
 *
 */
static void * ph_rtos_get_mailbox_handle_from_table(uint16_t u16_mailbox_id,mailbox_table_t *static_mailbox_table)
{
	int32_t s32_index;
	QueueHandle_t t_queue_handle = NULL;

	s32_index = ph_rtos_check_mailbox_table_index(u16_mailbox_id,static_mailbox_table);
	if (u16_mailbox_id == static_mailbox_table[s32_index].s32_queue_id)
	{
		t_queue_handle = static_mailbox_table[s32_index].t_mailbox_param.pt_queue_handle;
	}
	return t_queue_handle;
}

/** @brief Send packet to the mailbox.
 *
 *  @param[in]          u16_mailbox_id      	Mailbox ID number
 *  @param[in] 			pt_req_received    		Pointer to the structure containing request information.
 *
 *  @retval[out]        u32_return    			Returns pdTRUE if the data was successfully sent.
 *  											Returns err code if the data was failed sent.
 *
 */
uint32_t ph_rtos_send_packet_on_mailbox(uint16_t u16_mailbox_id, mailbox_table_t *static_mailbox_table,void * pt_request_received)
{
	uint32_t u32_return;
	QueueHandle_t  t_queue_handle;
	t_queue_handle = ph_rtos_get_mailbox_handle_from_table(u16_mailbox_id,static_mailbox_table);
	if(t_queue_handle != NULL)
	{
		u32_return = (uint32_t)xQueueSend(t_queue_handle, (void* ) &pt_request_received, (TickType_t )0);
		if(u32_return == pdPASS)
		{
		    u32_return = DRIVER_SUCCESS;
		}
		else
		{
		    u32_return = RTOS_ERR_ABORTED;
		}
	}
	else
	{
		u32_return = RTOS_ERR_INVALID_ID;
	}
	return u32_return;
}

/** @brief Send packet to the mailbox from ISR.
 *
 *  @param[in]          u16_mailbox_id          Mailbox ID number
 *  @param[in]          pt_req_received         Pointer to the structure containing request information.
 *
 *  @retval[out]        u32_return              Returns pdTRUE if the data was successfully sent.
 *                                              Returns err code if the data was failed sent.
 *
 */
uint32_t ph_rtos_send_packet_on_mailbox_from_ISR(uint16_t u16_mailbox_id, mailbox_table_t *static_mailbox_table,void * pt_request_received)
{
    uint32_t u32_return;
    QueueHandle_t  t_queue_handle;
    t_queue_handle = ph_rtos_get_mailbox_handle_from_table(u16_mailbox_id,static_mailbox_table);
    if(t_queue_handle != NULL)
    {
        u32_return = (uint32_t)xQueueSendFromISR(t_queue_handle, (void* ) &pt_request_received, (TickType_t )0);
        if(u32_return == pdPASS)
        {
            u32_return = DRIVER_SUCCESS;
        }
        else
        {
            u32_return = RTOS_ERR_ABORTED;
        }
    }
    else
    {
        u32_return = RTOS_ERR_INVALID_ID;
    }
    return u32_return;
}

/** @brief receive data from the mailbox.
 *
 *  @param[in]          u16_mailbox_id      	Mailbox ID number
 *  @param[in] 			pt_request_received    	Pointer to the structure containing request information.
 *
 *  @retval[out]        u32_return    			Returns pdTRUE if the data was successfully receive.
 *  											Returns err code if the data was failed receive.
 *
 */
uint32_t ph_rtos_receive_packet_on_mailbox(uint16_t u16_mailbox_id,mailbox_table_t *static_mailbox_table ,void * pt_request_received)
{
	uint32_t u32_return;
	QueueHandle_t t_queue_handle;

	t_queue_handle = ph_rtos_get_mailbox_handle_from_table(u16_mailbox_id,static_mailbox_table);
	if(t_queue_handle != NULL)
	{
    /** Get to data from a queue using FreeRTOS's xQueueReceive API */
		u32_return = (uint32_t)xQueueReceive (t_queue_handle, pt_request_received, portMAX_DELAY);
	}
	else
	{
		u32_return = RTOS_ERR_INVALID_ID;
	}
	if(pdTRUE == u32_return)
	{
	    return DRIVER_SUCCESS;
	}
	else
	{
	    u32_return = RTOS_ERR_ABORTED;
	}
    return u32_return;
}

/** @brief Delete mailbox.
 *
 *  @param[in]          u16_mailbox_id      	Mailbox ID number
 *
 *  @retval[out]        u32_return    			Returns DRIVER_SUCCESS if delete the mailbox successfully.
 *  											Returns err code if delete the mailbox failed.
 *
 */
uint32_t ph_rtos_delete_mailbox(uint16_t u16_mailbox_id,mailbox_table_t *static_mailbox_table)
{
	int32_t s32_index;
	uint32_t u32_return = DRIVER_SUCCESS;

	s32_index = ph_rtos_check_mailbox_table_index(u16_mailbox_id,static_mailbox_table);
	if (static_mailbox_table[s32_index].s32_queue_id == u16_mailbox_id)
	{
		vQueueDelete (static_mailbox_table[s32_index].t_mailbox_param.pt_queue_handle);
	}
	else
	{
		u32_return = RTOS_ERR_INVALID_ID;
	}
	return u32_return;
}

/** @brief Check event group index matches the event id.
 *
 *  @param              s32_event_id            Event ID number
 *
 *  @retval             s_32_index              If u32_event_id matches static_eventgroup_tabl.id, the subscript of static_eventgroup_table is returned.
 *                                              However, if there is no match, the EVENTGROUP_TABLE_END subscript is returned.
 *
 */
static int32_t ph_rtos_check_eventgroup_table_index(int32_t s32_event_id,eventgroup_table_t *static_eventgroup_table)
{
    int32_t s32_index;
    for (s32_index = 0; EVENTGROUP_TABLE_END != static_eventgroup_table[s32_index].s32_eventgroup_id; s32_index++)
    {
        if (s32_event_id == static_eventgroup_table[s32_index].s32_eventgroup_id)
        {
            break;
        }
    }
    return s32_index;
    
}

/** @brief Get event group handler of event group table.
 *
 *  @param              s32_event_id            Mailbox ID number
 *
 *  @retval             t_queue_handle          If s32_event_id matches static_eventgroup_tabl.id, the event group handler of static_eventgroup_table is returned.
 *                                              However, if there is no match, the event group handler is NULL.
 *
 */
static void * ph_rtos_get_eventgroup_handle_from_table(int32_t s32_event_id,eventgroup_table_t *static_eventgroup_table)
{

    int32_t s32_index;
    EventGroupHandle_t t_eventgroup_handle = NULL;

    s32_index = ph_rtos_check_eventgroup_table_index(s32_event_id,static_eventgroup_table);
    if ( s32_event_id == static_eventgroup_table[s32_index].s32_eventgroup_id)
    {
        t_eventgroup_handle = static_eventgroup_table[s32_index].t_eventgroup_param.pt_eventgroup_handle;
    }
    return t_eventgroup_handle;
}

/** @brief Create a event group for the event group table and add the queue handler to the mailbox table.
 *
 *  @param              s32_event_id            Event ID number
 *
 *  @return             DRIVER_SUCCESS                  Create event group handler for the event group.
 *  @return             RTOS_ERR_ABORTED
 *  @return             RTOS_ERR_INVALID_ID     Illegal event ID number
 *
 */
int32_t ph_rtos_create_eventgroup(int32_t s32_event_id,eventgroup_table_t *static_eventgroup_table)
{
    int32_t s32_index;
    
    s32_index = ph_rtos_check_eventgroup_table_index(s32_event_id,static_eventgroup_table);

    if(EVENTGROUP_TABLE_END != static_eventgroup_table[s32_index].s32_eventgroup_id)
    {
        static_eventgroup_table[s32_index].t_eventgroup_param.pt_eventgroup_handle = xEventGroupCreate();
        if (NULL == static_eventgroup_table[s32_index].t_eventgroup_param.pt_eventgroup_handle)
        {
            return RTOS_ERR_ABORTED;
        }
    }
    else
    {
        return RTOS_ERR_INVALID_ID;
    }
    return DRIVER_SUCCESS;
}

/** @brief Set bits (flags) within an RTOS event group.
 *
 *  @param              s32_event_id            Event ID number
 *  @param              u32_uxBitstoSet         A bitwise value that indicates the bit or bits to set in the event group.
 *
 *  @retval             DRIVER_SUCCESS                  Create event group handler for the event group.
 *  @retval             RTOS_ERR_INVALID_ID     Illegal event ID number
 *
 */
uint32_t ph_rtos_set_eventgroup(int32_t s32_event_id,eventgroup_table_t *static_eventgroup_table,uint32_t u32_uxBitsToSet)
{
    EventGroupHandle_t t_eventgroup_handle = NULL;
    t_eventgroup_handle = ph_rtos_get_eventgroup_handle_from_table(s32_event_id,static_eventgroup_table);
    if(NULL != t_eventgroup_handle)
    {
        return (uint32_t)xEventGroupSetBits(t_eventgroup_handle,u32_uxBitsToSet);
    }
    return RTOS_ERR_INVALID_ID;   
}

/** @brief Set bits (flags) within an RTOS event group. Can be called from interrupt service routine(ISR).
 *
 *  @param              s32_event_id            Event ID number
 *  @param              u32_uxBitstoSet         A bitwise value that indicates the bit or bits to set in the event group.
 *
 *  @retval             DRIVER_SUCCESS                  Create event group handler for the event group.
 *  @retval             RTOS_ERR_ABORTED
 *  @retval             RTOS_ERR_INVALID_ID     Illegal event ID number
 *
 */
uint32_t ph_rtos_set_eventgroup_from_ISR(int32_t s32_event_id,eventgroup_table_t *static_eventgroup_table,uint32_t u32_uxBitsToSet)
{
    EventGroupHandle_t t_eventgroup_handle = NULL;
    BaseType_t t_higher_priority_task_woken = pdFALSE;
    t_eventgroup_handle = ph_rtos_get_eventgroup_handle_from_table(s32_event_id,static_eventgroup_table);
    if(NULL != t_eventgroup_handle)
    {
        (uint32_t)xEventGroupSetBitsFromISR(t_eventgroup_handle,u32_uxBitsToSet,&t_higher_priority_task_woken);
        portYIELD_FROM_ISR(t_higher_priority_task_woken);
        return DRIVER_SUCCESS;
    }
    return RTOS_ERR_INVALID_ID;
}

/** @brief Clear bits (flags) within an RTOS event group.
 *
 *  @param              s32_event_id            Event ID number
 *  @param              u32_uxBitstoClear       The event group in which the bits are to be cleared.
 *
 *  @return             The value of the event group before the specified bits were cleared.
 *
 */
uint32_t ph_rtos_clear_eventgroup(int32_t s32_event_id, eventgroup_table_t *static_eventgroup_table,uint32_t u32_uxBitsToClear)
{
    EventGroupHandle_t t_eventgroup_handle = NULL;
    t_eventgroup_handle = ph_rtos_get_eventgroup_handle_from_table(s32_event_id,static_eventgroup_table);
    return (uint32_t)xEventGroupClearBits(t_eventgroup_handle, u32_uxBitsToClear);
}
/** @brief Read bits within an RTOS event group, optionally entering the Blocked state to wait for a bit or group of bits to become set.
 *
 *  @param              s32_event_id            Event ID number
 *  @param              u32_uxBitsToWaitFor     A bitwise value that indicates the bit or bits to set in the event group.
 *
 *  @return             The value of the event group at the time either the event bits being waited for became set, or the block time expired.
 *
 */
uint32_t ph_rtos_wait_eventgroup(int32_t s32_event_id, eventgroup_table_t *static_eventgroup_table,uint32_t u32_uxBitsToWaitFor)
{
    BaseType_t t_clear_exit = pdTRUE;
    BaseType_t t_wait_for_all_bits = pdFALSE;
    EventGroupHandle_t t_eventgroup_handle = NULL;
    t_eventgroup_handle = ph_rtos_get_eventgroup_handle_from_table(s32_event_id,static_eventgroup_table);
    return (uint32_t)xEventGroupWaitBits(t_eventgroup_handle,u32_uxBitsToWaitFor,t_clear_exit,t_wait_for_all_bits, portMAX_DELAY);
}

/** @brief Read bits within an RTOS event group, optionally entering the Blocked state with a timeout to wait for a bit or group of bits to become set.
 *
 *  @param              s32_event_id            Event ID number
 *  @param              u32_uxBitsToWaitFor     A bitwise value that indicates the bit or bits to set in the event group.
 *  @param              u32_timeout             Time out time
 *
 *  @return             The value of the event group at the time either the event bits being waited for became set, or the block time expired.
 *
 */
uint32_t ph_rtos_wait_eventgroup_with_timeout(int32_t s32_event_id, eventgroup_table_t *static_eventgroup_table,uint32_t u32_uxBitsToWaitFor,uint32_t u32_timeout)
{
    BaseType_t t_clear_exit = pdTRUE;
    BaseType_t t_wait_for_all_bits = pdFALSE;
    TickType_t t_ticks_to_wait = u32_timeout / portTICK_PERIOD_MS;
    EventGroupHandle_t t_eventgroup_handle = NULL;
    EventBits_t t_ptn;
    t_eventgroup_handle = ph_rtos_get_eventgroup_handle_from_table(s32_event_id,static_eventgroup_table);
    t_ptn = xEventGroupWaitBits(t_eventgroup_handle,u32_uxBitsToWaitFor,t_clear_exit,t_wait_for_all_bits,t_ticks_to_wait);
    if(0 != (u32_uxBitsToWaitFor & t_ptn) )
    {
        return t_ptn;
    }
    return 0;
}

/** @brief Delete the event group handler for the event group table.
 *
 *  @param              s32_event_id            Event ID number
 *
 *  @retval             DRIVER_SUCCESS                  Delete event group handler for the event group.
 *
 */
uint32_t ph_rtos_delete_eventgroup(int32_t s32_event_id,eventgroup_table_t *static_eventgroup_table)
{
    EventGroupHandle_t t_eventgroup_handle = NULL;
    t_eventgroup_handle = ph_rtos_get_eventgroup_handle_from_table(s32_event_id,static_eventgroup_table);
    vEventGroupDelete(t_eventgroup_handle);
    return DRIVER_SUCCESS;
}

void  ph_rtos_sleepms(int32_t ms)
{
    vTaskDelay(pdMS_TO_TICKS(ms));
}


