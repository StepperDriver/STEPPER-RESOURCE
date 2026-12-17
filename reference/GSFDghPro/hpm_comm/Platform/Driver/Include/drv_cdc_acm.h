/*
 * Copyright (c) 2024 HPMicro
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __DRV_CDC_ACM_H
#define __DRV_CDC_ACM_H

#include "misc_basic.h"
#include "misc_ringbuffer.h"
#include "misc_queue.h"

#ifdef __cplusplus
extern "C"{
#endif

#define USB_BUS_ID 0

/*!< endpoint address */
#define CDC_IN_EP  0x81
#define CDC_OUT_EP 0x02
#define CDC_INT_EP 0x83

#define DRV_BUFFER_SIZE			512
#define RING_BUFFER_DEPTH		4
#define USB_WRITE_BUFFER_LEN	3


typedef struct drv_usb_data
{
	//FIXME: if the wl_queue wrong
	//misc_ringbuf_t *r_ring;
	//misc_ringbuf_t *w_ring;
	byte_queue_t   *r_queue; 

	bool restart_flag;
	//bool release_flag;
	uint8_t wcnt;


}drv_usb_data_t;

uint8_t *usbd_get_write_buffer_ptr(uint8_t index);
uint8_t *usbd_get_read_buffer_ptr(void);
bool usbd_is_tx_busy(void);
void usbd_set_tx_busy(void);
void cdc_acm_init(uint8_t busid, uint32_t reg_base);
void usbd_init_line_coding(struct cdc_line_coding *line_coding);


int16_t drv_usb_init(void);

#ifdef __cplusplus
}
#endif


#endif
