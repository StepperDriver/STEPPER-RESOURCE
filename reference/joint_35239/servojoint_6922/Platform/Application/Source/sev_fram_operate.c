#include "sev_fram_operate.h"
#include "misc_config.h"
#include "hal_interface.h"

int16_t sev_param_write8(uint32_t m_offset, uint8_t *m_data,int16_t m_axis)
{
	uint32_t addr = 0;
	uint8_t rdata = 0;
	uint8_t  retry = 0;

	if(m_axis >= SERVO_AXIS_MAX_NUM)
	{
		return SERVO_NG;
	}
	else 
	{
		addr = m_axis * SERVO_AXIS_FRAM_CHUNK_SIZE +\
			   SERVO_AXIS_FRAM_PARAM_START +\
			   (m_offset << 2);
		do 
		{

			retry++;
#if (MISC_HAL_FRAM_NON_BLOCKING_WRITE == 1)
			hal_fram_write_non_blocking(gdev_group.p_fram,addr,(uint8_t*)m_data,1,FRAM_OPERATE_RANDOM);
#else
			hal_fram_write(gdev_group.p_fram,addr,(uint8_t*)m_data,1,FRAM_OPERATE_RANDOM);
#endif
			
			hal_fram_read(gdev_group.p_fram,addr,(uint8_t*)&rdata,1,FRAM_OPERATE_RANDOM);

		}while(((*m_data) != rdata) && (retry < 10));

	}

	return (retry >= 10)?SERVO_NG:SERVO_OK;

}

int16_t sev_param_write16(uint32_t m_offset, uint16_t *m_data,int16_t m_axis)
{
	uint32_t addr = 0;
	uint16_t rdata = 0;
	uint8_t  retry = 0;

	if(m_axis >= SERVO_AXIS_MAX_NUM)
	{
		return SERVO_NG;
	}
	else 
	{
		addr = m_axis * SERVO_AXIS_FRAM_CHUNK_SIZE +\
			   SERVO_AXIS_FRAM_PARAM_START +\
			   (m_offset << 2);
		do 
		{

			retry++;
#if (MISC_HAL_FRAM_NON_BLOCKING_WRITE == 1)
			hal_fram_write_non_blocking(gdev_group.p_fram,addr,(uint8_t*)m_data,2,FRAM_OPERATE_RANDOM);
#else
			hal_fram_write(gdev_group.p_fram,addr,(uint8_t*)m_data,2,FRAM_OPERATE_RANDOM);
#endif
			hal_fram_read(gdev_group.p_fram,addr,(uint8_t*)&rdata,2,FRAM_OPERATE_RANDOM);

		}while(((*m_data) != rdata) && (retry < 10));

	}
	return (retry >= 10)?SERVO_NG:SERVO_OK;
}



int16_t sev_param_write32(uint32_t m_offset, uint32_t *m_data,int16_t m_axis)
{
	uint32_t addr = 0;
	uint32_t rdata = 0;
	uint8_t  retry = 0;

	if(m_axis >= SERVO_AXIS_MAX_NUM)
	{
		return SERVO_NG;
	}
	else 
	{
		addr = m_axis * SERVO_AXIS_FRAM_CHUNK_SIZE +\
			   SERVO_AXIS_FRAM_PARAM_START +\
			   (m_offset << 2);
		
		do 
		{

			retry++;
#if (MISC_HAL_FRAM_NON_BLOCKING_WRITE == 1)
			hal_fram_write_non_blocking(gdev_group.p_fram,addr,(uint8_t*)m_data,4,FRAM_OPERATE_RANDOM);
#else
			hal_fram_write(gdev_group.p_fram,addr,(uint8_t*)m_data,4,FRAM_OPERATE_RANDOM);
#endif
			hal_fram_read(gdev_group.p_fram,addr,(uint8_t*)&rdata,4,FRAM_OPERATE_RANDOM);

		}while(((*m_data) != rdata) && (retry < 10));

	}
	return (retry >= 10)?SERVO_NG:SERVO_OK;
}



int16_t sev_param_write64(uint32_t m_offset, uint64_t *m_data,int16_t m_axis)
{
	uint32_t addr = 0;
	uint64_t rdata = 0;
	uint8_t  retry = 0;
	if(m_axis >= SERVO_AXIS_MAX_NUM)
	{
		return SERVO_NG;
	}
	else 
	{
		addr = m_axis * SERVO_AXIS_FRAM_CHUNK_SIZE +\
			   SERVO_AXIS_FRAM_PARAM_START +\
			   (m_offset << 2);
		do 
		{

			retry++;
#if (MISC_HAL_FRAM_NON_BLOCKING_WRITE == 1)
			hal_fram_write_non_blocking(gdev_group.p_fram,addr,(uint8_t*)m_data,8,FRAM_OPERATE_RANDOM);
#else
			hal_fram_write(gdev_group.p_fram,addr,(uint8_t*)m_data,8,FRAM_OPERATE_RANDOM);
#endif
			hal_fram_read(gdev_group.p_fram,addr,(uint8_t*)&rdata,8,FRAM_OPERATE_RANDOM);

		}while(((*m_data) != rdata) && (retry < 10));
	}
	return (retry >= 10)?SERVO_NG:SERVO_OK;
}

