#include "hal_eeprom.h"
#include "misc_assert.h"



MISC_DEFINE_THIS_MODULE("HAL_EEPROM")


static hal_eeprom_desc_t _default_desc = 
{
    .addr       = 0x50,
	.capacity   = 0x800,
	.page_bytes = 16,
	.page_delay = 1,    //1ms
	
};



int16_t hal_eeprom_register(hal_eeprom_t * const me, const char *name, hal_eeprom_desc_t *m_desc,
                         hal_eeprom_ops_t *ops,void *driver_data)
{
	MISC_ASSERT(me   != NULL);
	MISC_ASSERT(name != NULL);
	MISC_ASSERT(ops  != NULL);

	int16_t rtn = SERVO_OK;

	hal_device_attr_t attr =
	{
		.name = (char *)name,

		.type = HAL_DEVICE_EEPROM,
	};

	//register to base object
	rtn = hal_device_register(&me->base, &attr,driver_data);

	if(m_desc != NULL)
	{
		me->desc = m_desc;
		if(me->desc->capacity > (1L << 24))
		{
			me->addr_bytes = 4;
		}
		else if(me->desc->capacity > (1L << 16))
		{
			me->addr_bytes = 3;
		}
		else if(me->desc->capacity > (1L << 8))
		{
			me->addr_bytes = 2;
		}
		else 
		{
			me->addr_bytes = 1;
		}
	}
	else 
	{
		me->desc = &_default_desc;
		me->addr_bytes = 3;
	}	

	me->ops = ops;


	return rtn;
}



//for blocking write
static int16_t _eeprom_write_bytes(hal_eeprom_t *m_eeprom,uint32_t addr,uint8_t *buf,uint32_t len)
{
	int16_t rtn = SERVO_OK;
	uint8_t cmd[5]  = {0};
	uint8_t cmd_len = 0;


	//get address and put into buffer
	for(uint8_t i= 0;i < m_eeprom->addr_bytes;i++)
	{
		cmd[cmd_len] = (addr >> (i << 3)) & 0xFF;
		cmd_len++;
	}

	//write cmd & address
    if(m_eeprom->ops->write != NULL)
    {
        rtn = m_eeprom->ops->write(m_eeprom,cmd,m_eeprom->addr_bytes,buf,len);
    }
    else 
    {
        return SERVO_NG;
    }

    m_eeprom->delay_cnt = 0;
	do
	{
		//blocking
		if(m_eeprom->ops->get_time != NULL)
		{
			m_eeprom->time_ex = m_eeprom->ops->get_time(m_eeprom) + m_eeprom->desc->page_delay;

			while (m_eeprom->ops->get_time(m_eeprom) < m_eeprom->time_ex) 
			{
				m_eeprom->delay_cnt++;
			} 
		}
		else 
		{
			m_eeprom->delay_cnt++;
		}

	}while(m_eeprom->delay_cnt < m_eeprom->desc->page_delay);
	

	return rtn;
}


int16_t hal_eeprom_write(hal_device_t *m_device,uint32_t addr,uint8_t *buf,uint32_t len,uint16_t axis)
{
    (void)axis;
	//parameters check
	if(0 == len)
	{
		return SERVO_OK;
	}

	MISC_ASSERT(m_device != NULL);
	MISC_ASSERT(buf      != NULL);
	int16_t rtn = SERVO_OK;
	uint32_t offset = addr;

	hal_eeprom_t *m_eeprom = (hal_eeprom_t *)m_device;
	
	
	//check address offset range
	if((offset + len) > (m_eeprom->desc->capacity))
	{
		return SERVO_NG;
	}

    //eeprom for overpage
    uint32_t page_start = m_eeprom->desc->page_bytes - addr % m_eeprom->desc->page_bytes;
    uint32_t page_end   = (len - page_start) % m_eeprom->desc->page_bytes;
    uint32_t page_con   = (len - page_start - page_end) / m_eeprom->desc->page_bytes;

    if(page_start >= len)
    {

        rtn = _eeprom_write_bytes(m_eeprom, offset, buf,len);
    }
    else 
    {
        
        //write page start
        rtn = _eeprom_write_bytes(m_eeprom, offset, buf,page_start);

        //update addr and data pointer
        offset += page_start;
        buf    += page_start;

        for (uint8_t i = 0;i < page_con; i++) 
        {
            //write page
            rtn = _eeprom_write_bytes(m_eeprom, offset, buf,m_eeprom->desc->page_bytes);
            //next page
            offset += m_eeprom->desc->page_bytes;
            buf    += m_eeprom->desc->page_bytes;

        }

        if(0 != page_end)
        {
            //write remain
            rtn = _eeprom_write_bytes(m_eeprom, offset, buf,page_end);
        }
    
    }
	
	return rtn;
	
}


int16_t hal_eeprom_read(hal_device_t *m_device,uint32_t addr,uint8_t *buf,uint32_t len,uint16_t axis)
{
    (void)axis;
	//parameters check
	if(0 == len)
	{
		return SERVO_OK;
	}

	MISC_ASSERT(m_device != NULL);
	MISC_ASSERT(buf      != NULL);

	int16_t rtn = SERVO_OK;
	hal_eeprom_t *m_eeprom = (hal_eeprom_t *)m_device;
	uint32_t offset;
    offset = addr;
	uint8_t cmd[5]  = {0};
	uint8_t cmd_len = 0;

	
	//check address offset range
	if((offset + len) > (m_eeprom->desc->capacity))
	{
		return SERVO_NG;
	}

	//get address and put into buffer
	for(uint8_t i= 0;i < m_eeprom->addr_bytes;i++)
	{
		cmd[cmd_len] = (addr >> (i << 3)) & 0xFF;
		cmd_len++;
	}
	//write cmd & address
    if(m_eeprom->ops->read != NULL)
    {
        rtn = m_eeprom->ops->read(m_eeprom,cmd,m_eeprom->addr_bytes,buf,len);
    }
    else 
    {
        return SERVO_NG;
    }

	return rtn;
}



