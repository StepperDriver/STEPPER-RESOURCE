/*
 * Copyright (c) 2022-2023 HPMicro
 *
 * SPDX-License-Identifier: BSD-3-Clause
 * 
 * modify
 * zhang.dechong 2024.8.24 add hal_usb operation register to app layer
 * zhang.dechong 2024.8.24 add ring buffer to store command from usb
 */

#include "usbd_core.h"
#include "usbd_cdc_acm.h"
#include "drv_cdc_acm.h"

#include "hal_usb.h"
#include "misc_export.h"
#include "hpm_usb_drv.h"

#include "board.h"
#include "inter_slave.h"

static hal_usb_t usb_dev;
static const char *usb_name = DEV_NAME_USB;

static int16_t _open_read_ep(hal_usb_t * const me);
static bool    _data_is_ready(hal_usb_t * const me);
static int16_t _get_write_ptr(hal_usb_t * const me,uint8_t **data,uint32_t *len,uint8_t type);
static int16_t _get_read_data_ptr(hal_usb_t * const me,uint8_t **data,uint32_t *len);
static bool    _get_write_status(hal_usb_t * const me);
static bool    _get_usb_connect_status(hal_usb_t * const me);
static int16_t _write_data(hal_usb_t * const me,uint8_t *data,uint32_t len);

//static int16_t _push_data(hal_usb_t * const me,uint8_t *data,uint32_t len);
//static int16_t _send(hal_usb_t * const me);

static hal_usb_ops_t _ops = 
{

  .open_read_ep      = _open_read_ep,
  .data_is_ready     = _data_is_ready,
  .get_read_data_ptr = _get_read_data_ptr,
  .get_write_ptr     = _get_write_ptr,
  .get_write_status  = _get_write_status,
  .write_data        = _write_data,
  .get_connect_status = _get_usb_connect_status,
  //.push_data         = NULL,
  //.send              = NULL,

};

//for ring buffer
//static misc_ringbuf_t usb_read_ring;
//static uint8_t *cmd_pool[RING_BUFFER_DEPTH];
//static uint32_t length_pool[RING_BUFFER_DEPTH];
USB_NOCACHE_RAM_SECTION USB_MEM_ALIGNX uint8_t ring_read_buffer[RING_BUFFER_DEPTH][DRV_BUFFER_SIZE];

//for queue
typedef struct usb_data_cache
{
	uint32_t addr;
	uint32_t  length;

}usb_data_cache_t;

static usb_data_cache_t s_usb_cache;
static usb_data_cache_t s_usb_dcache;

static byte_queue_t s_rqueue;
static uint8_t      s_fifo_buffer[RING_BUFFER_DEPTH * sizeof(usb_data_cache_t)];

USB_NOCACHE_RAM_SECTION USB_MEM_ALIGNX uint8_t ring_write_buffer[USB_WRITE_BUFFER_LEN][DRV_BUFFER_SIZE];



static drv_usb_data_t usb_driver_data = 
{
	//FIXME: if the wl_queue wrong
	//.r_ring = &usb_read_ring,
	.r_queue = &s_rqueue,
	//.w_ring = &usb_write_ring,
	.restart_flag = false,
	//.release_flag = true,
	.wcnt         = 0,
};

/*!< config descriptor size */
#define USB_CONFIG_SIZE (9 + CDC_ACM_DESCRIPTOR_LEN)

static const uint8_t device_descriptor[] = {
    USB_DEVICE_DESCRIPTOR_INIT(USB_2_0, 0xEF, 0x02, 0x01, USBD_VID, USBD_PID, 0x0100, 0x01)
};

static const uint8_t config_descriptor_hs[] = {
    USB_CONFIG_DESCRIPTOR_INIT(USB_CONFIG_SIZE, 0x02, 0x01, USB_CONFIG_SELF_POWERED, USBD_MAX_POWER),
    CDC_ACM_DESCRIPTOR_INIT(0x00, CDC_INT_EP, CDC_OUT_EP, CDC_IN_EP, USB_BULK_EP_MPS_HS, 0x02),
};

