#ifndef __DRV_CANOPEN_H
#define __DRV_CANOPEN_H

#include "misc_basic.h"
#include "hpm_mcan_drv.h"
#include "JointSlave.h"
#include "misc_config.h"

#ifdef __cplusplus
extern "C" {
#endif

//timer
#define CANOPEN_GPTMR               HPM_GPTMR4
#define CANOPEN_GPTMR_CH            0
#define CANOPEN_GPTMR_IRQ           IRQn_GPTMR4
#define CANOPEN_GPTMR_CLOCK         clock_gptmr4


//mcan
#define CANOPEN_MCAN               HPM_MCAN0
#define CANOPEN_MCAN_IRQ           IRQn_MCAN0
#define CANOPEN_MCAN_CLOCK         clock_can0

#define CANOPEN_SEND_TIMEOUT       (10)


//typedef struct drv_mcan_data
//{
//	MCAN_Type *base;
//	uint32_t baudrate;
//	volatile TIMEVAL last_time_set;
//	volatile mcan_rx_message_t s_can_rx_buf;
//	volatile bool has_sent_out;



//}drv_mcan_data_t;

typedef struct {
    Message buffer[CAN_RX_FIFO_SIZE];
    volatile uint32_t head;       // ISR 写指针
    volatile uint32_t tail;       // Main 读指针
    volatile uint32_t drop_count; // 溢出丢帧统计
} drv_can_fifo_t;

extern drv_can_fifo_t gcan_rx_fifo;

int16_t drv_canopen_init(void);
void fifo_push_from_isr(const Message *msg);
bool fifo_pop_in_main(Message *msg);

#ifdef __cplusplus
}
#endif

#endif