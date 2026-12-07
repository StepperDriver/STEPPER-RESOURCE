#include "hal_predrive.h"
#include "misc_assert.h"

MISC_DEFINE_THIS_MODULE("HAL_PREDRIVE")

int16_t hal_predrive_register(hal_predrive_t * const me, const char *name,
                        const hal_predrive_ops_t *ops, void *driver_data)
{

	MISC_ASSERT(me != NULL);
	MISC_ASSERT(name != NULL);
	MISC_ASSERT(ops != NULL);


	int16_t rtn = SERVO_OK;

	hal_device_attr_t attr =
	{
		.name = (char *)name,

		.type = HAL_DEVICE_PREDRV,
	};

	//register to base object
	rtn = hal_device_register(&me->base, &attr,driver_data);
	
	//set operation code
	me->ops = ops;
	

	return rtn;
}

int16_t hal_predrive_enable(hal_device_t *m_device , bool enable)
{
	MISC_ASSERT(m_device != NULL);

	hal_predrive_t *m_predrv = (hal_predrive_t *)m_device;
	
    if(m_predrv->ops->enable != NULL)
    {
        return m_predrv->ops->enable(m_predrv,enable);
    }
    else 
    {
        return SERVO_NG;
    }
	
}

int16_t hal_predrive_read_reg(hal_device_t *m_device , uint8_t addr,uint16_t* data)
{
	MISC_ASSERT(m_device != NULL);
	MISC_ASSERT(addr<PREDRV_ADDR_MAX);
	MISC_ASSERT(data     != NULL);

	int16_t rtn = SERVO_OK;

	hal_predrive_t *m_predrv = (hal_predrive_t *)m_device;

    if(m_predrv->ops->wr != NULL)
    {
    	uint16_t cmd = (1 << PREDRV_WR_BIT_SHIFT) |\
    				   ((addr & PREDRV_ADDR_MASK) << PREDRV_ADDR_SHIFT) |\
    				   ((0xFFFF & PREDRV_DATA_MASK) << 0);

    	uint8_t wbuf[2] = {((cmd & 0xFF00) >> 8),(cmd & 0xFF)};
    	uint8_t rbuf[2];

        
        m_predrv->ops->cs(m_predrv,0);

    	rtn = m_predrv->ops->wr(m_predrv,(uint8_t *)wbuf,2,(uint8_t *)rbuf,2);

        m_predrv->ops->cs(m_predrv,1);

    	*data = ((rbuf[0] << 8) | rbuf[1]);
        
        return rtn;
    }
    else 
    {
        *data = 0xFFFF;
        return SERVO_NG;
    }

}


int16_t hal_predrive_write_reg(hal_device_t *m_device , uint8_t addr,uint16_t* data)
{
	MISC_ASSERT(m_device != NULL);
	MISC_ASSERT(addr<PREDRV_ADDR_MAX);
	MISC_ASSERT(data     != NULL);

	int16_t rtn = SERVO_OK;
	hal_predrive_t *m_predrv = (hal_predrive_t *)m_device;

    if(m_predrv->ops->wr != NULL)
    {
    	uint16_t cmd = (0 << PREDRV_WR_BIT_SHIFT) |\
    				   ((addr & PREDRV_ADDR_MASK) << PREDRV_ADDR_SHIFT) |\
    				   (((*data) & PREDRV_DATA_MASK) << 0);

    	uint8_t wbuf[2] = {((cmd &0xFF00) >> 8),(cmd & 0xFF)};
    	uint8_t rbuf[2];

        m_predrv->ops->cs(m_predrv,0);

    	rtn = m_predrv->ops->wr(m_predrv,(uint8_t *)wbuf,2,(uint8_t *)rbuf,2);

        m_predrv->ops->cs(m_predrv,1);

        return rtn;
    }
    else 
    {
        return SERVO_NG;
    }

}