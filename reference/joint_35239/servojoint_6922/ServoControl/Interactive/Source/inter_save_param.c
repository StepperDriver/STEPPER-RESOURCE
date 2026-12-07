#include "misc_assert.h"
#include "hal_fram.h"
#include "inter_save_param.h"
#include "inter_objaccess.h"
#include "hal_interface.h"
#include <stdlib.h>
//#include "inter_memory_list.h"
#include "sev_fram_operate.h"

MISC_DEFINE_THIS_MODULE("SAVE")

//idle state 
#define IDLE_STATE_NAME "idle"
static  misc_fsm_event_t idle_state_event_handler(misc_fsm_t *m_fsm,misc_fsm_event_t m_event,void *param)
{
	//get pointer
	inter_save_param_t *m_save = (inter_save_param_t *)param;

	if(m_event == MISC_FSM_EVENT_ENTER)
	{
		//release the pointer and reset
		
		return MISC_FSM_EVENT_NULL;
	}
	else if (m_event == MISC_FSM_EVENT_EXIT) 
	{
		return MISC_FSM_EVENT_NULL;
	}
	else if (m_event == INTER_EVENT_1) 
	{
		//DONE:add the handle for state transfer idle-->write

		m_fsm->func.transfer(m_fsm,&m_save->write_state,param);
		return MISC_FSM_EVENT_NULL;
	}
	else
	{
		return MISC_FSM_EVENT_NULL;
	}

}

static int16_t idle_state_task(misc_fsm_state_t *m_state , void *param)
{
	//get pointer
	(void)m_state;
	int16_t rtn = SERVO_OK;
	misc_fsm_event_t m_event = MISC_FSM_EVENT_NULL;
	inter_save_param_t *m_save = (inter_save_param_t *)param;


	if(m_save->save_all || m_save->save_index)
	{
		m_event = INTER_EVENT_1;
	}
	
	//dispatch
	rtn = m_save->fsm.func.dispatch(&m_save->fsm,m_event,m_save);
	return rtn;
}

//write state 
#define WRITE_STATE_NAME "saving"
static  misc_fsm_event_t write_state_event_handler(misc_fsm_t *m_fsm,misc_fsm_event_t m_event,void *param)
{
	//get pointer
	inter_save_param_t *m_save = (inter_save_param_t *)param;

	if(m_event == MISC_FSM_EVENT_ENTER)
	{
		//release the pointer and reset
		m_save->count_node = 0;

		return MISC_FSM_EVENT_NULL;
	}
	else if (m_event == MISC_FSM_EVENT_EXIT) 
	{
		return MISC_FSM_EVENT_NULL;
	}
	else if (m_event == INTER_EVENT_2) 
	{
		//DONE:add the handle for state transfer write-->verify
		m_save->count_node = 0;
		m_fsm->func.transfer(m_fsm,&m_save->verify_state,param);
		return MISC_FSM_EVENT_NULL;
	}
	else if (m_event == INTER_EVENT_6) 
	{
		//DONE:add the handle for state transfer write-->idle
		m_save->save_all   = SERVO_FALSE;
		m_save->save_index = SERVO_FALSE;
		m_save->count_node = 0;

		m_fsm->func.transfer(m_fsm,&m_save->idle_state,param);
		return MISC_FSM_EVENT_NULL;
	}
	else
	{
		return MISC_FSM_EVENT_NULL;
	}

}

