#include "hal_fram.h"
#include "misc_assert.h"
#include "misc_log.h"
#include <stdlib.h>


MISC_DEFINE_THIS_MODULE("HAL_FRAM")


static hal_fram_desc_t _default_desc = 
{
	.capacity = 0x10000,
	.page_bytes = 0,
	.page_delay = 0,
	
};

/**
 * read fram register status
 *
 * @param m_device flash device
 * @param status register status
 *
 * @return result
 */
static int16_t _fram_read_status(hal_fram_t *m_fram, uint8_t *status)
{
	MISC_ASSERT(status   != NULL);


	uint8_t wbuf[2] = {FRAM_CMD_RDSR,0xFF};
	uint8_t rbuf[2];
	
	if(NULL != m_fram->ops->wr)
	{
		m_fram->ops->cs(m_fram,0);
		m_fram->ops->wr(m_fram,wbuf,2,rbuf,2);
		m_fram->ops->cs(m_fram,1);
		*status = rbuf[1];		
		return SERVO_OK;
	}
	else 
	{
		return SERVO_NG;
	}
}

static bool _fram_is_busy(hal_fram_t *m_fram)
{
	uint8_t status = 0XFF;
	int16_t rtn;

	rtn = _fram_read_status(m_fram,&status);
	
	if(rtn == SERVO_OK)
	{
		return (status & FRAM_STATUS_REGISTER_BUSY);
	}
	else 
	{
		//BUG:default the eeprom is busy
		//return false;
		return true;
	}
	
}

static int16_t _fram_write_enable(hal_fram_t *m_fram,bool enable)
{
	int16_t rtn = SERVO_OK;
	uint8_t wbuf = 0xA5;
	uint8_t rbuf = 0x5A;

	//set cmd
	wbuf = (enable == true)?(FRAM_CMD_WREN):(FRAM_CMD_WRDI);
	
	//set write 
	m_fram->ops->cs(m_fram,0);
	rtn = m_fram->ops->wr(m_fram,&wbuf,1,&rbuf,1);
	m_fram->ops->cs(m_fram,1);
	//get status register
	rtn = _fram_read_status(m_fram,&rbuf);

	//check status register
	if(rtn == SERVO_OK)
	{
		if(enable && (0 == (rbuf & FRAM_STATUS_REGISTER_WEL)))
		{
			return SERVO_NG;
		}
		else if (!enable && (0 != (rbuf & FRAM_STATUS_REGISTER_WEL)))
		{
			return SERVO_NG;
		}
	}
	
	return rtn;
}

#if (MISC_HAL_FRAM_NON_BLOCKING_WRITE == 1)

//idle state 
#define IDLE_STATE_NAME "fram_idle"
static  misc_fsm_event_t idle_state_event_handler(misc_fsm_t *m_fsm,misc_fsm_event_t m_event,void *param)
{
	//get pointer
	hal_fram_t *p_fram = (hal_fram_t *)param;

	if(m_event == MISC_FSM_EVENT_ENTER)
	{
		//release the pointer and reset
		p_fram->page_start = 0;
		p_fram->page_con   = 0;
		p_fram->page_end   = 0;
		
		if(p_fram->buf_pointer != NULL)
		{
			free(p_fram->buf_pointer);
			p_fram->buf_pointer = NULL;
		}

		return MISC_FSM_EVENT_NULL;
	}
	else if (m_event == MISC_FSM_EVENT_EXIT) 
	{
		return MISC_FSM_EVENT_NULL;
	}
	else if (m_event == HAL_FRAM_EVENT_1) 
	{
		//DONE:add the handle for state transfer idle-->write

		m_fsm->func.transfer(m_fsm,&p_fram->write_state,param);
		return MISC_FSM_EVENT_NULL;
	}
	else
	{
		return MISC_FSM_EVENT_NULL;
	}

}



//write state 
#define WRITE_STATE_NAME "fram_write"
static  misc_fsm_event_t write_state_event_handler(misc_fsm_t *m_fsm,misc_fsm_event_t m_event,void *param)
{
	//get pointer
	hal_fram_t *p_fram = (hal_fram_t *)param;

	if(m_event == MISC_FSM_EVENT_ENTER)
	{
		
		//write enable
		_fram_write_enable(p_fram,true);
		return MISC_FSM_EVENT_NULL;
	}
	else if (m_event == MISC_FSM_EVENT_EXIT) 
	{
		
		return MISC_FSM_EVENT_NULL;
	}
	else if (m_event == HAL_FRAM_EVENT_2) 
	{
		//DONE:add the handle for state transfer write-->wait


		m_fsm->func.transfer(m_fsm,&p_fram->wait_state,param);
		return MISC_FSM_EVENT_NULL;
	}
	else
	{
		return MISC_FSM_EVENT_NULL;
	}

}