int16_t sev_param_read8(uint32_t m_offset, uint8_t *m_data,int16_t m_axis)
{

	uint32_t addr = 0;
	uint8_t dataA,dataB,dataC;
	uint8_t retry = 0;
	if(m_axis >= SERVO_AXIS_MAX_NUM)
	{
		return SERVO_NG;
	}
	else 
	{
		addr = m_axis * SERVO_AXIS_FRAM_CHUNK_SIZE +\
			   SERVO_AXIS_FRAM_PARAM_START +\
			   (m_offset << 2);
		
		do 
		{
			retry++;
			hal_fram_read(gdev_group.p_fram,addr,(uint8_t*)&dataA,1,FRAM_OPERATE_RANDOM);
			hal_fram_read(gdev_group.p_fram,addr,(uint8_t*)&dataB,1,FRAM_OPERATE_RANDOM);
			hal_fram_read(gdev_group.p_fram,addr,(uint8_t*)&dataC,1,FRAM_OPERATE_RANDOM);

		}while(((dataA != dataB) || (dataB != dataC)) && retry < 10);

		*m_data = dataA;
	}
	return (retry >= 10)?SERVO_NG:SERVO_OK;
}

int16_t sev_param_read16(uint32_t m_offset, uint16_t *m_data,int16_t m_axis)
{

	uint32_t addr = 0;
	uint16_t dataA,dataB,dataC;
	uint8_t retry = 0;
	if(m_axis >= SERVO_AXIS_MAX_NUM)
	{
		return SERVO_NG;
	}
	else 
	{
		addr = m_axis * SERVO_AXIS_FRAM_CHUNK_SIZE +\
			   SERVO_AXIS_FRAM_PARAM_START +\
			   (m_offset << 2);
		
		do 
		{
			retry++;
			hal_fram_read(gdev_group.p_fram,addr,(uint8_t*)&dataA,2,FRAM_OPERATE_RANDOM);
			hal_fram_read(gdev_group.p_fram,addr,(uint8_t*)&dataB,2,FRAM_OPERATE_RANDOM);
			hal_fram_read(gdev_group.p_fram,addr,(uint8_t*)&dataC,2,FRAM_OPERATE_RANDOM);

		}while(((dataA != dataB) || (dataB != dataC)) && retry < 10);

		*m_data = dataA;
	}
	return (retry >= 10)?SERVO_NG:SERVO_OK;
}

int16_t sev_param_read32(uint32_t m_offset, uint32_t *m_data,int16_t m_axis)
{

	uint32_t addr = 0;
	uint32_t dataA,dataB,dataC;
	uint8_t retry = 0;
	if(m_axis >= SERVO_AXIS_MAX_NUM)
	{
		return SERVO_NG;
	}
	else 
	{
		addr = m_axis * SERVO_AXIS_FRAM_CHUNK_SIZE +\
			   SERVO_AXIS_FRAM_PARAM_START +\
			   (m_offset << 2);
		
		do 
		{
			retry++;
			hal_fram_read(gdev_group.p_fram,addr,(uint8_t*)&dataA,4,FRAM_OPERATE_RANDOM);
			hal_fram_read(gdev_group.p_fram,addr,(uint8_t*)&dataB,4,FRAM_OPERATE_RANDOM);
			hal_fram_read(gdev_group.p_fram,addr,(uint8_t*)&dataC,4,FRAM_OPERATE_RANDOM);

		}while(((dataA != dataB) || (dataB != dataC)) && retry < 10);

		*m_data = dataA;
	}
	return (retry >= 10)?SERVO_NG:SERVO_OK;
}

int16_t sev_param_read64(uint32_t m_offset, uint64_t *m_data,int16_t m_axis)
{

	uint32_t addr = 0;
	uint64_t dataA,dataB,dataC;
	uint8_t retry = 0;
	if(m_axis >= SERVO_AXIS_MAX_NUM)
	{
		return SERVO_NG;
	}
	else 
	{
		addr = m_axis * SERVO_AXIS_FRAM_CHUNK_SIZE +\
			   SERVO_AXIS_FRAM_PARAM_START +\
			   (m_offset << 2);
		
		do 
		{
			retry++;
			hal_fram_read(gdev_group.p_fram,addr,(uint8_t*)&dataA,8,FRAM_OPERATE_RANDOM);
			hal_fram_read(gdev_group.p_fram,addr,(uint8_t*)&dataB,8,FRAM_OPERATE_RANDOM);
			hal_fram_read(gdev_group.p_fram,addr,(uint8_t*)&dataC,8,FRAM_OPERATE_RANDOM);

		}while(((dataA != dataB) || (dataB != dataC)) && retry < 10);

		*m_data = dataA;
	}
	return (retry >= 10)?SERVO_NG:SERVO_OK;
}
