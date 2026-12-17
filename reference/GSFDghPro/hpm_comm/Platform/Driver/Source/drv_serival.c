/*
 * Copyright (c) 2021-2024 HPMicro
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "drv_serial.h"
#include "hal_serial.h"
#include "misc_export.h"

#include <stdio.h>
#include <string.h>
#include "board.h"
#include "hpm_clock_drv.h"
#include "hpm_dmav2_drv.h"
#include "hpm_dmamux_drv.h"
#include "hpm_uart_drv.h"
#include "hpm_gpio_drv.h"
#include "misc_config.h"



#define SERIAL_BUFFER_SIZE 1024U

/* 为不同实例分配 DMA 内存 (非 Cache 区域，需对齐) */
ATTR_PLACE_AT_NONCACHEABLE_BSS_WITH_ALIGNMENT(4) static uint8_t uart13_rx_buf[SERIAL_BUFFER_SIZE];
ATTR_PLACE_AT_NONCACHEABLE_BSS_WITH_ALIGNMENT(8) static dma_linked_descriptor_t uart13_descriptors[2];

/* --- 实例化配置区 --- */
static drv_serial_data_t serial_driver_data[] = 
{
    {
        // UART 配置
        .uart_base = HPM_UART13,
        .clock_name = clock_uart13,
        .irq_num = IRQn_UART13,
        
        // DMA 配置
        .dma_base = HPM_HDMA,
        .dmamux_base = HPM_DMAMUX,
        .rx_dma_req = HPM_DMA_SRC_UART13_RX,
        .tx_dma_req = HPM_DMA_SRC_UART13_TX,
        .rx_dma_ch = 0,
        .tx_dma_ch = 1,

        .rx_dmamux_ch = DMA_SOC_CHN_TO_DMAMUX_CHN(HPM_HDMA, 0),
        .tx_dmamux_ch = DMA_SOC_CHN_TO_DMAMUX_CHN(HPM_HDMA, 1),

        // RS485 控制脚
        .rs485_port_base = HPM_GPIO0,
        .rs485_gpio_index = GPIO_DO_GPIOF,
        .rs485_pin = 21,
        .rs485_ioc_pad = IOC_PAD_PF21,

        // 缓冲区与描述符指针
        .rx_buf = uart13_rx_buf,
        .rx_buf_size = SERIAL_BUFFER_SIZE,
        .rx_dma_descriptors = uart13_descriptors,

        // 状态清零交给初始化阶段
    }
};

/* HAL 对象及名称数组 */
static hal_uart_t serial_dev[MISC_ARRAY_NUM(serial_driver_data)];
static const char *serial_name[MISC_ARRAY_NUM(serial_driver_data)] = {
    DEV_NAME_UART_485
};

/* --- 内部方法声明 --- */
static void _serial_uart_dma_init(drv_serial_data_t *m_drv);
static void _rs485_set_rev(drv_serial_data_t *m_drv);
static void _rs485_set_send(drv_serial_data_t *m_drv);
static bool _serial_uart_send_finsh(drv_serial_data_t *m_drv);
static int16_t _set_baudrate(hal_uart_t * const me, uint32_t baudrate);

/* --- 抽象层接口实现 --- */
static int32_t _receive_data(hal_uart_t * const me, uint8_t *data, uint32_t max_len)
{
    drv_serial_data_t *m_drv = (drv_serial_data_t *)me->base.driver_data;
    int32_t has_data = -1;

    if (m_drv->read_ptr != m_drv->write_ptr) {
        if (m_drv->frame_pool[m_drv->read_ptr].is_valid) {
            uint16_t copy_len = m_drv->frame_pool[m_drv->read_ptr].len;
            if (copy_len > max_len) copy_len = max_len; 
            
            memcpy(data, m_drv->frame_pool[m_drv->read_ptr].data, copy_len);
            has_data = (int32_t)copy_len;
        }
        m_drv->frame_pool[m_drv->read_ptr].is_valid = false;
        m_drv->read_ptr = (m_drv->read_ptr + 1) % MAX_FRAME_COUNT;
    }
    return has_data;
}

static int16_t _send_data(hal_uart_t * const me, uint8_t *data, uint32_t len)
{
    drv_serial_data_t *m_drv = (drv_serial_data_t *)me->base.driver_data;

    _rs485_set_send(m_drv); // 切换发送模式

    if ((data == NULL) && (!dma_channel_is_enable(m_drv->dma_base, m_drv->tx_dma_ch))) {
        return SERVO_NG;
    }

    if (len > 0) {
        dma_set_transfer_size(m_drv->dma_base, m_drv->tx_dma_ch, len);
        dma_set_source_address(m_drv->dma_base, m_drv->tx_dma_ch, core_local_mem_to_sys_address(BOARD_RUNNING_CORE, (uint32_t)data));
        dma_enable_channel(m_drv->dma_base, m_drv->tx_dma_ch);
    }
    return SERVO_OK;
}

