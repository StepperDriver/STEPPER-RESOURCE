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

/*============================================================================*/
/* I N C L U D E                                                              */
/*============================================================================*/
#include "modbus_uart.h"
#include "modbus_timer.h"
#include <modbusPortRtos.h>
#include "modbusSerialInternal.h"
#include "setup_thread.h"
/*============================================================================*/
/* D E F I N E                                                                */
/*============================================================================*/
#define RX_FIFO_EMPTY           (1 << 0)
#define RX_FIFO_FULL            (1 << 1)
#define TX_FIFO_EMPTY           (1 << 2)
#define TX_FIFO_FULL            (1 << 3)


/*============================================================================*/
/* V A R I A B L E                                                            */
/*============================================================================*/
uint8_t  g_out_of_band_received[TRANSFER_LENGTH];
volatile uint32_t g_transfer_complete = 0;
volatile uint32_t g_receive_complete  = 0;
uint32_t g_out_of_band_index = 0;

/*
 * When RS422 is wired as half-duplex RS485, transmitted bytes can be looped
 * back to the receiver.  Keep this flag set during a Modbus transmit frame so
 * the UART callback drops those echo bytes instead of passing them to the
 * Modbus receive state machine.
 */
volatile uint32_t g_uart_discard_rx_during_tx = 0;

QueueHandle_t gt_serial_data_queue_handle;

/*============================================================================*/
/* E X T E R N                                                                */
/*============================================================================*/

/*============================================================================*/
/* S T A T I C   F U N C T I O N   P R O T O T Y P E                          */
/*============================================================================*/

/*============================================================================*/
/* P R O G R A M                                                              */
/*============================================================================*/

/**
 *******************************************************************************
 * @brief Initialize UART driver and controller
 *
 * This function initializes the UART channel specified.
 * This function is modified from the RENESAS Driver implementation
 * Allows setting specified baud rate, stop bit, parity and bit length
 *
 *  @param baud_rate    -- Baud rate
 *
 *  @retval ERR_OK       -- if UART configured as per user settings successfully
 *******************************************************************************
 */

uint32_t uart_init_modbus(uint32_t u32_baud_rate)
{
    baud_setting_t t_baud_setting;
    uint32_t u32_baud_rate_error_x_1000 =5000;
    gt_serial_data_queue_handle = xQueueCreate(256,sizeof(uint8_t));
#if defined(MODBUS_ASCII)
    R_SCI_UART_Open(&g_uart0_ASCII_ctrl, &g_uart0_ASCII_cfg);
    R_SCI_UART_BaudCalculate(u32_baud_rate, false, u32_baud_rate_error_x_1000, &t_baud_setting);
    R_SCI_UART_BaudSet(&g_uart0_ASCII_ctrl, (void *) &t_baud_setting);
    R_SCI_UART_Read(&g_uart0_ASCII_ctrl,&gu8_read_char,0);
#else
    R_SCI_UART_Open(&g_uart0_RTU_ctrl, &g_uart0_RTU_cfg);
    R_SCI_UART_BaudCalculate(u32_baud_rate, false, u32_baud_rate_error_x_1000, &t_baud_setting);
    R_SCI_UART_BaudSet(&g_uart0_RTU_ctrl, (void *) &t_baud_setting);
    R_SCI_UART_Read(&g_uart0_RTU_ctrl,&gu8_read_char,0);
#endif
    return ERR_OK;
}

#define SCI_UART_CFCLR_ALL_FLAG_CLEAR         (0xBD070010)
#define SCI_UART_FFCLR_ALL_FLAG_CLEAR         (0x00000001)

uint32_t uart_clear_sts()
{
  sci_uart_instance_ctrl_t  *p_ctrl=&g_uart0_RTU_ctrl;
  
      p_ctrl->p_reg->CFCLR = SCI_UART_CFCLR_ALL_FLAG_CLEAR;

#if SCI_UART_CFG_FIFO_SUPPORT
    p_ctrl->p_reg->FFCLR = SCI_UART_FFCLR_ALL_FLAG_CLEAR;
#endif
    return ERR_OK;
}

/**
 ******************************************************************************
  @brief  Start dropping RX bytes while a Modbus frame is being transmitted.

          This is useful when the physical layer echoes TX bytes back to RX
          (for example, RS422 wired as half-duplex RS485).

  @retval ERR_OK     -- Successful
 ******************************************************************************
*/
uint32_t uart_discard_rx_begin(void)
{
    g_uart_discard_rx_during_tx = 1;

    if (NULL != gt_serial_data_queue_handle)
    {
        xQueueReset(gt_serial_data_queue_handle);
    }

    Modbus_rtos_clear_eventgroup(MODBUS_EVENTGROUP_ID_SERIAL, RECV_FLG);
    return ERR_OK;
}