static int16_t _write_non_blocking(hal_fram_t *p_fram,uint32_t offset,uint8_t *buf , uint32_t len)
{
	uint8_t cmd[5]  = {0};
	uint8_t cmd_len = 0;
	int16_t rtn;

	//write sequence
	cmd[cmd_len] = FRAM_CMD_WRITE;
	cmd_len++;
	//get address and put into buffer
	for(uint8_t i = p_fram->addr_bytes;i > 0;i--)
	{
		cmd[cmd_len] = (offset >> ((i-1) << 3)) & 0xFF;
		cmd_len++;
	}

	//cs low
	p_fram->ops->cs(p_fram,0);

	//write cmd & address
	rtn = p_fram->ops->wr(p_fram,cmd,cmd_len,NULL,0);
	if(rtn != SERVO_OK)
	{
		goto _exit;
	}

	//write data
	rtn = p_fram->ops->wr(p_fram,buf,len,NULL,0);

_exit:
	//cs high
	p_fram->ops->cs(p_fram,1);

	return rtn;
}

static int16_t write_state_task(misc_fsm_state_t *m_state , void *param)
{
	//get pointer
	hal_fram_t *p_fram = (hal_fram_t *)param;
	(void)m_state;
	int16_t rtn;
	misc_fsm_event_t m_event = MISC_FSM_EVENT_NULL;

	if(p_fram->page_start >= p_fram->len)
	{
		//write sequence
		rtn = _write_non_blocking(p_fram,p_fram->addr,p_fram->buf_pointer,p_fram->len);
		p_fram->page_start = 0;

		m_event = HAL_FRAM_EVENT_2;//goto wait

	}
	else 
	{

		if(p_fram->page_start != 0)
		{
			//write page start
			rtn = _write_non_blocking(p_fram,p_fram->addr,p_fram->buf_start,p_fram->page_start);

			//update addr and data pointer
			p_fram->addr	  += p_fram->page_start;
			p_fram->buf_start += p_fram->page_start;

			p_fram->page_start = 0;
			
			m_event = HAL_FRAM_EVENT_2;//goto wait

			goto _exit;
		}

		
		if(p_fram->page_con != 0)
		{
			rtn = _write_non_blocking(p_fram,p_fram->addr,p_fram->buf_start,p_fram->desc->page_bytes);

			p_fram->addr	  += p_fram->desc->page_bytes;
			p_fram->buf_start += p_fram->desc->page_bytes;

			p_fram->page_con--;

			m_event = HAL_FRAM_EVENT_2;//goto wait
			goto _exit;
		}


		if(p_fram->page_end != 0)
		{
			//write remain
			rtn = _write_non_blocking(p_fram,p_fram->addr,p_fram->buf_start,p_fram->page_end);
			
			p_fram->addr		+= p_fram->page_end;
			p_fram->buf_start	+= p_fram->page_end;

			p_fram->page_end = 0;

			m_event = HAL_FRAM_EVENT_2;//goto wait
			goto _exit;
		}

		//m_event = HAL_FRAM_EVENT_2;//goto wait
	
	}
	
_exit:
	//fsm dispatch
	p_fram->fsm.func.dispatch(&p_fram->fsm,m_event,p_fram);
	return rtn;
}

//wait state 
#define WAIT_STATE_NAME "fram_wait"
static  misc_fsm_event_t wait_state_event_handler(misc_fsm_t *m_fsm,misc_fsm_event_t m_event,void *param)
{
	//get pointer
	hal_fram_t *p_fram = (hal_fram_t *)param;

	if(m_event == MISC_FSM_EVENT_ENTER)
	{
		//get the ex time
		p_fram->time_ex = p_fram->ops->get_time(p_fram) + p_fram->desc->page_delay;

		return MISC_FSM_EVENT_NULL;
	}
	else if (m_event == MISC_FSM_EVENT_EXIT) 
	{

		//write disable
		_fram_write_enable(p_fram,false);
		return MISC_FSM_EVENT_NULL;
	}
	else if (m_event == HAL_FRAM_EVENT_3) 
	{
		//DONE:add the handle for state transfer wait-->write

		
		m_fsm->func.transfer(m_fsm,&p_fram->write_state,param);
		return MISC_FSM_EVENT_NULL;
	}
	else if (m_event == HAL_FRAM_EVENT_4) 
	{
		//DONE:add the handle for state transfer wait-->idle
		
		m_fsm->func.transfer(m_fsm,&p_fram->idle_state,param);
		return MISC_FSM_EVENT_NULL;
	}
	else
	{
		return MISC_FSM_EVENT_NULL;
	}

}