static const uint8_t config_descriptor_fs[] = {
    USB_CONFIG_DESCRIPTOR_INIT(USB_CONFIG_SIZE, 0x02, 0x01, USB_CONFIG_SELF_POWERED, USBD_MAX_POWER),
    CDC_ACM_DESCRIPTOR_INIT(0x00, CDC_INT_EP, CDC_OUT_EP, CDC_IN_EP, USB_BULK_EP_MPS_FS, 0x02),
};

static const uint8_t device_quality_descriptor[] = {
    USB_DEVICE_QUALIFIER_DESCRIPTOR_INIT(USB_2_0, 0xEF, 0x02, 0x01, 0x01),
};

static const uint8_t other_speed_config_descriptor_hs[] = {
    USB_OTHER_SPEED_CONFIG_DESCRIPTOR_INIT(USB_CONFIG_SIZE, 0x02, 0x01, USB_CONFIG_SELF_POWERED, USBD_MAX_POWER),
    CDC_ACM_DESCRIPTOR_INIT(0x00, CDC_INT_EP, CDC_OUT_EP, CDC_IN_EP, USB_BULK_EP_MPS_FS, 0x02),
};

static const uint8_t other_speed_config_descriptor_fs[] = {
    USB_OTHER_SPEED_CONFIG_DESCRIPTOR_INIT(USB_CONFIG_SIZE, 0x02, 0x01, USB_CONFIG_SELF_POWERED, USBD_MAX_POWER),
    CDC_ACM_DESCRIPTOR_INIT(0x00, CDC_INT_EP, CDC_OUT_EP, CDC_IN_EP, USB_BULK_EP_MPS_HS, 0x02),
};

static const char *string_descriptors[] = {
    (const char[]){ 0x09, 0x04 },   /* Langid */
    "Googol",                       /* Manufacturer */
    "Googol Joint",                 /* Product */
    "2024082301",                   /* Serial Number */
};

static const uint8_t *device_descriptor_callback(uint8_t speed)
{
    (void)speed;

    return device_descriptor;
}

static const uint8_t *config_descriptor_callback(uint8_t speed)
{
    if (speed == USB_SPEED_HIGH) {
        return config_descriptor_hs;
    } else if (speed == USB_SPEED_FULL) {
        return config_descriptor_fs;
    } else {
        return NULL;
    }
}

static const uint8_t *device_quality_descriptor_callback(uint8_t speed)
{
    (void)speed;

    return device_quality_descriptor;
}

static const uint8_t *other_speed_config_descriptor_callback(uint8_t speed)
{
    if (speed == USB_SPEED_HIGH) {
        return other_speed_config_descriptor_hs;
    } else if (speed == USB_SPEED_FULL) {
        return other_speed_config_descriptor_fs;
    } else {
        return NULL;
    }
}

static const char *string_descriptor_callback(uint8_t speed, uint8_t index)
{
    (void)speed;

    if (index >= (sizeof(string_descriptors) / sizeof(char *))) {
        return NULL;
    }
    return string_descriptors[index];
}

const struct usb_descriptor cdc_descriptor = {
    .device_descriptor_callback = device_descriptor_callback,
    .config_descriptor_callback = config_descriptor_callback,
    .device_quality_descriptor_callback = device_quality_descriptor_callback,
    .other_speed_descriptor_callback = other_speed_config_descriptor_callback,
    .string_descriptor_callback = string_descriptor_callback,
};


static struct cdc_line_coding s_line_coding;
static volatile bool ep_tx_busy_flag;
static volatile bool usb_connect_flag = false;

uint8_t *usbd_get_write_buffer_ptr(uint8_t index)
{

	if(index >= USB_WRITE_BUFFER_LEN)
	{
		return NULL;
	}

	return (uint8_t*)&ring_write_buffer[index][0];
		
}