static int16_t _wait_tx_done(hal_uart_t * const me)
{
    drv_serial_data_t *m_drv = (drv_serial_data_t *)me->base.driver_data;
    uint32_t count = 0;
    
    while (!_serial_uart_send_finsh(m_drv)) {
        if (count++ > 100000) {
            _rs485_set_rev(m_drv);
            return SERVO_NG; // 超时
        }
    }
    
    _rs485_set_rev(m_drv);
    return SERVO_OK;
}

static int16_t _set_baudrate(hal_uart_t * const me, uint32_t baudrate)
{
    drv_serial_data_t *m_drv = (drv_serial_data_t *)me->base.driver_data;
    uint32_t uart_src_freq;
    hpm_stat_t stat;

    uart_src_freq = clock_get_frequency(m_drv->clock_name);

    stat = uart_set_baudrate(m_drv->uart_base, baudrate, uart_src_freq);

    if (stat == status_success) {
        return SERVO_OK;
    }
    
    return SERVO_NG;
}


static const hal_uart_ops_t _ops = {
    .receive_data = _receive_data,
    .send_data    = _send_data,
    .wait_tx_done = _wait_tx_done,
    .set_baudrate = _set_baudrate,
};

/* --- 驱动初始化 --- */
int16_t drv_serial_init(void)
{

    for (uint16_t i = 0; i < MISC_ARRAY_NUM(serial_driver_data); i++) {
        drv_serial_data_t *m_drv = &serial_driver_data[i];
        
        // 1. 初始化 UART 外设
        board_init_uart(m_drv->uart_base);

        uart_config_t config = { 0 };
        uart_default_config(m_drv->uart_base, &config);
        config.num_of_stop_bits = stop_bits_1;
        config.fifo_enable = true;
        config.dma_enable = true;
        config.src_freq_in_hz = clock_get_frequency(m_drv->clock_name);
        config.tx_fifo_level = uart_tx_fifo_trg_not_full;
        config.rx_fifo_level = uart_rx_fifo_trg_not_empty;

        config.rxidle_config.detect_enable = true;
        config.rxidle_config.detect_irq_enable = true;
        config.rxidle_config.idle_cond = uart_rxline_idle_cond_rxline_logic_one;
        config.rxidle_config.threshold = 80U; //3.5char * 2

        if (uart_init(m_drv->uart_base, &config) != status_success) {
            while (1) {} // 初始化失败卡死
        }

        // 2. 初始化 DMA
        _serial_uart_dma_init(m_drv);

        // 3. 初始化 RS485 控制引脚
        HPM_IOC->PAD[m_drv->rs485_ioc_pad].FUNC_CTL = IOC_PAD_FUNC_CTL_ALT_SELECT_SET(0); // 根据实际需要配置 ALT 功能
        uint32_t pad_ctl = IOC_PAD_PAD_CTL_PE_SET(1) | IOC_PAD_PAD_CTL_PS_SET(0);
        HPM_IOC->PAD[m_drv->rs485_ioc_pad].PAD_CTL  = pad_ctl;
        gpio_set_pin_output_with_initial(m_drv->rs485_port_base, m_drv->rs485_gpio_index, m_drv->rs485_pin, 0);
        _rs485_set_rev(m_drv);

        // 4. 开启中断
        intc_m_enable_irq_with_priority(m_drv->irq_num, 1);

        // 5. 状态清零
        m_drv->write_ptr = 0;
        m_drv->read_ptr = 0;
        m_drv->rx_read_idx = 0;

        // 6. 注册到 HAL 层
        hal_uart_register(&serial_dev[i], serial_name[i], &_ops, m_drv);
    }
    return SERVO_OK;
}
MISC_INIT_DEVICE_EXPORT(drv_serial_init);

/* --- 硬件控制内部实现 --- */

static bool _serial_uart_send_finsh(drv_serial_data_t *m_drv)
{
    if ((dma_get_remaining_transfer_size(m_drv->dma_base, m_drv->tx_dma_ch) == 0) &&
        (uart_check_status(m_drv->uart_base, uart_stat_transmitter_empty) == true)) {
        return true;
    } 
    return false;
}

