/*****************************************************************
File:        hal_uart.h
Summary:     uart peripheral abstraction layer
Autor:       Gemini
Date:        2026/4/11
Amendment record:
*****************************************************************/
#ifndef __HAL_UART_H
#define __HAL_UART_H

#include "hal_device.h"
#include "misc_basic.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct hal_uart hal_uart_t;

typedef struct hal_uart_ops
{

    int32_t (*receive_data)(hal_uart_t * const me, uint8_t *data, uint32_t max_len);
    int16_t (*send_data)(hal_uart_t * const me, uint8_t *data, uint32_t len);
    int16_t (*wait_tx_done)(hal_uart_t * const me);

    int16_t (*set_baudrate)(hal_uart_t * const me, uint32_t baudrate);

} hal_uart_ops_t;

struct hal_uart
{
    hal_device_t base;
    
    const hal_uart_ops_t *ops;
};

int16_t hal_uart_register(hal_uart_t * const me, const char *name,
                          const hal_uart_ops_t *ops, void *driver_data);

int32_t hal_uart_receive_data(hal_device_t *m_device, uint8_t *data, uint32_t max_len);
int16_t hal_uart_send_data(hal_device_t *m_device, uint8_t *data, uint32_t len);
int16_t hal_uart_wait_tx_done(hal_device_t *m_device);

int16_t hal_uart_set_baudrate(hal_device_t *m_device, uint32_t baudrate);

#ifdef __cplusplus
}
#endif

#endif
