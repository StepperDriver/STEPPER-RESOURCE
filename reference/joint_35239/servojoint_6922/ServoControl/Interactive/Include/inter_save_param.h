#ifndef __INTER_SAVE_PARAM
#define __INTER_SAVE_PARAM

#include "misc_basic.h"
#include "misc_fsm.h"

#ifdef __cplusplus
extern "C"{
#endif

enum 
{

	INTER_EVENT_1 = MISC_FSM_EVENT_USER + 0,
	INTER_EVENT_2 = MISC_FSM_EVENT_USER + 1,
	INTER_EVENT_3 = MISC_FSM_EVENT_USER + 2,
	INTER_EVENT_4 = MISC_FSM_EVENT_USER + 3,
	INTER_EVENT_5 = MISC_FSM_EVENT_USER + 4,
	INTER_EVENT_6 = MISC_FSM_EVENT_USER + 4,
};


typedef struct inter_save_param
{
	misc_fsm_t			fsm;			//FSM

	misc_fsm_state_t	idle_state;		//idle
	misc_fsm_state_t	write_state;	//write param
	misc_fsm_state_t	verify_state;	//verify param
	misc_fsm_state_t	rwrite_state;	//rewrite the wrong params


	uint16_t index;			//the index need to save
	uint16_t rindex;		//the index need rewrite
	uint8_t  save_index;	//the flag for save index
	uint8_t  save_all;		//the flag for save all index
	int32_t count_node;		//counting for index num 

	struct
	{
		int16_t(*fp_init)(struct inter_save_param *m_save);
		int16_t(*fp_task)(struct inter_save_param *m_save);
	}func;


}inter_save_param_t;



int16_t inter_save_init(struct inter_save_param *m_save);
int16_t inter_save_task(struct inter_save_param *m_save);






#ifdef __cplusplus
}
#endif

#endif