static int16_t write_state_task(misc_fsm_state_t *m_state , void *param)
{
	//get pointer
	(void)m_state;
	int16_t rtn = SERVO_OK;
	uint16_t index;
	uint32_t fram_addr;
	uint8_t *ram_addr;
	uint32_t len;
	inter_object_list_t *list = gobject_table.list;
	const inter_object_desc_t *p_desc = NULL;
	inter_save_param_t *m_save = (inter_save_param_t *)param;
	misc_fsm_event_t m_event = MISC_FSM_EVENT_NULL;
	//get the paramters group index
	if(SERVO_TRUE == m_save->save_index)
	{
		index = m_save->index;
		
		//only save the 0x2000
		if((index & 0xF000) != 0x2000)
		{
			m_save->save_index = SERVO_FALSE;
			m_event = INTER_EVENT_6;			//goto idle

			goto _exit;
			//return SERVO_OK;
		}
	}
	else if(SERVO_TRUE == m_save->save_all)
	{
	
		index = list[m_save->count_node].index;

		//only save the 0x2000 region
		if((index & 0xF000) != 0x2000)
		{
			m_save->count_node++;
			if(m_save->count_node == gobject_table.maxnode)
			{
				//m_save->save_all = SERVO_FALSE;
				//m_save->count_node = 0;

				//m_event = INTER_EVENT_2;			//goto verify
				m_event = INTER_EVENT_6;			//goto idle
			}
			goto _exit;
			//return SERVO_OK;
		}
	}
	else 
	{
		return SERVO_NG;
	}

	//get parameters
	//rtn = inter_param_get(index, &fram_addr, &ram_addr, &len);


	//get the desc
	rtn = inter_desc_get(index, &p_desc);

	if(rtn != SERVO_OK)
	{
		//the index not exist
		//m_save->save_index = SERVO_FALSE;
		//return SERVO_OK;	
		m_save->save_index = SERVO_FALSE;
		m_event = INTER_EVENT_6;			//goto idle
		goto _exit;
	}

#if (MISC_HAL_FRAM_NON_BLOCKING_WRITE == 1)

	//rtn = hal_fram_write(gdev_group.p_fram,fram_addr,ram_addr,len,0);
	for (volatile uint8_t i = 1;i <= p_desc[0].value;i++) 
	{
		if(p_desc[i].attr.ram_addr == 0x00)
		{
			//jump the empty object
			continue;
		}
		switch (((p_desc[i].bitlength + 7) >> 3)) 
		{
			case 1:
				sev_param_write8(p_desc[i].attr.fram_addr, (uint8_t *)p_desc[i].attr.ram_addr, 0);
			break;
			case 2:
				sev_param_write16(p_desc[i].attr.fram_addr, (uint16_t *)p_desc[i].attr.ram_addr, 0);
			break;
			case 4:
				sev_param_write32(p_desc[i].attr.fram_addr, (uint32_t *)p_desc[i].attr.ram_addr, 0);
			break;
			case 8:
				sev_param_write64(p_desc[i].attr.fram_addr, (uint64_t *)p_desc[i].attr.ram_addr, 0);
			break;
			default:

			break;
		}
	} 
	
#else

	//rtn = hal_fram_write(gdev_group.p_fram,fram_addr,ram_addr,len,0);
	for (volatile uint8_t i = 1;i <= p_desc[0].value;i++) 
	{
		if(p_desc[i].attr.ram_addr == 0x00)
		{
			//jump the empty object
			continue;
		}
		switch (((p_desc[i].bitlength + 7) >> 3)) 
		{
			case 1:
				rtn = sev_param_write8(p_desc[i].attr.fram_addr, (uint8_t *)p_desc[i].attr.ram_addr, 0);
			break;
			case 2:
				rtn = sev_param_write16(p_desc[i].attr.fram_addr, (uint16_t *)p_desc[i].attr.ram_addr, 0);
			break;
			case 4:
				rtn = sev_param_write32(p_desc[i].attr.fram_addr, (uint32_t *)p_desc[i].attr.ram_addr, 0);
			break;
			case 8:
				rtn = sev_param_write64(p_desc[i].attr.fram_addr, (uint64_t *)p_desc[i].attr.ram_addr, 0);
			break;
			default:

			break;
		}
		
		//check the return value
		if(rtn != SERVO_OK)
		{
			//rewrite the node
			break;
		}
	} 

#endif
	if(rtn == SERVO_OK)
	{
		//reset variables
		if(SERVO_TRUE == m_save->save_index)
		{
			//m_save->save_index = SERVO_FALSE;
			//m_event = INTER_EVENT_2;			//goto verify
			m_event = INTER_EVENT_6;			//goto idle
			goto _exit;
		}
		else if (SERVO_TRUE == m_save->save_all) 
		{
			m_save->count_node++;
			if(m_save->count_node == gobject_table.maxnode)
			{
				//m_save->save_all = SERVO_FALSE;
				//m_save->count_node = 0;
				//m_event = INTER_EVENT_2;			//goto verify
				m_event = MISC_FSM_EVENT_NULL;		//goto self
				goto _exit;
			}
		}
		else 
		{
			return SERVO_NG;
		}
	}

//fsm dispatch
_exit:
	m_save->fsm.func.dispatch(&m_save->fsm,m_event,param);

	return rtn;
}

