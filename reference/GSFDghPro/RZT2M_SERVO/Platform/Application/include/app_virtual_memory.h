/**
 * @file    app_virtual_memory.h
 * @brief   appication for virtual memory mapping
 * @author  zhang.dechong(zhang.dechong@googoltech.com)
 * @date    2025-09-23
 * 
 * @attention
 * All rights reserved.</center></h2>
 *
 */

#ifndef __APP_VIRTUAL_MEMORY_H
#define __APP_VIRTUAL_MEMORY_H

#include "misc_basic.h"
#include "misc_config.h"

#ifdef __cplusplus
extern "C" {
#endif // DEBUG





typedef struct flash_region_head
{
	uint32_t len;				//the length of region data
	uint16_t data_check;		//modbus crc
	uint16_t head_check;		//modbus crc
}flash_region_head_t;


//span_next value macros (see app_virtual_get_actual_address span logic)
#define VIRTUAL_MEM_SPAN_NONE    (0U)
#define VIRTUAL_MEM_SPAN_NEXT    (1U)

typedef struct {
    uint8_t  v_index;         // virtual Index
    uint32_t act_start_addr;  // act addr
    uint32_t act_max_len;     // act len
    uint8_t  span_next;       //span flag: allow len to extend into physically-contiguous v_index+1 region
} virtual_mem_block_t;


typedef struct {
    const virtual_mem_block_t *blocks;  // mem pointer
    uint8_t block_count;                // max memory
} virtual_mem_type_map_t;


//0xF_FF_FFFFF
//0xT_IN_OFFSET
//T:memory type
//IN:index
//offset: offset address

#define MEMORY_GET_VIRTUAL_TYPE(x)     (((x)&0xF0000000) >> 28)
#define MEMORY_GET_VIRTUAL_INDEX(x)    (((x)&0x0FF00000) >> 20)
#define MEMORY_GET_VIRTUAL_OFFSET(x)   (((x)&0x000FFFFF) >> 0)



typedef struct virtual_memory_ops
{

	int16_t(*mem_read)(uint32_t addr, uint8_t *data,uint32_t len);
	int16_t(*mem_write)(uint32_t addr, const uint8_t *data,uint32_t len);

}virtual_memory_ops_t;






int16_t app_virtual_memory_write(uint32_t addr,uint8_t *data,uint32_t len);
int16_t app_virtual_memory_read(uint32_t addr,uint8_t *data,uint32_t len);
int16_t app_virtual_memory_get_head(uint32_t addr,flash_region_head_t *m_head);
int16_t app_virtual_get_actual_address(uint32_t v_addr,uint32_t *act_addr,uint32_t *act_len);


#ifdef __cplusplus
}
#endif // DEBUG


#endif // !__APP_VIRTUAL_MEMORY_H
