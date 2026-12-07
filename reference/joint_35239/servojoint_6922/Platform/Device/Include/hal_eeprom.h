/*****************************************************************
File:        hal_eeprom.h
Summary:     eeprom peripheral abstraction layer
Autor:       zhang.dechong
Date:        2024/12/17
Amendment record:
*****************************************************************/
#ifndef __HAL_EEPROM_H
#define __HAL_EEPROM_H

#include "hal_device.h"
#include "misc_config.h"
#include "misc_fsm.h"

#ifdef __cplusplus
extern "C" {
#endif


typedef struct hal_eeprom_desc
{
    uint8_t  addr;                              /**< eeprom device address */ 
	uint32_t capacity;                          /**< eeprom capacity [unit:bytes] */ 
	uint32_t page_bytes;						/**< eeprom page     [unit:bytes] */ 
	uint32_t page_delay;						/**< eeprom page write interval [unit:ms]*/

}hal_eeprom_desc_t;


typedef struct hal_eeprom
{

    hal_device_t base;							/**< device */ 			
    
    struct hal_eeprom_ops *ops;             /**< fram driver operation function */ 

	hal_eeprom_desc_t *desc;
	uint8_t addr_bytes;							/**< num of fram addressing */

	uint64_t time_ex;							/**< next exit time */
	uint32_t delay_cnt;							/**< count */		



}hal_eeprom_t;
  
typedef struct hal_eeprom_ops
{
    
    int16_t(*write)(hal_eeprom_t *me,uint8_t*addr,uint8_t addr_byte,uint8_t*p_data,uint32_t length);
    int16_t(*read)(hal_eeprom_t *me,uint8_t*addr,uint8_t addr_byte,uint8_t*p_data,uint32_t length);
	uint64_t(*get_time)(hal_eeprom_t *me);//return ms
  
}hal_eeprom_ops_t;


int16_t hal_eeprom_register(hal_eeprom_t * const me, const char *name, hal_eeprom_desc_t *m_desc,
								 hal_eeprom_ops_t *ops,void *driver_data);

int16_t hal_eeprom_read(hal_device_t *m_device,uint32_t addr,uint8_t *buf,uint32_t len,uint16_t axis);
int16_t hal_eeprom_write(hal_device_t *m_device,uint32_t addr,uint8_t *buf,uint32_t len,uint16_t axis);




#ifdef __cplusplus
}
#endif

#endif