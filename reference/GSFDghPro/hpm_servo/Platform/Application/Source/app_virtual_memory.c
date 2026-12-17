#include "app_virtual_memory.h"
#include "hal_interface.h"
#include "misc_crc_cal.h"



static int16_t _mem_flash_read(uint32_t addr, uint8_t *data,uint32_t len);
static int16_t _mem_flash_write(uint32_t addr, const uint8_t *data,uint32_t len);



//static int16_t _get_actual_address(uint32_t v_addr,uint32_t *act_addr,uint32_t *act_len);

//static uint32_t _virtual_memory_mapping[][APP_VIRTUAL_ADDRESS_MAX_BLOCK] = 
//{
//    {0},
//    {,,FLASH_RESERVED},

//};

// Type 1: Flash regions
static const virtual_mem_block_t _flash_mapping[] = {
    {0x00,WAVE_RECORD_INFO_ADDR, RECORD_INFO_SIZE, VIRTUAL_MEM_SPAN_NONE},
    {0x01,WAVE_RECORD_DATA_ADDR, WAVE_RECORD_SIZE, VIRTUAL_MEM_SPAN_NONE},

    {0x80,FLASH_USER_XML_ADDR, FLASH_USER_XML_SIZE, VIRTUAL_MEM_SPAN_NONE},
    {0x82,FLASH_ADDR_BASE, FLASH_BOOT_USER_SIZE+FLASH_BOOT_HEADER_SIZE+FLASH_NORCFG_OPTION_SIZE+FLASH_EXIP_INFO_SIZE, VIRTUAL_MEM_SPAN_NONE},
    {0x84,FLASH_USER_APP0_BK_ADDR, FLASH_USER_APP0_BKSIZE, VIRTUAL_MEM_SPAN_NONE},
    {0x85,FLASH_USER_APP0_ADDR, FLASH_USER_APP0_SIZE, VIRTUAL_MEM_SPAN_NONE},
    {0x88,FLASH_USER_APP1_BK_ADDR, FLASH_USER_APP1_BKSIZE, VIRTUAL_MEM_SPAN_NONE},
    {0x89,FLASH_USER_APP1_ADDR, FLASH_USER_APP1_SIZE, VIRTUAL_MEM_SPAN_NONE},

};


static const virtual_mem_type_map_t _virtual_memory_mapping[] = {
    {NULL, 0},                                        // Type 0: rsvd
    {_flash_mapping, MISC_ARRAY_NUM(_flash_mapping)}, // Type 1: Flash

};


static virtual_memory_ops_t _mem_ops[] = 
{

    { 
        .mem_read = NULL,
        .mem_write = NULL,
    },
    { 
        .mem_read = _mem_flash_read,
        .mem_write = _mem_flash_write,
    },

};



 /**
 * write data
 *
 * @param addr virtual address
 * @param data write data pointer
 * @param len  write size
 *
 * @return result
 */
int16_t app_virtual_memory_write(uint32_t addr,uint8_t *data,uint32_t len)
{
    int16_t rtn = SERVO_OK;
    uint8_t v_type = MEMORY_GET_VIRTUAL_TYPE(addr);
    uint32_t act_addr = 0,act_len = 0;

    rtn = app_virtual_get_actual_address(addr,&act_addr,&act_len);

    if(rtn != SERVO_OK)
    {
        goto _exit;
    }

    if(len > act_len)
    {
        rtn = SERVO_NG;
        goto _exit;
    }

    if(v_type < MISC_ARRAY_NUM(_mem_ops) && _mem_ops[v_type].mem_write != NULL)
    {
        rtn = _mem_ops[v_type].mem_write(act_addr,data,len);
    }
    else 
    {
        rtn = SERVO_NG;
    }

_exit:
    return rtn;
}

 /**
 * read data
 *
 * @param addr virtual address
 * @param data read data pointer
 * @param len  read size
 *
 * @return result
 */