static int16_t wait_state_task(misc_fsm_state_t *m_state , void *param)
{
	//get pointer
	hal_fram_t *p_fram = (hal_fram_t *)param;
	(void)m_state;
	misc_fsm_event_t m_event = MISC_FSM_EVENT_NULL;
	
	//write done
	if((p_fram->page_start == 0) &&\
	   (p_fram->page_con   == 0) &&\
	   (p_fram->page_end   == 0))
	{
		if(p_fram->ops->get_time != NULL)
		{
			if(!_fram_is_busy(p_fram) &&\
			 (p_fram->ops->get_time(p_fram) > p_fram->time_ex))
			{
				m_event = HAL_FRAM_EVENT_4;//goto idle write done
				goto _exit;
			}
		}
		else 
		{
			if(!_fram_is_busy(p_fram))
			{
				m_event = HAL_FRAM_EVENT_4;//goto idle write done
				goto _exit;
			}
		}

	}
	
	//write
	if((p_fram->page_start != 0) ||\
	   (p_fram->page_con   != 0) ||\
	   (p_fram->page_end   != 0))
	{

		if(p_fram->ops->get_time != NULL)
		{
			if(!_fram_is_busy(p_fram) &&\
			 (p_fram->ops->get_time(p_fram) > p_fram->time_ex))
			{
				m_event = HAL_FRAM_EVENT_3;//goto write
				goto _exit;
			}
		}
		else 
		{
			if(!_fram_is_busy(p_fram))
			{
				m_event = HAL_FRAM_EVENT_3;//goto write
				goto _exit;
			}
		}

	}

_exit:
	//fsm dispatch
	p_fram->fsm.func.dispatch(&p_fram->fsm,m_event,p_fram);
	return SERVO_OK;
}

#endif

int16_t hal_fram_register(hal_fram_t * const me, const char *name, hal_fram_desc_t *m_desc,
                        const hal_fram_ops_t *ops,void *driver_data)
{
	MISC_ASSERT(me   != NULL);
	MISC_ASSERT(name != NULL);
	MISC_ASSERT(ops  != NULL);

	int16_t rtn = SERVO_OK;

	hal_device_attr_t attr =
	{
		.name = (char *)name,

		.type = HAL_DEVICE_FRAM,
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
		MISC_LOG_ERROR("The describe pointer is NULL,default addr in 24 bits\r\n");
		me->desc = &_default_desc;
		me->addr_bytes = 3;
	}	

	me->ops = ops;

#if (MISC_HAL_FRAM_NON_BLOCKING_WRITE == 1)

	//idle
	misc_fsm_state_create(&me->idle_state,IDLE_STATE_NAME,\
							idle_state_event_handler, NULL,NULL);
	//write
	misc_fsm_state_create(&me->write_state,WRITE_STATE_NAME,\
							write_state_event_handler, write_state_task,NULL);
	//wait
	misc_fsm_state_create(&me->wait_state,WAIT_STATE_NAME,\
							wait_state_event_handler, wait_state_task,NULL);
	//servo fsm-->nready
	misc_fsm_create(&me->fsm, &me->idle_state);
	
	//varibales
	me->addr        = 0;
	me->buf_start   = NULL;
	me->buf_pointer = NULL;
	me->len         = 0;
	me->page_start  = 0;
	me->page_con    = 0;
	me->page_end    = 0;
	//me->time_ex     = 0;


#endif

	return rtn;
}




