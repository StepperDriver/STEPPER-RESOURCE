#include "app_virtual_memory.h"
#include "hal_interface.h"
#include "misc_crc_cal.h"


//flash
static int16_t _mem_flash_read(uint32_t addr, uint8_t *data,uint32_t len);
static int16_t _mem_flash_write(uint32_t addr, const uint8_t *data,uint32_t len);

//fram
static int16_t _mem_fram_read(uint32_t addr, uint8_t *data,uint32_t len);
static int16_t _mem_fram_write(uint32_t addr, const uint8_t *data,uint32_t len);


//static int16_t _get_actual_address(uint32_t v_addr,uint32_t *act_addr,uint32_t *act_len);

static uint32_t _virtual_memory_mapping[][APP_VIRTUAL_ADDRESS_MAX_BLOCK] = 
{
    {0},
    {0x253000,0x253400,0x29e000},
    {0x000000,0x000080,0x004080,0x008040,0x00C040,0x010000},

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
    {
        .mem_read = _mem_fram_read,
        .mem_write = _mem_fram_write,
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

    if(_mem_ops[v_type].mem_write != NULL)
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

    if(_mem_ops[v_type].mem_read != NULL)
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
    
    if(v_type > MISC_ARRAY_NUM(_mem_ops))
    {
        return SERVO_NG;
    }
    //limit
    if(v_index > (APP_VIRTUAL_ADDRESS_MAX_BLOCK - 2))
    {
        return SERVO_NG;
    }
    
  
    *act_addr = _virtual_memory_mapping[v_type][v_index] + v_offset;
    
    if((*act_addr) >= _virtual_memory_mapping[v_type][v_index + 1])
    {
        return SERVO_NG;
    }
    
    *act_len = _virtual_memory_mapping[v_type][v_index + 1] - (*act_addr);
  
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