uint8_t *usbd_get_read_buffer_ptr(void)
{

    //return (uint8_t*)&ring_read_buffer[usb_read_ring.write_index][0];
	return (uint8_t*)&ring_read_buffer[s_rqueue.hwTail/sizeof(usb_data_cache_t)][0];
}

bool usbd_is_tx_busy(void)
{
	//FIXME:
	//return false;
    return ep_tx_busy_flag;
}

void usbd_set_tx_busy(void)
{
    ep_tx_busy_flag = true;
}

static void usbd_event_handler(uint8_t busid, uint8_t event)
{
    switch (event) {
    case USBD_EVENT_RESET:
		ep_tx_busy_flag = false;
        break;
    case USBD_EVENT_CONNECTED:
		ep_tx_busy_flag = false;
        break;
    case USBD_EVENT_DISCONNECTED:
		ep_tx_busy_flag = false;
        break;
    case USBD_EVENT_RESUME:
		ep_tx_busy_flag = false;
        break;
    case USBD_EVENT_SUSPEND:

		ep_tx_busy_flag = false;

		//DONE:api operation (event triggle)
		usb_connect_flag = false;
		
		//reset the queue
		reset_queue(&s_rqueue);
		
        break;
    case USBD_EVENT_CONFIGURED:
        /* setup first out ep read transfer */
		usb_connect_flag = true;
        usbd_ep_start_read(busid, CDC_OUT_EP, usbd_get_read_buffer_ptr(), usbd_get_ep_mps(busid, CDC_OUT_EP));
        break;
    case USBD_EVENT_SET_REMOTE_WAKEUP:
        break;
    case USBD_EVENT_CLR_REMOTE_WAKEUP:
        break;

    default:
        break;
    }
}


void usbd_cdc_acm_bulk_out(uint8_t busid, uint8_t ep, uint32_t nbytes)
{
    
    (void)busid;
    (void)ep;
    //remain one space for cache ;avoid overwriting data before handle
    //if(misc_ringbuf_get_space_size(&usb_read_ring) > 2)
    //{
    if(get_queue_available_count(&s_rqueue) > (2*sizeof(usb_data_cache_t)))
    {
		//FIXME: if the wl_queue wrong
        //push in ring buffer
        //misc_ringbuf_push(&usb_read_ring, ring_read_buffer[usb_read_ring.write_index],nbytes);


		s_usb_cache.addr = (uint32_t)&ring_read_buffer[(s_rqueue.hwTail/sizeof(usb_data_cache_t))][0];
		s_usb_cache.length = nbytes;
		enqueue(&s_rqueue,&s_usb_cache,uint32_t,2);
 
        //open out ep
        usbd_ep_start_read(USB_BUS_ID, CDC_OUT_EP,\
                            usbd_get_read_buffer_ptr(),\
                            usbd_get_ep_mps(USB_BUS_ID, CDC_OUT_EP));
    }
    else 
    {
        //only one space,Suspend receiving

		//FIXME: if the wl_queue wrong
        //misc_ringbuf_push(&usb_read_ring, ring_read_buffer[usb_read_ring.write_index],nbytes);
		s_usb_cache.addr = (uint32_t)&ring_read_buffer[(s_rqueue.hwTail/sizeof(usb_data_cache_t))][0];
		s_usb_cache.length = nbytes;
		enqueue(&s_rqueue,&s_usb_cache,uint32_t,2);

        usb_driver_data.restart_flag = true;    
    }
    
}

void usbd_cdc_acm_bulk_in(uint8_t busid, uint8_t ep, uint32_t nbytes)
{
    if (((nbytes % usbd_get_ep_mps(busid, ep)) == 0) && nbytes) {
        /* send zlp */
        usbd_ep_start_write(busid, ep, NULL, 0);
    } else {
        ep_tx_busy_flag = false;
    }
}

/*!< endpoint call back */
struct usbd_endpoint cdc_out_ep = {
    .ep_addr = CDC_OUT_EP,
    .ep_cb = usbd_cdc_acm_bulk_out
};

