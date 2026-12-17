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
#include "modbus_timer.h"
#include "modbusTypedef.h"
#include "modbusSerialInternal.h"
#include <modbusPortRtos.h>
#include "setup_thread.h"
/*============================================================================*/
/* D E F I N E                                                                */
/*============================================================================*/

/*============================================================================*/
/* S T R U C T                                                                */
/*============================================================================*/

/*============================================================================*/
/* V A R I A B L E                                                            */
/*============================================================================*/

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
 ******************************************************************************
  @brief  timer initialise
          This function initializes the timer
  @param  none
  @retval ERR_OK     -- for success
 ******************************************************************************
*/
uint32_t Modbus_timer_init()
{
    /* Initializes the module. */
    R_CMT_Open(&g_timer2_modbus_ctrl, &g_timer2_modbus_cfg);
    return ERR_OK;

}

/**
 ******************************************************************************
  @brief  Timer update
          This function reloads the timer with a new interval value
  @param  update_time  -- Updates time in microsecond
  @param  ch           -- Timer channel
  @retval none
 ******************************************************************************
*/
void Modbus_timer_update(uint32_t u32_delay_time)
{
    uint32_t u32_delay_counts;
    u32_delay_counts = (g_timer2_modbus_cfg.period_counts * u32_delay_time) /INTER_CHAR_TIMEOUT_US;
    R_CMT_PeriodSet(&g_timer2_modbus_ctrl,u32_delay_counts);
}

/**
 ******************************************************************************
  @brief  Timer count start
  @param  ch        -- channel number
  @retval ER_OK     -- No error
  @retval ER_PARAM  -- Parameter error
 ******************************************************************************
*/
uint32_t Modbus_timer_start()
{
    return (uint32_t) R_CMT_Start(&g_timer2_modbus_ctrl);
}

/**
 ******************************************************************************
  @brief  Timer count stop
  @param  ch        -- channel number
  @retval ER_OK     -- No error
  @retval ER_PARAM  -- Parameter error
 ******************************************************************************
*/
uint32_t Modbus_timer_stop()
{
    return R_CMT_Stop(&g_timer2_modbus_ctrl);
}

/**
 ******************************************************************************
  @brief  Timer intrupt
  @param
  @retval ER_PARAM  -- none
 ******************************************************************************
*/
void Modbus_timer_callback(timer_callback_args_t *p_args)
{
    if (TIMER_EVENT_CYCLE_END == p_args->event){
        Modbus_rtos_set_eventgroup_from_ISR(MODBUS_EVENTGROUP_ID_SERIAL, TIMER_FLG);
    }

}

/* *************************** End of File ********************************** */