/**
 ******************************************************************************
  @brief  Stop dropping RX bytes after transmission and flush any remaining echo.
  @retval ERR_OK     -- Successful
 ******************************************************************************
*/
uint32_t uart_discard_rx_end(void)
{
    if (NULL != gt_serial_data_queue_handle)
    {
        xQueueReset(gt_serial_data_queue_handle);
    }

    Modbus_rtos_clear_eventgroup(MODBUS_EVENTGROUP_ID_SERIAL, RECV_FLG);
    g_uart_discard_rx_during_tx = 0;
    return ERR_OK;
}

/**
 ******************************************************************************
  @brief  Send 1byte charactor code
  @param  data       -- 1byte charactor code
  @retval ERR_OK     -- Successful
  @retval err        -- Parameter error
 ******************************************************************************
*/

uint32_t uart_write(uint8_t data)
{
#if defined(MODBUS_ASCII)
    fsp_err_t err = R_SCI_UART_Write(&g_uart0_ASCII_ctrl, &data, TRANSFER_LENGTH);
#else
    fsp_err_t err = R_SCI_UART_Write(&g_uart0_RTU_ctrl, &data, TRANSFER_LENGTH);
#endif
    while (!g_transfer_complete)
    {
    }
    g_transfer_complete = 0;
    if(FSP_SUCCESS != err){
        return (uint32_t)err;
    }
    return ERR_OK;
}

/**
 ******************************************************************************
  @brief  Recieve 1byte charactor code
  @param  *data      -- 1byte charactor code
  @retval ERR_OK     -- Get data
  @retval err        -- Parameter error
 ******************************************************************************
*/

uint32_t uart_read(uint8_t *data)
{
    BaseType_t err = pdFALSE;
    err = xQueueReceive (gt_serial_data_queue_handle, data, portMAX_DELAY);
    if(0 != uxQueueMessagesWaiting(gt_serial_data_queue_handle))
    {
        Modbus_rtos_set_eventgroup(MODBUS_EVENTGROUP_ID_SERIAL, RECV_FLG);
    }
    if(pdFALSE == err){
        return (uint32_t)err;        /* Not get data */
    }
    return ERR_OK;    /* Get data */

}

/**
 ******************************************************************************
  @brief  Recieve 1byte charactor code
  @param  ch         -- UART channel
  @retval ERR_OK     --
 ******************************************************************************
*/
uint32_t uart_rxdata_ready(uint8_t ch)
{
    (void)ch;
    return ERR_OK;
}


/**
 *******************************************************************************
  @brief  UART status event handler
          This function clears all the errors in the UART
  @param  none
  @retval ERR_OK    Clear the errors
 *******************************************************************************
*/
uint32_t Modbus_uart_handler()
{
//#if defined(MODBUS_ASCII)
//    R_SCI_UART_Close (&g_uart0_ASCII_ctrl);
//#else
//    R_SCI_UART_Close (&g_uart0_RTU_ctrl);
//#endif
//
//    xQueueReset(gt_serial_data_queue_handle);
//
//#if defined(MODBUS_ASCII)
//    R_SCI_UART_Open(&g_uart0_ASCII_ctrl, &g_uart0_ASCII_cfg);
//#else
//    R_SCI_UART_Open (&g_uart0_RTU_ctrl, &g_uart0_RTU_cfg);
//#endif
  
  xQueueReset(gt_serial_data_queue_handle);
  
  uart_clear_sts();
return ERR_OK;

}

void Modbus_uart_callback(uart_callback_args_t *p_args)
{
    BaseType_t t_higher_priority_task_woken = pdFALSE;
    /* Handle the UART event */
    switch (p_args->event)
    {
    	/* Error event*/
		case UART_EVENT_ERR_OVERFLOW:
		case UART_EVENT_ERR_FRAMING:
		case UART_EVENT_ERR_PARITY:
		case UART_EVENT_BREAK_DETECT:
		{
			Modbus_rtos_set_eventgroup_from_ISR(MODBUS_EVENTGROUP_ID_SERIAL,UART_STS_FLG);
			break;
		}
        /* Received a character */
        case UART_EVENT_RX_CHAR:
        {
            if (0 == g_uart_discard_rx_during_tx)
            {
                uint8_t u8_rx_data = (uint8_t)p_args->data;
                xQueueSendFromISR(gt_serial_data_queue_handle, &u8_rx_data, &t_higher_priority_task_woken);
                Modbus_rtos_set_eventgroup_from_ISR(MODBUS_EVENTGROUP_ID_SERIAL,RECV_FLG);
            }
            break;
        }
        /* Receive complete */
        case UART_EVENT_RX_COMPLETE:
        {
            if (0 == g_uart_discard_rx_during_tx)
            {
                xQueueSendFromISR(gt_serial_data_queue_handle,&gu8_read_char,&t_higher_priority_task_woken);
                Modbus_rtos_set_eventgroup_from_ISR(MODBUS_EVENTGROUP_ID_SERIAL,RECV_FLG);
            }
            break;
        }
        /* Transmit complete */
        case UART_EVENT_TX_COMPLETE:
        {
            g_transfer_complete = 1;
            /* Do nothing */
            break;
        }
        default:
        {
        }

    }

}


/* *************************** End of File ********************************** */