struct usbd_endpoint cdc_in_ep = {
    .ep_addr = CDC_IN_EP,
    .ep_cb = usbd_cdc_acm_bulk_in
};

/* function ------------------------------------------------------------------*/
struct usbd_interface intf0;
struct usbd_interface intf1;

void cdc_acm_init(uint8_t busid, uint32_t reg_base)
{
    usbd_desc_register(busid, &cdc_descriptor);
    usbd_add_interface(busid, usbd_cdc_acm_init_intf(busid, &intf0));
    usbd_add_interface(busid, usbd_cdc_acm_init_intf(busid, &intf1));
    usbd_add_endpoint(busid, &cdc_out_ep);
    usbd_add_endpoint(busid, &cdc_in_ep);

    usbd_initialize(busid, reg_base, usbd_event_handler);
}

void usbd_init_line_coding(struct cdc_line_coding *line_coding)
{
    s_line_coding.dwDTERate = line_coding->dwDTERate;
    s_line_coding.bDataBits = line_coding->bDataBits;
    s_line_coding.bParityType = line_coding->bParityType;
    s_line_coding.bCharFormat = line_coding->bCharFormat;
}

void usbd_cdc_acm_set_line_coding(uint8_t busid, uint8_t intf, struct cdc_line_coding *line_coding)
{
    (void)busid;
    (void)intf;

    s_line_coding.dwDTERate = line_coding->dwDTERate;
    s_line_coding.bDataBits = line_coding->bDataBits;
    s_line_coding.bParityType = line_coding->bParityType;
    s_line_coding.bCharFormat = line_coding->bCharFormat;
}

void usbd_cdc_acm_get_line_coding(uint8_t busid, uint8_t intf, struct cdc_line_coding *line_coding)
{
    (void)busid;
    (void)intf;

    line_coding->dwDTERate = s_line_coding.dwDTERate;
    line_coding->bDataBits = s_line_coding.bDataBits;
    line_coding->bParityType = s_line_coding.bParityType;
    line_coding->bCharFormat = s_line_coding.bCharFormat;
}


int16_t drv_usb_init(void)
{
    /* USB0_ID */
    HPM_IOC->PAD[IOC_PAD_PF22].FUNC_CTL = IOC_PF22_FUNC_CTL_USB0_ID;
    /* USB0_OC */
    HPM_IOC->PAD[IOC_PAD_PF23].FUNC_CTL = IOC_PF23_FUNC_CTL_USB0_OC;
    /* USB0_PWR */
    HPM_IOC->PAD[IOC_PAD_PF19].FUNC_CTL = IOC_PF19_FUNC_CTL_USB0_PWR;

    usb_hcd_set_power_ctrl_polarity(HPM_USB0, true);
    /* Wait USB_PWR pin control vbus power stable. Time depend on decoupling capacitor, you can decrease or increase this time */
    board_delay_ms(100);
    intc_set_irq_priority(CONFIG_HPM_USBD_IRQn, MISC_USB_IRQ_PRIORITY);
    cdc_acm_init(USB_BUS_ID, CONFIG_HPM_USBD_BASE);
	
	//FIXME: if the wl_queue wrong
	//misc_ringbuf_init(&usb_read_ring,cmd_pool,length_pool,RING_BUFFER_DEPTH);
	//misc_ringbuf_init(&usb_write_ring,write_pool,wlength_pool,RING_BUFFER_DEPTH);
	queue_init(&s_rqueue, s_fifo_buffer, sizeof(s_fifo_buffer),true);

    hal_usb_register(&usb_dev,usb_name, &_ops,&usb_driver_data);

  return SERVO_OK;

}
MISC_INIT_DEVICE_EXPORT(drv_usb_init);


