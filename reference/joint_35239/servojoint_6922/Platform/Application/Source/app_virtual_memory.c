#include "app_virtual_memory.h"
#include "hal_interface.h"
#include "misc_crc_cal.h"


// Type 1: Flash regions
static const virtual_mem_block_t _flash_mapping[] = {
    {0,0x253000, 0x000400}, // Index 0:  [0x253000 - 0x253400)
    {1,0x253400, 0x04AC00}, // Index 1:  [0x253400 - 0x29E000)
};

// Type 2: FRAM regions
static const virtual_mem_block_t _fram_mapping[] = {
    {0,0x000000, 0x000080}, // Index 0:  [0x000000 - 0x000080)
    {1,0x000080, 0x004000}, // Index 1:  [0x000080 - 0x004080)
    {2,0x004080, 0x003FC0}, // Index 2:  [0x004080 - 0x008040)
    {3,0x008040, 0x004000}, // Index 3:  [0x008040 - 0x00C040)
    {4,0x00C040, 0x003FC0}, // Index 4:  [0x00C040 - 0x010000)
};


static const virtual_mem_type_map_t _virtual_memory_mapping[] = {
    {NULL, 0},                                        // Type 0: rsvd
    {_flash_mapping, MISC_ARRAY_NUM(_flash_mapping)}, // Type 1: Flash
    {_fram_mapping, MISC_ARRAY_NUM(_fram_mapping)},   // Type 2: FRAM
};

//flash
static int16_t _mem_flash_read(uint32_t addr, uint8_t *data,uint32_t len);
static int16_t _mem_flash_write(uint32_t addr, const uint8_t *data,uint32_t len);

//fram
static int16_t _mem_fram_read(uint32_t addr, uint8_t *data,uint32_t len);
static int16_t _mem_fram_write(uint32_t addr, const uint8_t *data,uint32_t len);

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
    {
        .mem_read = _mem_fram_read,
        .mem_write = _mem_fram_write,
    },
};

#if 1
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

#else

/**
 * write data
 *
 * @param addr virtual address
 * @param data write data pointer
 * @param len  write size
 *
 * @return result
 */
int16_t app_virtual_memory_write(uint32_t addr, uint8_t *data, uint32_t len)
{
    int16_t rtn = SERVO_OK;
    uint32_t current_v_addr = addr;
    uint32_t act_addr = 0, act_len = 0;
    uint32_t chunk_size = 0;

    while (len > 0)
    {
        uint8_t v_type = MEMORY_GET_VIRTUAL_TYPE(current_v_addr);

        rtn = app_virtual_get_actual_address(current_v_addr, &act_addr, &act_len);
        if(rtn != SERVO_OK)
        {
            return SERVO_NG;
        }

        chunk_size = (len > act_len) ? act_len : len;

        if(v_type < MISC_ARRAY_NUM(_mem_ops) && _mem_ops[v_type].mem_write != NULL)
        {
            rtn = _mem_ops[v_type].mem_write(act_addr, data, chunk_size);
            if(rtn != SERVO_OK) 
            {
                return rtn; 
            }
        }
        else 
        {
            return SERVO_NG;
        }

        len -= chunk_size;
        data += chunk_size;

        if (len > 0) 
        {
            uint8_t next_index = MEMORY_GET_VIRTUAL_INDEX(current_v_addr) + 1;
            current_v_addr = (v_type << 28) | (next_index << 20) | 0x000000;
        }
    }

    return SERVO_OK;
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
int16_t app_virtual_memory_read(uint32_t addr, uint8_t *data, uint32_t len)
{
    int16_t rtn = SERVO_OK;
    uint32_t current_v_addr = addr;
    uint32_t act_addr = 0, act_len = 0;
    uint32_t chunk_size = 0;

    while (len > 0)
    {
        uint8_t v_type = MEMORY_GET_VIRTUAL_TYPE(current_v_addr);

        rtn = app_virtual_get_actual_address(current_v_addr, &act_addr, &act_len);
        if(rtn != SERVO_OK)
        {
            return SERVO_NG; 
        }

        chunk_size = (len > act_len) ? act_len : len;

        if(v_type < MISC_ARRAY_NUM(_mem_ops) && _mem_ops[v_type].mem_read != NULL)
        {
            rtn = _mem_ops[v_type].mem_read(act_addr, data, chunk_size);
            if(rtn != SERVO_OK) 
            {
                return rtn; 
            }
        }
        else 
        {
            return SERVO_NG;
        }

        len -= chunk_size;
        data += chunk_size;

        if (len > 0) 
        {
            uint8_t next_index = MEMORY_GET_VIRTUAL_INDEX(current_v_addr) + 1;
            current_v_addr = (v_type << 28) | (next_index << 20) | 0x000000;
        }
    }

    return SERVO_OK;
}
#endif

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

//FRAM read
static int16_t _mem_fram_read(uint32_t addr, uint8_t *data,uint32_t len)
{
    int16_t rtn = SERVO_OK;
    rtn = hal_fram_read(gdev_group.p_fram,addr ,data,len,FRAM_OPERATE_RANDOM);
    return rtn;
}

static int16_t _mem_fram_write(uint32_t addr,const uint8_t *data,uint32_t len)
{
    int16_t rtn = SERVO_OK;
    rtn = hal_fram_write(gdev_group.p_fram,addr ,(uint8_t *)data,len,FRAM_OPERATE_RANDOM);
    return rtn;
}