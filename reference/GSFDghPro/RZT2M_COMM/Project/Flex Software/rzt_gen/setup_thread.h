/* generated thread header file - do not edit */
#ifndef SETUP_THREAD_H_
#define SETUP_THREAD_H_
#include "bsp_api.h"
                #include "FreeRTOS.h"
                #include "task.h"
                #include "semphr.h"
                #include "hal_data.h"
                #ifdef __cplusplus
                extern "C" void setup_thread_entry(void * pvParameters);
                #else
                extern void setup_thread_entry(void * pvParameters);
                #endif
#include "r_cmt.h"
#include "r_timer_api.h"
#include "r_sci_uart.h"
            #include "r_uart_api.h"
FSP_HEADER
/** Timer on CMT Instance. */
extern const timer_instance_t g_timer2_modbus;

/** Access the CMT instance using these structures when calling API functions directly (::p_api is not used). */
extern cmt_instance_ctrl_t g_timer2_modbus_ctrl;
extern const timer_cfg_t g_timer2_modbus_cfg;

#ifndef Modbus_timer_callback
void Modbus_timer_callback(timer_callback_args_t * p_args);
#endif
/** UART on SCI Instance. */
            extern const uart_instance_t      g_uart0_ASCII;

            /** Access the UART instance using these structures when calling API functions directly (::p_api is not used). */
            extern sci_uart_instance_ctrl_t     g_uart0_ASCII_ctrl;
            extern const uart_cfg_t g_uart0_ASCII_cfg;
            extern const sci_uart_extended_cfg_t g_uart0_ASCII_cfg_extend;

            #ifndef Modbus_uart_callback
            void Modbus_uart_callback(uart_callback_args_t * p_args);
            #endif
/** UART on SCI Instance. */
            extern const uart_instance_t      g_uart0_RTU;

            /** Access the UART instance using these structures when calling API functions directly (::p_api is not used). */
            extern sci_uart_instance_ctrl_t     g_uart0_RTU_ctrl;
            extern const uart_cfg_t g_uart0_RTU_cfg;
            extern const sci_uart_extended_cfg_t g_uart0_RTU_cfg_extend;

            #ifndef Modbus_uart_callback
            void Modbus_uart_callback(uart_callback_args_t * p_args);
            #endif
FSP_FOOTER
#endif /* SETUP_THREAD_H_ */
