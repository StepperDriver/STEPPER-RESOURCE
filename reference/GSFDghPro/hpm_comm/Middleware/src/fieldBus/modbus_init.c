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
#include "modbus.h"
#include <modbusSerial.h>
#include <modbus_uart.h>
#include <modbus_timer.h>
#include "gs_device_manager.h"
#include "shm_io.h"
/*============================================================================*/
/* D E F I N E                                                                */
/*============================================================================*/

/*============================================================================*/
/* V A R I A B L E                                                            */
/*============================================================================*/

/*============================================================================*/
/* E X T E R N                                                                */
/*============================================================================*/

/* defined in modbus_func.c */
extern uint32_t cb_func_code01(p_req_read_coils_t, p_resp_read_coils_t);
extern uint32_t cb_func_code02(p_req_read_inputs_t, p_resp_read_inputs_t);
extern uint32_t cb_func_code03(p_req_read_holding_reg_t, p_resp_read_holding_reg_t);
extern uint32_t cb_func_code04(p_req_read_input_reg_t, p_resp_read_input_reg_t);
extern uint32_t cb_func_code05(p_req_write_single_coil_t, p_resp_write_single_coil_t);
extern uint32_t cb_func_code06(p_req_write_single_reg_t, p_resp_write_single_reg_t);
extern uint32_t cb_func_code15(p_req_write_multiple_coils_t, p_resp_write_multiple_coils_t);
extern uint32_t cb_func_code16(p_req_write_multiple_reg_t, p_resp_write_multiple_reg_t);
extern uint32_t cb_func_code23(p_req_read_write_multiple_reg_t, p_resp_read_write_multiple_reg_t);

/*============================================================================*/
/* S T A T I C   F U N C T I O N   P R O T O T Y P E                          */
/*============================================================================*/
void gpio_init(void);
void gpio_set(void);
void gpio_reset(void);


/*============================================================================*/
/* P R O G R A M                                                              */
/*============================================================================*/

int16_t getModbusDataInv()
{
  return g_devices.dev_modbus[0].modbusByteRev;
}
/**
 ******************************************************************************
 @brief  Initialize MODBUS protocol stack
 @param  none
 @retval error code
 ******************************************************************************
 */
uint32_t modbus_init(void)
{
    uint32_t ercd;
    serial_stack_init_info_t    st_init_info;
    serial_gpio_cfg_t           st_gpio_cfg;
    slave_map_init_t st_slave_map;
    uint16_t stationId;
    /* register callback functions */
    st_slave_map.fp_function_code1 = cb_func_code01; /* Read Coils operation */
    st_slave_map.fp_function_code2 = cb_func_code02; /* Read Discrete Inputs operation */
    st_slave_map.fp_function_code3 = cb_func_code03; /* Read Holding Registers operation */
    st_slave_map.fp_function_code4 = cb_func_code04; /* Read Input Registers operation */
    st_slave_map.fp_function_code5 = cb_func_code05; /* Write Single Coil operation */
    st_slave_map.fp_function_code6 = cb_func_code06; /* Write Single Register operation */
    st_slave_map.fp_function_code15 = cb_func_code15; /* Write Multiple Coils operation */
    st_slave_map.fp_function_code16 = cb_func_code16; /* Write Multiple Registers operation */
    st_slave_map.fp_function_code23 = cb_func_code23; /* Read/Write Multiple Registers operation */
    ercd = Modbus_slave_map_init (&st_slave_map);
    if (ercd != ERR_OK)
    {
        return ercd;
    }

    /* serial connection setting */
    st_init_info.u32_baud_rate             = UART_BAUD_115200;      /* Baud rate for serial port configuration, supported baud rate values are 9600 to 115200 bps */
    st_init_info.u8_parity                 = UART_PARITY_NONE;      /* Parity for serial port configuration. 0 - no parity, 1 - odd parity, 2 - even parity  */
    st_init_info.u8_stop_bit               = UART_STOPBIT_1;        /* Stop bit for serial port configuration. 0 - one stop bit  */
    st_init_info.u8_uart_channel           = UART_CHANNEL_0;        /* The hardware UART channel to be used by the MODBUS serial stack */
    st_init_info.u8_timer_channel          = TAU_CHANNEL_0;         /* The hardware timer channel to be used by the MODBUS serial stack */
    st_init_info.u32_response_timeout_ms   = 2000;                  /* Response shall be received within this time out */
    st_init_info.u32_turnaround_delay_ms   = 200;                   /* Delay in between consecutive requests in broadcast mode */
    st_init_info.u32_interframe_timeout_us = 1750;                  /* Inter frame delay for the RTU packet */
    st_init_info.u32_interchar_timeout_us  = 1000;                  /* Inter char delay for the ASCII packet */
    st_init_info.u8_retry_count            = 3;                     /* Number of retries to be done in case of an error */

    /* register functions that performs RS485 direction control */
    st_gpio_cfg.fp_gpio_init_ptr  = gpio_init;                      /* Callback function pointer to invoke the initialize the GPIO used for RS485 direction control */
    st_gpio_cfg.fp_gpio_set_ptr   = gpio_set;                       /* Callback function pointer to set the GPIO used for RS485 direction control */
    st_gpio_cfg.fp_gpio_reset_ptr = gpio_reset;                     /* Callback function pointer to reset the GPIO used for RS485 direction control */

    shm_read_u16(0,SHM_F_SF_MODBUS_STATION,&stationId);
    if(stationId==0)
    {
      shm_read_u16(0,SHM_F_DIP_SWITCH,&stationId);
      stationId=stationId&0x00FF;
      if(stationId==0xF0)
      {
        stationId=0;
      }
    }
    /* Initialize MODBUS stack by Serial mode */
    ercd = Modbus_serial_stack_init(&st_init_info,
                                    &st_gpio_cfg,
    #ifdef MODBUS_MASTER
    #ifdef MODBUS_ASCII /* ASCII Master mode */
                                        MODBUS_ASCII_MASTER_MODE,
    #else               /* RTU Master mode */
                                        MODBUS_RTU_MASTER_MODE,
    #endif
                                        0);
    #else
    #ifdef MODBUS_ASCII /* ASCII Slave mode */
                                        MODBUS_ASCII_SLAVE_MODE,
    #else               /* RTU Slave mode */
                                        MODBUS_RTU_SLAVE_MODE,
    #endif
                                        stationId);                             /* Slave ID */
    #endif

        return ercd;
    }
/**
 ******************************************************************************
  @brief  RTS signale port setting
  @param  none
  @retval none
 ******************************************************************************
*/
void gpio_init(void)
{
  R_BSP_PinWrite (BSP_IO_PORT_18_PIN_1,BSP_IO_LEVEL_LOW);
}

/**
 ******************************************************************************
  @brief  RTS signal enalble
  @param  none
  @retval none
 ******************************************************************************
*/
void gpio_set(void)
{
  R_BSP_PinWrite (BSP_IO_PORT_18_PIN_1,BSP_IO_LEVEL_HIGH);
}

/**
 ******************************************************************************
  @brief  RTS signal disable
  @param  none
  @retval none
 ******************************************************************************
*/
void gpio_reset(void)
{
  R_BSP_PinWrite (BSP_IO_PORT_18_PIN_1,BSP_IO_LEVEL_LOW);
}

/* End of file */
