/*
 * Copyright (c) 2024
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __DRV_SERIAL_H
#define __DRV_SERIAL_H

#include "misc_basic.h"
#include "hpm_soc.h"
#include "hpm_dmav2_drv.h"
#include "hpm_clock_drv.h"
#ifdef __cplusplus
extern "C"{
#endif

#define MAX_FRAME_COUNT                8    // 消息队列深度 (最多缓存 8 帧报文)
#define MAX_FRAME_SIZE                 260  // Modbus 单帧最大长度

// 多帧缓冲队列结构体
typedef struct {
    uint8_t data[MAX_FRAME_SIZE]; 
    uint16_t len;                 
    volatile bool is_valid;       
} modbus_rtu_frame_t;

// 串口底层硬件与状态数据结构 (实例化对象的核心)
typedef struct drv_serial_data
{
    /* --- 硬件配置参数 (HW Config) --- */
    UART_Type *uart_base;          // 串口基址，如 HPM_UART4
    clock_name_t clock_name;       // 串口时钟，如 clock_uart4
    uint32_t irq_num;              // 中断号，如 IRQn_UART4
    
    // DMA 配置参数
    DMA_Type *dma_base;            // DMA 控制器基址，如 HPM_HDMA
    DMAMUX_Type *dmamux_base;      // DMAMUX 基址，如 HPM_DMAMUX
    uint8_t rx_dma_req;            // RX DMA 请求源，如 HPM_DMA_SRC_UART4_RX
    uint8_t tx_dma_req;            // TX DMA 请求源，如 HPM_DMA_SRC_UART4_TX
    uint8_t rx_dma_ch;             // RX 分配的 DMA 通道
    uint8_t tx_dma_ch;             // TX 分配的 DMA 通道
    uint8_t rx_dmamux_ch;          // RX 分配的 DMAMUX 通道
    uint8_t tx_dmamux_ch;          // TX 分配的 DMAMUX 通道

    // RS485 控制引脚配置
    GPIO_Type *rs485_port_base;    // GPIO 基址，如 HPM_GPIO0
    uint32_t rs485_gpio_index;     // GPIO 端口索引，如 GPIO_DO_GPIOE
    uint8_t rs485_pin;             // 引脚号，如 18
    uint32_t rs485_ioc_pad;        // IOC PAD 索引，如 IOC_PAD_PE18

    // 内存缓冲区指针 (DMA 描述符和缓冲区必须满足对齐和非 Cache 要求，由 C 文件静态分配后传入)
    uint8_t *rx_buf;
    uint32_t rx_buf_size;
    dma_linked_descriptor_t *rx_dma_descriptors;

    /* --- 运行状态数据 (Runtime State) --- */
    modbus_rtu_frame_t frame_pool[MAX_FRAME_COUNT];
    uint8_t write_ptr;
    uint8_t read_ptr;
    uint32_t rx_read_idx;

} drv_serial_data_t;

int16_t drv_serial_init(void);

#ifdef __cplusplus
}
#endif

#endif