//verify state 
#define VERIFY_STATE_NAME "verify"
static  misc_fsm_event_t verify_state_event_handler(misc_fsm_t *m_fsm,misc_fsm_event_t m_event,void *param)
{
	//get pointer
	inter_save_param_t *m_save = (inter_save_param_t *)param;

	if(m_event == MISC_FSM_EVENT_ENTER)
	{
		//release the pointer and reset


		return MISC_FSM_EVENT_NULL;
	}
	else if (m_event == MISC_FSM_EVENT_EXIT) 
	{
		return MISC_FSM_EVENT_NULL;
	}
	else if (m_event == INTER_EVENT_3) 
	{
		//DONE:add the handle for state transfer verify-->rwrite

		m_fsm->func.transfer(m_fsm,&m_save->rwrite_state,param);
		return MISC_FSM_EVENT_NULL;
	}
	else if (m_event == INTER_EVENT_5) 
	{
		//DONE:add the handle for state transfer verify-->idle
		
		m_save->save_all   = SERVO_FALSE;
		m_save->save_index = SERVO_FALSE;
		m_save->count_node = 0;

		m_fsm->func.transfer(m_fsm,&m_save->idle_state,param);
		return MISC_FSM_EVENT_NULL;
	}
	else
	{
		return MISC_FSM_EVENT_NULL;
	}

}

static int16_t verify_state_task(misc_fsm_state_t *m_state , void *param)
{
	//get pointer
	(void)m_state;
	int16_t rtn = SERVO_OK;
	uint16_t index;
	uint32_t fram_addr;
	uint8_t *ram_addr;
	uint8_t *r_buff = NULL;
	uint32_t len;
	inter_object_list_t *list = gobject_table.list;
	inter_save_param_t *m_save = (inter_save_param_t *)param;
	misc_fsm_event_t m_event = MISC_FSM_EVENT_NULL;
	//get the paramters group index
	if(SERVO_TRUE == m_save->save_index)
	{
		index = m_save->index;
		
		//only verify the 0x2000
		if((index & 0xF000) != 0x2000)
		{
			m_save->save_index = SERVO_FALSE;
			m_event = INTER_EVENT_5;			//goto idle
			goto _exit;
			//return SERVO_OK;
		}
	}
	else if(SERVO_TRUE == m_save->save_all)
	{
	
		index = list[m_save->count_node].index;

		//only verify the 0x2000
		if((index & 0xF000) != 0x2000)
		{
			m_save->count_node++;
			if(m_save->count_node == gobject_table.maxnode)
			{
				//m_save->save_all = SERVO_FALSE;
				//m_save->count_node = 0;
				m_event = INTER_EVENT_5;			//goto idle
			}
			goto _exit;
			//return SERVO_OK;
		}
	}
	else 
	{
		return SERVO_NG;
	}

	//get parameters
	rtn = inter_param_get(index, &fram_addr, &ram_addr, &len);

	if(rtn != SERVO_OK)
	{
		//the index not exist
		//m_save->save_index = SERVO_FALSE;
		//return SERVO_OK;	
		m_save->save_index = SERVO_FALSE;
		m_event = INTER_EVENT_5;			//goto idle
		goto _exit;
	}
	

	//malloc buff for read
	r_buff = malloc(len);

	if(r_buff == NULL)
	{
		m_event = INTER_EVENT_5;			//goto idle
		goto _exit;
	}

	memset(r_buff, 0, len);
	
	//read from eeprom
	rtn = hal_fram_read(gdev_group.p_fram,fram_addr,r_buff, len, 0);

	if(rtn == SERVO_OK)
	{
		//set null event
		m_event = MISC_FSM_EVENT_NULL;

		for(uint32_t i = 0; i < len;i++)
		{
			//verify
			if(r_buff[i] != ram_addr[i])
			{
				m_event = INTER_EVENT_3;	//goto rwrite
				m_save->rindex = index;		//rwrite
				goto _exit;
			}
		}

		//reset variables
		if(SERVO_TRUE == m_save->save_index)
		{
			//m_save->save_index = SERVO_FALSE;
			m_event = INTER_EVENT_5;			//goto idle
			goto _exit;
		}
		else if (SERVO_TRUE == m_save->save_all) 
		{
			m_save->count_node++;
			if(m_save->count_node == gobject_table.maxnode)
			{
				//m_save->save_all = SERVO_FALSE;
				//m_save->count_node = 0;
				m_event = INTER_EVENT_5;			//goto idle
				goto _exit;
			}
		}
		else 
		{
			return SERVO_NG;
		}
	}

//fsm dispatch
_exit:

	if(r_buff != NULL)
	{
		free(r_buff);
		r_buff = NULL;
	}

	m_save->fsm.func.dispatch(&m_save->fsm,m_event,param);

	return rtn;
}