static void _serial_uart_dma_init(drv_serial_data_t *m_drv)
{
    hpm_stat_t stat;
    dma_channel_config_t rx_ch_config = { 0 };
    dma_handshake_config_t tx_ch_config = { 0 };

    /* 1. RX DMA 配置 */
    dmamux_config(m_drv->dmamux_base, m_drv->rx_dmamux_ch, m_drv->rx_dma_req, true);

    dma_default_channel_config(m_drv->dma_base, &rx_ch_config);
    rx_ch_config.src_addr = (uint32_t)&m_drv->uart_base->RBR;
    rx_ch_config.src_width = DMA_TRANSFER_WIDTH_BYTE;  
    rx_ch_config.src_addr_ctrl = DMA_ADDRESS_CONTROL_FIXED;
    rx_ch_config.src_mode = DMA_HANDSHAKE_MODE_HANDSHAKE;
    rx_ch_config.dst_addr = core_local_mem_to_sys_address(BOARD_RUNNING_CORE, (uint32_t)m_drv->rx_buf);
    rx_ch_config.dst_width = DMA_TRANSFER_WIDTH_BYTE;  
    rx_ch_config.dst_addr_ctrl = DMA_ADDRESS_CONTROL_INCREMENT;
    rx_ch_config.dst_mode = DMA_HANDSHAKE_MODE_NORMAL;
    rx_ch_config.size_in_byte = m_drv->rx_buf_size;
    rx_ch_config.src_burst_size = DMA_NUM_TRANSFER_PER_BURST_1T;  

    rx_ch_config.linked_ptr = core_local_mem_to_sys_address(BOARD_RUNNING_CORE, (uint32_t)&m_drv->rx_dma_descriptors[1]);
    stat = dma_config_linked_descriptor(m_drv->dma_base, &m_drv->rx_dma_descriptors[0], m_drv->rx_dma_ch, &rx_ch_config);
    if (stat != status_success) while (1) {};

    rx_ch_config.linked_ptr = core_local_mem_to_sys_address(BOARD_RUNNING_CORE, (uint32_t)&m_drv->rx_dma_descriptors[0]);
    stat = dma_config_linked_descriptor(m_drv->dma_base, &m_drv->rx_dma_descriptors[1], m_drv->rx_dma_ch, &rx_ch_config);
    if (stat != status_success) while (1) {};

    rx_ch_config.linked_ptr = core_local_mem_to_sys_address(BOARD_RUNNING_CORE, (uint32_t)&m_drv->rx_dma_descriptors[0]);
    stat = dma_setup_channel(m_drv->dma_base, m_drv->rx_dma_ch, &rx_ch_config, true);
    if (stat != status_success) while (1) {};

    /* 2. TX DMA 配置 */
    dmamux_config(m_drv->dmamux_base, m_drv->tx_dmamux_ch, m_drv->tx_dma_req, true);
    dma_default_handshake_config(m_drv->dma_base, &tx_ch_config);
    tx_ch_config.ch_index = m_drv->tx_dma_ch;
    tx_ch_config.dst = (uint32_t)&m_drv->uart_base->THR;
    tx_ch_config.dst_fixed = true;
    tx_ch_config.src_fixed = false;
    tx_ch_config.data_width = DMA_TRANSFER_WIDTH_BYTE;
    tx_ch_config.size_in_byte = m_drv->rx_buf_size;
    dma_setup_handshake(m_drv->dma_base, &tx_ch_config, false);
}

static void _rs485_set_rev(drv_serial_data_t *m_drv)
{
    m_drv->rs485_port_base->DO[m_drv->rs485_gpio_index].CLEAR = 1 << m_drv->rs485_pin;
}

static void _rs485_set_send(drv_serial_data_t *m_drv)
{
    m_drv->rs485_port_base->DO[m_drv->rs485_gpio_index].SET = 1 << m_drv->rs485_pin;
}

/* --- 中断处理 --- */
SDK_DECLARE_EXT_ISR_M(IRQn_UART13, uart13_isr)
void uart13_isr(void)
{
    drv_serial_data_t *m_drv = &serial_driver_data[0];

    if (uart_is_rxline_idle(m_drv->uart_base)) {
        uart_clear_rxline_idle_flag(m_drv->uart_base);
        uart_flush(m_drv->uart_base);

        uint32_t remaining = dma_get_remaining_transfer_size(m_drv->dma_base, m_drv->rx_dma_ch);
        uint32_t current_write_idx = m_drv->rx_buf_size - remaining;

        if (current_write_idx != m_drv->rx_read_idx) {
            if (!m_drv->frame_pool[m_drv->write_ptr].is_valid) {
                uint16_t frame_len = 0;
                
                if (current_write_idx > m_drv->rx_read_idx) {
                    frame_len = current_write_idx - m_drv->rx_read_idx;
                    memcpy(m_drv->frame_pool[m_drv->write_ptr].data, &m_drv->rx_buf[m_drv->rx_read_idx], frame_len);
                } else {
                    uint32_t len1 = m_drv->rx_buf_size - m_drv->rx_read_idx;
                    uint32_t len2 = current_write_idx;
                    memcpy(m_drv->frame_pool[m_drv->write_ptr].data, &m_drv->rx_buf[m_drv->rx_read_idx], len1);
                    memcpy(m_drv->frame_pool[m_drv->write_ptr].data + len1, &m_drv->rx_buf[0], len2);
                    frame_len = len1 + len2;
                }

                m_drv->frame_pool[m_drv->write_ptr].len = frame_len;
                m_drv->frame_pool[m_drv->write_ptr].is_valid = true; 
                
                m_drv->write_ptr = (m_drv->write_ptr + 1) % MAX_FRAME_COUNT;
            }
            m_drv->rx_read_idx = current_write_idx;
        }
    }
}