int16_t hal_fram_read(hal_device_t *m_device,uint32_t addr,uint8_t *buf,uint32_t len,uint16_t axis)
{
	//parameters check
	if(0 == len)
	{
		return SERVO_OK;
	}

	MISC_ASSERT(m_device != NULL);
	MISC_ASSERT(buf      != NULL);

	int16_t rtn = SERVO_OK;
	hal_fram_t *m_fram = (hal_fram_t *)m_device;
	uint32_t offset;
    offset = (axis != FRAM_OPERATE_RANDOM)?(axis * SERVO_AXIS_FRAM_CHUNK_SIZE + addr):addr;
	uint8_t cmd[5]  = {0};
	uint8_t cmd_len = 0;

#if (MISC_HAL_FRAM_NON_BLOCKING_WRITE == 1)
	
	//fsm must be idle
	if(m_fram->fsm.current_state != &m_fram->idle_state)
	{
		return SERVO_NG;
	}

#endif

	//chip status
	if(_fram_is_busy(m_fram))
	{
		return SERVO_NG;
	}

	//check axis offset
	if((axis >= SERVO_AXIS_MAX_NUM) && (axis != FRAM_OPERATE_RANDOM))
	{
		return SERVO_NG;
	}
	
	//check address offset range
	if((offset + len) > (m_fram->desc->capacity) && (axis != FRAM_OPERATE_RANDOM))
	{
		return SERVO_NG;
	}


	//write sequence
	cmd[cmd_len] = FRAM_CMD_READ;
	cmd_len++;
	//get address and put into buffer
	for(uint8_t i= m_fram->addr_bytes;i > 0;i--)
	{
		cmd[cmd_len] = (offset >> ((i-1) << 3)) & 0xFF;
		cmd_len++;
	}
	
	//cs low
	m_fram->ops->cs(m_fram,0);

	//write cmd & address
	rtn = m_fram->ops->wr(m_fram,cmd,cmd_len,NULL,0);
	if(rtn != SERVO_OK)
	{
		goto _exit;
	}

	//read data
	rtn = m_fram->ops->wr(m_fram,NULL,0,buf,len);

	
	
	//exit sequence
_exit:

	//cs high
	m_fram->ops->cs(m_fram,1);

	//write disable
	//rtn = _fram_write_enable(m_fram,false);

	return rtn;
}


//for blocking write
static int16_t _fram_write_bytes(hal_fram_t *m_fram,uint32_t addr,uint8_t *buf,uint32_t len)
{
	int16_t rtn = SERVO_OK;
	uint8_t cmd[5]  = {0};
	uint8_t cmd_len = 0;

	//write enable
	rtn = _fram_write_enable(m_fram,true);

	if(rtn != SERVO_OK)
	{
		goto _exit;
	}

	//write sequence
	cmd[cmd_len] = FRAM_CMD_WRITE;
	cmd_len++;
	//get address and put into buffer
	for(uint8_t i= m_fram->addr_bytes;i > 0;i--)
	{
		cmd[cmd_len] = (addr >> ((i-1) << 3)) & 0xFF;
		cmd_len++;
	}

	//cs low
	m_fram->ops->cs(m_fram,0);

	//write cmd & address
	rtn = m_fram->ops->wr(m_fram,cmd,cmd_len,NULL,0);
	if(rtn != SERVO_OK)
	{
		return SERVO_NG;
	}

	//write data
	rtn = m_fram->ops->wr(m_fram,buf,len,NULL,0);

	//cs high
	m_fram->ops->cs(m_fram,1);

	//blocking
	do
	{
		//blocking
		if(m_fram->ops->get_time != NULL)
		{
			m_fram->time_ex = m_fram->ops->get_time(m_fram) + m_fram->desc->page_delay;

			while (m_fram->ops->get_time(m_fram) < m_fram->time_ex) 
			{
				m_fram->delay_cnt++;
			} 
		}
		else 
		{
			m_fram->delay_cnt++;
		}

	}while(_fram_is_busy(m_fram));
	

//exit sequence
_exit:
	//write disable
	rtn = _fram_write_enable(m_fram,false);

	return rtn;
}

int16_t hal_fram_write(hal_device_t *m_device,uint32_t addr,uint8_t *buf,uint32_t len,uint16_t axis)
{
	//parameters check
	if(0 == len)
	{
		return SERVO_OK;
	}

	MISC_ASSERT(m_device != NULL);
	MISC_ASSERT(buf      != NULL);
	int16_t rtn = SERVO_OK;
	uint32_t offset;
    offset = (axis != FRAM_OPERATE_RANDOM)?(axis * SERVO_AXIS_FRAM_CHUNK_SIZE + addr):addr;
	hal_fram_t *m_fram = (hal_fram_t *)m_device;
	
#if (MISC_HAL_FRAM_NON_BLOCKING_WRITE == 1)
	//must be idle
	if(m_fram->fsm.current_state != &m_fram->idle_state)
	{
		return SERVO_NG;
	}

#endif
	
	//chip status
	if(_fram_is_busy(m_fram))
	{
		return SERVO_NG;
	}

	//check axis offset
	if((axis >= SERVO_AXIS_MAX_NUM) && (axis != FRAM_OPERATE_RANDOM))
	{
		return SERVO_NG;
	}
	
	//check address offset range
	if((offset + len) > (m_fram->desc->capacity) && (axis != FRAM_OPERATE_RANDOM))
	{
		return SERVO_NG;
	}

	
	if(0 == m_fram->desc->page_bytes)
	{	
		rtn = _fram_write_bytes(m_fram, offset, buf,len);
	}
	else 
	{
		//eeprom for overpage
		uint32_t page_start = m_fram->desc->page_bytes - addr % m_fram->desc->page_bytes;
		uint32_t page_end   = (len - page_start) % m_fram->desc->page_bytes;
		uint32_t page_con   = (len - page_start - page_end) / m_fram->desc->page_bytes;

		if(page_start >= len)
		{

			rtn = _fram_write_bytes(m_fram, offset, buf,len);
		}
		else 
		{
			
			//write page start
			rtn = _fram_write_bytes(m_fram, offset, buf,page_start);

			//update addr and data pointer
			offset += page_start;
			buf    += page_start;

			for (uint8_t i = 0;i < page_con; i++) 
			{
				//write page
				rtn = _fram_write_bytes(m_fram, offset, buf,m_fram->desc->page_bytes);
				//next page
				offset += m_fram->desc->page_bytes;
				buf    += m_fram->desc->page_bytes;

			}

			if(0 != page_end)
			{
				//write remain
				rtn = _fram_write_bytes(m_fram, offset, buf,page_end);
			}
		
		}
	
	}

	return rtn;
	
}