int16_t app_virtual_memory_read(uint32_t addr,uint8_t *data,uint32_t len)
{
    int16_t rtn = SERVO_OK;
    uint8_t v_type = MEMORY_GET_VIRTUAL_TYPE(addr);
    uint32_t act_addr = 0,act_len = 0;

    rtn = app_virtual_get_actual_address(addr,&act_addr,&act_len);

    if(rtn != SERVO_OK)
    {
        goto _exit;
    }

    if(len > act_len)
    {
        rtn = SERVO_NG;
        goto _exit;
    }

    if(v_type < MISC_ARRAY_NUM(_mem_ops) && _mem_ops[v_type].mem_read != NULL)
    {
        rtn = _mem_ops[v_type].mem_read(act_addr,data,len);
    }
    else 
    {
        rtn = SERVO_NG;
    }

_exit:
    return rtn;
}



int16_t app_virtual_memory_get_head(uint32_t addr,flash_region_head_t *m_head)
{
    int16_t rtn = SERVO_NG;

    rtn = app_virtual_memory_read(addr,(uint8_t*)m_head,sizeof(flash_region_head_t));

    if(rtn != SERVO_OK)
    {
        goto _exit;
    }

    rtn = crc16_check_code((uint8_t*)m_head,sizeof(flash_region_head_t),STORAGE_TYPE_LITTLE_ENDIAN);

_exit:
    return rtn;
}



//get actual address and Available length
int16_t app_virtual_get_actual_address(uint32_t v_addr,uint32_t *act_addr,uint32_t *act_len)
{
    uint8_t v_type    = MEMORY_GET_VIRTUAL_TYPE(v_addr);
    uint8_t v_index   = MEMORY_GET_VIRTUAL_INDEX(v_addr);
    uint32_t v_offset = MEMORY_GET_VIRTUAL_OFFSET(v_addr);
    
    if(v_type >= MISC_ARRAY_NUM(_virtual_memory_mapping))
    {
        return SERVO_NG;
    }

    const virtual_mem_type_map_t *type_map = &_virtual_memory_mapping[v_type];

    if((type_map->blocks == NULL) || (type_map->block_count == 0))
    {
        return SERVO_NG;
    }

    const virtual_mem_block_t *block = NULL;
    for (uint8_t i = 0; i < type_map->block_count; i++) 
    {
        if (type_map->blocks[i].v_index == v_index) 
        {
            block = &type_map->blocks[i];
            break; 
        }
    }

    if ((block == NULL) || (v_offset >= block->act_max_len)) 
    {
        return SERVO_NG;
    }
    
    *act_addr = block->act_start_addr + v_offset;
    *act_len  = block->act_max_len - v_offset;

    //拼区延伸: span_next 置位的区, 若存在物理紧邻(首址=本区尾)的 v_index+1 区,
    //可访问长度越过单区边界继续延伸——用于 DATA 超偏移域上限(20 位=1MB)
    {
        const virtual_mem_block_t *run = block;
        while (run->span_next != VIRTUAL_MEM_SPAN_NONE)
        {
            const virtual_mem_block_t *nxt = NULL;
            uint32_t run_end = run->act_start_addr + run->act_max_len;

            for (uint8_t i = 0; i < type_map->block_count; i++)
            {
                if ((type_map->blocks[i].v_index == (uint8_t)(run->v_index + 1U))
                        && (type_map->blocks[i].act_start_addr == run_end))
                {
                    nxt = &type_map->blocks[i];
                    break;
                }
            }

            if (nxt == NULL)
            {
                break;
            }

            run = nxt;
        }

        *act_len = (run->act_start_addr + run->act_max_len) - (block->act_start_addr + v_offset);
    }
  
    return SERVO_OK;
}




//flash read
static int16_t _mem_flash_read(uint32_t addr, uint8_t *data,uint32_t len)
{
    int16_t rtn = SERVO_OK;

    rtn = hal_sflash_read(gdev_group.p_flash,addr ,data,len);

    return rtn;
}


//flash write
static int16_t _mem_flash_write(uint32_t addr, const uint8_t *data,uint32_t len)
{
    int16_t rtn = SERVO_OK;

    rtn = hal_sflash_erase_write(gdev_group.p_flash,addr ,data,len);

    return rtn;
}