//verify state 
#define RWRITE_STATE_NAME "rwrite"
static  misc_fsm_event_t rwrite_state_event_handler(misc_fsm_t *m_fsm,misc_fsm_event_t m_event,void *param)
{
	//get pointer
	inter_save_param_t *m_save = (inter_save_param_t *)param;

	if(m_event == MISC_FSM_EVENT_ENTER)
	{
		//release the pointer and reset


		return MISC_FSM_EVENT_NULL;
	}
	else if (m_event == MISC_FSM_EVENT_EXIT) 
	{
		return MISC_FSM_EVENT_NULL;
	}
	else if (m_event == INTER_EVENT_4) 
	{
		//DONE:add the handle for state transfer rwrite-->verify
		m_fsm->func.transfer(m_fsm,&m_save->verify_state,param);
		return MISC_FSM_EVENT_NULL;
	}
	else
	{
		return MISC_FSM_EVENT_NULL;
	}

}

static int16_t rwrite_state_task(misc_fsm_state_t *m_state , void *param)
{
	//get pointer
	(void)m_state;
	int16_t rtn = SERVO_OK;
	uint32_t fram_addr;
	uint8_t *ram_addr;
	uint32_t len;

	inter_save_param_t *m_save = (inter_save_param_t *)param;
	misc_fsm_event_t m_event = MISC_FSM_EVENT_NULL;
	

	//get parameters
	rtn = inter_param_get(m_save->rindex, &fram_addr, &ram_addr, &len);

	if(rtn != SERVO_OK)
	{
		//the index not exist
		//m_save->save_index = SERVO_FALSE;
		//return SERVO_OK;	
		m_save->save_index = SERVO_FALSE;
		m_event = INTER_EVENT_6;			//goto idle
		goto _exit;
	}

#if (MISC_HAL_FRAM_NON_BLOCKING_WRITE == 1)

	rtn = hal_fram_write_non_blocking(gdev_group.p_fram,fram_addr,ram_addr,len,0);
	
#else

	rtn = hal_fram_write(gdev_group.p_fram,fram_addr,ram_addr,len,0);

#endif

	if(rtn == SERVO_OK)
	{
		m_event = INTER_EVENT_4;	//goto verify
	}
//fsm dispatch
_exit:
	m_save->fsm.func.dispatch(&m_save->fsm,m_event,param);

	return rtn;
}


int16_t inter_save_init(struct inter_save_param *m_save)
{
	//idle
	misc_fsm_state_create(&m_save->idle_state,IDLE_STATE_NAME,\
							idle_state_event_handler, idle_state_task,NULL);
	//write
	misc_fsm_state_create(&m_save->write_state,WRITE_STATE_NAME,\
							write_state_event_handler, write_state_task,NULL);
	//verify
	misc_fsm_state_create(&m_save->verify_state,VERIFY_STATE_NAME,\
							verify_state_event_handler, verify_state_task,NULL);
	//rwrite
	misc_fsm_state_create(&m_save->rwrite_state,RWRITE_STATE_NAME,\
							rwrite_state_event_handler, rwrite_state_task,NULL);
	//servo fsm-->idle
	misc_fsm_create(&m_save->fsm, &m_save->idle_state);

	m_save->index      = 0x2000;
	m_save->save_index = SERVO_FALSE;
	m_save->save_all   = SERVO_FALSE;
	m_save->count_node = 0;

	m_save->func.fp_init = inter_save_init;
	m_save->func.fp_task = inter_save_task;

	return SERVO_OK;

}



int16_t inter_save_task(struct inter_save_param *m_save)
{
	MISC_ASSERT(m_save != NULL);
	int16_t rtn = SERVO_NG;

	//current state task
	rtn = m_save->fsm.func.task(&m_save->fsm,m_save);

	return rtn;
}