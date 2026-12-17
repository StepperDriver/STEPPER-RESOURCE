#ifndef __MISC_FSM_H
#define __MISC_FSM_H

#include "misc_basic.h"
#include "misc_list.h"

#ifdef __cplusplus
extern "C" {
#endif

enum
{
	MISC_FSM_EVENT_NULL  = 0,
	MISC_FSM_EVENT_ENTER = 1,
	MISC_FSM_EVENT_EXIT	 = 2,

	MISC_FSM_EVENT_USER  = 16,
};


typedef int16_t					misc_fsm_event_t;
typedef struct misc_fsm_state	misc_fsm_state_t;
typedef struct misc_fsm			misc_fsm_t;

typedef misc_fsm_event_t(*misc_state_event_handler_t)(misc_fsm_t *m_fsm,misc_fsm_event_t m_event,void *param);
typedef int16_t(*misc_state_task_t)(misc_fsm_state_t *m_fsm,void *param);


struct misc_fsm_state
{

	misc_fsm_state_t *parent;					//parent stste
	list_t           state_list;				//head list
	misc_state_event_handler_t handler;			//state event handler
	misc_state_task_t task;						//state task handler
	const char *name;							//the name of state 
	uint8_t level;								//the level of the state

};


struct misc_fsm
{
	misc_fsm_state_t *current_state;			//current state
	
	uint8_t flag;								//flag for recursion

	struct
	{

		int16_t (*dispatch)(misc_fsm_t *m_fsm , misc_fsm_event_t m_event , void *param);
		int16_t (*transfer)(misc_fsm_t *m_fsm , misc_fsm_state_t *m_next , void *param);
		int16_t (*task)(misc_fsm_t *m_fsm , void *param);

	}func;
};

#define MISC_FSM_CURRENT_STATE(m_fsm) (m_fsm->current_state)

int16_t misc_fsm_state_create(misc_fsm_state_t *m_state,const char *m_name,\
							misc_state_event_handler_t m_handler,\
							misc_state_task_t m_task,\
							misc_fsm_state_t *m_parent);

int16_t misc_fsm_create(misc_fsm_t *m_fsm , misc_fsm_state_t *m_initial);


int16_t misc_fsm_dispatch(misc_fsm_t *m_fsm , misc_fsm_event_t m_event , void *param);
int16_t misc_fsm_transfer(misc_fsm_t *m_fsm , misc_fsm_state_t *m_next , void *param);
int16_t misc_fsm_task(misc_fsm_t *m_fsm , void *param);





























#ifdef __cplusplus
}
#endif


#endif
