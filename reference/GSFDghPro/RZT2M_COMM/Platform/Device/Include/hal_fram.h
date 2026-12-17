/*****************************************************************
File:        hal_fram.h
Summary:     fram peripheral abstraction layer
Autor:       zhang.dechong
Date:        2024/9/6
Amendment record:
*****************************************************************/
#ifndef __HAL_FRAM_H
#define __HAL_FRAM_H

#include "hal_device.h"
#include "misc_config.h"
#include "misc_fsm.h"

#ifdef __cplusplus
extern "C" {
#endif


/*
 * all defined supported command
 */
#ifndef	FRAM_CMD_WREN
#define FRAM_CMD_WREN	(0x06)		//write enable
#endif

#ifndef	FRAM_CMD_WRDI
#define FRAM_CMD_WRDI	(0x04)		//write disable
#endif

#ifndef	FRAM_CMD_RDSR
#define FRAM_CMD_RDSR	(0x05)		//read status register
#endif

#ifndef	FRAM_CMD_WRSR
#define FRAM_CMD_WRSR	(0x01)		//write status register
#endif

#ifndef	FRAM_CMD_READ
#define  FRAM_CMD_READ	(0x03)		//read data from array at normal read mode
#endif

#ifndef	FRAM_CMD_WRITE
#define FRAM_CMD_WRITE	(0x02)		//Write Data to Memory Array
#endif

/*
 * some defined
 */
#define FRAM_MAX_ADDR               (0x20000UL)
#define FRAM_AXIS_CHUNK_SIZE        (0x1000U)
#define FRAM_READ_ERROR_CODE_ID     (0x5555)
#define FRAM_AXIS_CHUNK_MAX_NUM     (0x08)
#define FRAM_OPERATE_RANDOM         (0xDC)

#if (MISC_HAL_FRAM_NON_BLOCKING_WRITE == 1)

#ifndef HAL_FRAM_IDLE
#define HAL_FRAM_IDLE	(0)
#endif

#ifndef HAL_FRAM_BUSY
#define HAL_FRAM_BUSY	(1)
#endif

enum 
{
	HAL_FRAM_EVENT_1 = MISC_FSM_EVENT_USER + 0,
	HAL_FRAM_EVENT_2 = MISC_FSM_EVENT_USER + 1,
	HAL_FRAM_EVENT_3 = MISC_FSM_EVENT_USER + 2,
	HAL_FRAM_EVENT_4 = MISC_FSM_EVENT_USER + 3,

};

#endif

/**
 * status register bits
 */
enum 
{
    FRAM_STATUS_REGISTER_BUSY	= (1 << 0),                  /**< busing */
    FRAM_STATUS_REGISTER_WEL	= (1 << 1),                   /**< write enable latch */
};

typedef struct hal_fram_desc
{

	uint32_t capacity;                          /**< fram capacity [unit:bytes] */ 
	uint32_t page_bytes;						/**< fram page [unit:bytes] */ 
	uint32_t page_delay;						/**< fram page write interval [unit:ms]*/

}hal_fram_desc_t;


typedef struct hal_fram
{

    hal_device_t base;							/**< device */ 			
    
    const struct hal_fram_ops *ops;				/**< fram driver operation function */ 

	hal_fram_desc_t *desc;
	uint8_t addr_bytes;							/**< num of fram addressing */

	uint64_t time_ex;							//next exit time
	uint32_t delay_cnt;							//count		

#if (MISC_HAL_FRAM_NON_BLOCKING_WRITE == 1)
	
	misc_fsm_t			fsm;			//FSM
	
	misc_fsm_state_t	idle_state;		//the e2prom is idle 
	misc_fsm_state_t	write_state;	//write data into e2
	misc_fsm_state_t	wait_state;		//wait the e2 write done

	uint32_t page_start;				//first page remain bytes
	uint32_t page_end;					//bytes of the last page need write 
	uint32_t page_con;					//The number of consecutive pages
	
	uint32_t addr;						//the address to be wrote
	uint32_t len;						//the length to be wrote
	uint8_t *buf_pointer;				//the data pointer
	uint8_t *buf_start;					//write start address

#endif

}hal_fram_t;
  
typedef struct hal_fram_ops
{

	int16_t(*cs)(hal_fram_t *const me,bool level);
	int16_t(*wr)(hal_fram_t *const me,const uint8_t *wbuf,uint32_t wlen,uint8_t *rbuf,uint32_t rlen);
	uint64_t(*get_time)(hal_fram_t *const me);//return ms
  
}hal_fram_ops_t;


int16_t hal_fram_register(hal_fram_t * const me, const char *name, hal_fram_desc_t *m_desc,
								const hal_fram_ops_t *ops,void *driver_data);

int16_t hal_fram_read(hal_device_t *m_device,uint32_t addr,uint8_t *buf,uint32_t len,uint16_t axis);
int16_t hal_fram_write(hal_device_t *m_device,uint32_t addr,uint8_t *buf,uint32_t len,uint16_t axis);

#if (MISC_HAL_FRAM_NON_BLOCKING_WRITE == 1)
	
int16_t hal_fram_write_non_blocking(hal_device_t *m_device,uint32_t addr,uint8_t *buf,uint32_t len,uint16_t axis);
int16_t hal_fram_status(hal_device_t *m_device,uint8_t *status);
int16_t hal_fram_fsm_task(hal_device_t *m_device);


#endif


#ifdef __cplusplus
}
#endif

#endif
