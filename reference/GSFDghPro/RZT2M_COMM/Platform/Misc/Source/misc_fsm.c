#include "misc_fsm.h"
#include "misc_assert.h"


MISC_DEFINE_THIS_MODULE("MISC_FSM")


misc_fsm_event_t root_handler(misc_fsm_t *m_fsm,misc_fsm_event_t m_event,void *param)
{

	(void)m_fsm;
	(void)m_event;
	(void)param;

	return MISC_FSM_EVENT_NULL;
}

//the fsm root
static misc_fsm_state_t fsm_root = 
{
	.parent				= NULL,
	.state_list.next	= NULL,
	.state_list.prev	= NULL,
	.handler			= root_handler,
	.name				= "ROOT",
	.level				= 0,

};

int16_t misc_fsm_state_create(misc_fsm_state_t *m_state,const char *m_name,\
							misc_state_event_handler_t m_handler,\
							misc_state_task_t m_task,\
							misc_fsm_state_t *m_parent)
{
	//parameters check
	MISC_ASSERT(m_state != NULL);
	MISC_ASSERT(m_handler != NULL);

	if(m_parent == NULL)
	{
		m_parent = (misc_fsm_state_t*)&fsm_root;
	}
	
	//set attribute
	m_state->name		= m_name;
	m_state->handler	= m_handler;
	m_state->task       = m_task;
	m_state->parent		= m_parent;
	m_state->level		= m_parent->level + 1;

	return SERVO_OK;

}



int16_t misc_fsm_create(misc_fsm_t *m_fsm, misc_fsm_state_t *m_initial)
{
	MISC_ASSERT(m_fsm != NULL);
	MISC_ASSERT(m_initial != NULL);

	m_fsm->current_state = m_initial;
	m_fsm->flag          = 0;
	
	m_fsm->func.dispatch = misc_fsm_dispatch;
	m_fsm->func.transfer = misc_fsm_transfer;
	m_fsm->func.task     = misc_fsm_task;

	return SERVO_OK;
}


int16_t misc_fsm_dispatch(misc_fsm_t *m_fsm,misc_fsm_event_t m_event , void *param)
{
	MISC_ASSERT(m_fsm != NULL);
	misc_fsm_state_t *m_state;

	m_state = m_fsm->current_state;

	while (m_event != MISC_FSM_EVENT_NULL)
	{
		if(m_state->handler != NULL)
		{
			m_event = m_state->handler(m_fsm,m_event,param);
			m_state = m_state->parent;
		}

	}
	
	return SERVO_OK;

}

int16_t misc_fsm_transfer(misc_fsm_t *m_fsm , misc_fsm_state_t *m_next , void *param)
{

	MISC_ASSERT(m_fsm != NULL);
	MISC_ASSERT(m_next != NULL);

	if(m_fsm->flag)
	{
		return SERVO_NG;
	}
	m_fsm->flag = 1;

	//list for enter and exit
	list_t list_exit;
	list_t list_enter;
	
	//Init list head
	INIT_LIST_HEAD(&list_exit);
	INIT_LIST_HEAD(&list_enter);


	
    // 1) Find the lowest common parent state
	misc_fsm_state_t *m_src = m_fsm->current_state;
	misc_fsm_state_t *m_dst = m_next;


	// 1a) Equalize the levels
	while (m_src->level != m_dst->level) 
	{
		if(m_src->level > m_dst->level)
		{
			list_add_tail(&m_src->state_list,&list_exit);
			m_src = m_src->parent;
		}
		else 
		{
			list_add_tail(&m_dst->state_list, &list_enter);
			m_dst = m_dst->parent;
		}
	
	}
    // 1b) find the common parent
	while (m_src != m_dst) 
	{
		list_add_tail(&m_src->state_list,&list_exit);
		m_src = m_src->parent;
		list_add_tail(&m_dst->state_list, &list_enter);
		m_dst = m_dst->parent;
	}

	// 2) Process all the exit events
	list_for_each_entry(m_src,&list_exit,state_list)
	{
		m_src->handler(m_fsm,MISC_FSM_EVENT_EXIT,param);
	}

	// 3) Process all the entry events
	list_for_each_entry(m_dst,&list_enter,state_list)
	{
		m_dst->handler(m_fsm,MISC_FSM_EVENT_ENTER,param);
	}

	m_fsm->current_state = m_next;

	m_fsm->flag = 0;

	return SERVO_OK;

}


int16_t misc_fsm_task(misc_fsm_t *m_fsm , void *param)
{
	MISC_ASSERT(m_fsm != NULL);

	if(m_fsm->current_state->task != NULL)
	{
		return m_fsm->current_state->task(m_fsm->current_state,param);
	}

	return SERVO_OK;
}















