static int16_t _open_read_ep(hal_usb_t * const me)
{
	(void)me;
	usbd_ep_start_read(USB_BUS_ID, CDC_OUT_EP, usbd_get_read_buffer_ptr(), usbd_get_ep_mps(USB_BUS_ID, CDC_OUT_EP));

	return SERVO_OK;
}

static bool    _data_is_ready(hal_usb_t * const me)
{
	drv_usb_data_t *m_drv = (drv_usb_data_t *)me->base.driver_data;
	
	//FIXME: if the wl_queue wrong
	//if(misc_ringbuf_get_data_size(m_drv->r_ring) > 0)
	//{
	//	return true;
	//}
	if(!is_queue_empty(m_drv->r_queue))
	{
		return true;
	}
	return false;

}

static int16_t _get_read_data_ptr(hal_usb_t * const me,uint8_t **data,uint32_t *len)
{
	drv_usb_data_t *m_drv = (drv_usb_data_t *)me->base.driver_data;

	//get the data from ring buffer
	
	//FIXME: if the wl_queue wrong
	//misc_ringbuf_pop(m_drv->r_ring,data,len);

	dequeue(&s_rqueue,&s_usb_dcache,uint32_t,2); 
	*data = (uint8_t *)s_usb_dcache.addr;
	*len  = s_usb_dcache.length;

	//if the buffer have only one space we need open recieve after read
	if(m_drv->restart_flag)
	{
		usbd_ep_start_read(USB_BUS_ID, CDC_OUT_EP,\
						  usbd_get_read_buffer_ptr(),\
						  usbd_get_ep_mps(USB_BUS_ID, CDC_OUT_EP));
		//reset states
		m_drv->restart_flag = false;
	}

	return SERVO_OK;
}

static int16_t _get_write_ptr(hal_usb_t * const me,uint8_t **data,uint32_t *len,uint8_t type)
{
	(void)me;
	*data = usbd_get_write_buffer_ptr(type);
	*len  = DRV_BUFFER_SIZE;

	return SERVO_OK;
}

static bool    _get_write_status(hal_usb_t * const me)
{
	(void)me;
	return ep_tx_busy_flag;
}

static bool _get_usb_connect_status(hal_usb_t * const me)
{
	(void)me;
	return usb_connect_flag;
}

static int16_t _write_data(hal_usb_t * const me,uint8_t *data,uint32_t len)
{
	drv_usb_data_t *m_drv = (drv_usb_data_t *)me->base.driver_data;

	//push data in ring buffer
	//misc_ringbuf_push(m_drv->w_ring, data,len);
	(void)m_drv;

	if (usb_device_is_configured(USB_BUS_ID)) 
	{
		if (!usbd_is_tx_busy()) 
		{

			usbd_set_tx_busy();
			usbd_ep_start_write(USB_BUS_ID, CDC_IN_EP, data, len); 

			//while (usbd_is_tx_busy()) 
			//{
			//	;
			//}		  
			return SERVO_OK;      
		}
	}

	return SERVO_NG;
}


//static int16_t _push_data(hal_usb_t * const me,uint8_t *data,uint32_t len)
//{
//	drv_usb_data_t *m_drv = (drv_usb_data_t *)me->base.driver_data;

//	//push data in ring buffer
//	return misc_ringbuf_push(m_drv->w_ring, data,len);

//}

//static int16_t _send(hal_usb_t * const me)
//{
//	drv_usb_data_t *m_drv = (drv_usb_data_t *)me->base.driver_data;
//	uint8_t *wdata;
//	uint32_t wlen;

//	if (usb_device_is_configured(USB_BUS_ID)) 
//	{
//		if (!usbd_is_tx_busy()) 
//		{
//			//get data for ring buffer
//			if(misc_ringbuf_pop(m_drv->w_ring, &wdata, &wlen) == SERVO_OK)
//			{
//				usbd_set_tx_busy();
//				usbd_ep_start_write(USB_BUS_ID, CDC_IN_EP, wdata, wlen);   
//			}
//			return SERVO_OK;      
//		}
//	}
//	return SERVO_NG;

//}