#if (MISC_HAL_FRAM_NON_BLOCKING_WRITE == 1)


int16_t hal_fram_write_non_blocking(hal_device_t *m_device,uint32_t addr,uint8_t *buf,uint32_t len,uint16_t axis)
{
	//parameters check
	if(0 == len)
	{
		return SERVO_OK;
	}

	MISC_ASSERT(m_device != NULL);
	MISC_ASSERT(buf      != NULL);
	int16_t rtn = SERVO_OK;
	misc_fsm_event_t m_event = MISC_FSM_EVENT_NULL;
	addr = (axis * SERVO_AXIS_FRAM_CHUNK_SIZE + addr);
	hal_fram_t *m_fram = (hal_fram_t *)m_device;

//get fsm event==========================================================================

	//the e2prom fsm is idle
	if(m_fram->fsm.current_state != &m_fram->idle_state)
	{
		//busy
		return SERVO_NG;
	}
		
	//check the chip status
	if(_fram_is_busy(m_fram))
	{
		return SERVO_NG;
	}

	if(m_fram->desc->page_bytes != 0)
	{
		//eeprom for overpage cal the parameters
		m_fram->page_start = m_fram->desc->page_bytes - addr % m_fram->desc->page_bytes;

		//not need overpage
		if(m_fram->page_start >= len)
		{
			m_fram->page_end = 0;
			m_fram->page_con = 0;
		}
		else 
		{
			m_fram->page_end   = (len - m_fram->page_start) % m_fram->desc->page_bytes;
			m_fram->page_con   = (len - m_fram->page_start - m_fram->page_end) / m_fram->desc->page_bytes;
		}
	}
	else 
	{
		//FRAM
		m_fram->page_start = m_fram->len + 1;//make sure page_sart > len
		m_fram->page_end   = 0;
		m_fram->page_con   = 0;
	}
	
	m_fram->addr        = addr;
	m_fram->len         = len;
	m_fram->buf_pointer = malloc(len);
	
	if(m_fram->buf_pointer == NULL)
	{
		return SERVO_NG;
	}

	memset(m_fram->buf_pointer, 0 ,len);
	memcpy(m_fram->buf_pointer,buf,len);
	m_fram->buf_start = m_fram->buf_pointer;

	m_event = HAL_FRAM_EVENT_1;


//end of get event=======================================================================

	//fsm dispatch
	m_fram->fsm.func.dispatch(&m_fram->fsm,m_event,m_fram);

	return rtn;
}


int16_t hal_fram_status(hal_device_t *m_device,uint8_t *status)
{
	MISC_ASSERT(m_device != NULL);
	MISC_ASSERT(status   != NULL);

	hal_fram_t *m_fram = (hal_fram_t *)m_device;

	if(m_fram->fsm.current_state == &m_fram->idle_state)
	{	
		if(!_fram_is_busy(m_fram))
		{
			*status = HAL_FRAM_IDLE;
		}
		else 
		{
			*status = HAL_FRAM_BUSY;
		}
	}
	else 
	{
		*status = HAL_FRAM_BUSY;
	}

	return SERVO_OK;
}

int16_t hal_fram_fsm_task(hal_device_t *m_device)
{
	MISC_ASSERT(m_device != NULL);
	int16_t rtn = SERVO_NG;
	hal_fram_t *m_fram = (hal_fram_t *)m_device;

	//current state task
	rtn = m_fram->fsm.func.task(&m_fram->fsm,m_fram);

	return rtn;
}

#endif

