#include "app_servo_fsm.h"
#include "app_servo_driver.h"

//no ready state
#define NOREADY_STATE_NAME "servo_nready"
static  misc_fsm_event_t nready_state_event_handler(misc_fsm_t *m_fsm,misc_fsm_event_t m_event,void *param)
{

	app_servo_driver_pointer_t *p_servo = (app_servo_driver_pointer_t *)param;

	if(m_event == MISC_FSM_EVENT_ENTER)
	{
		return MISC_FSM_EVENT_NULL;
	}
	else if (m_event == MISC_FSM_EVENT_EXIT) 
	{
		return MISC_FSM_EVENT_NULL;
	}
	else if (m_event == SERVO_EVENT_1) 
	{
		//nready -->idle
		m_fsm->func.transfer(m_fsm,&p_servo->p_fsm->idle_state,param);
		return MISC_FSM_EVENT_NULL;
	}
	else
	{
		return MISC_FSM_EVENT_NULL;
	}

}

//idle state 
#define IDLE_STATE_NAME "servo_idle"
static  misc_fsm_event_t idle_state_event_handler(misc_fsm_t *m_fsm,misc_fsm_event_t m_event,void *param)
{
	//get pointer
	app_servo_driver_pointer_t *p_servo = (app_servo_driver_pointer_t *)param;

	if(m_event == MISC_FSM_EVENT_ENTER)
	{
		//set status word switch on disable
		//p_servo->p_fsm->status_word.bits.sod = 1;
		p_servo->p_fsm->status_word.all = ((p_servo->p_fsm->status_word.all & (~SERVO_STATUS_SERVO_MASK)) | SERVO_STATUS_SERVO_IDLE); 

		//hold the brake
		p_servo->p_object->cur.pwr.in_brake_disc_flag = SERVO_FALSE;

		return MISC_FSM_EVENT_NULL;
	}
	else if (m_event == MISC_FSM_EVENT_EXIT) 
	{
		p_servo->p_fsm->status_word.all = p_servo->p_fsm->status_word.all & SERVO_STATUS_SERVO_MASK;
		return MISC_FSM_EVENT_NULL;
	}
	else if (m_event == SERVO_EVENT_2) 
	{
		//TODO:add the handle for state transfer idle-->ready


		//idle-->ready
		m_fsm->func.transfer(m_fsm,&p_servo->p_fsm->ready_state,param);
		return MISC_FSM_EVENT_NULL;
	}
	else if (m_event == SERVO_EVENT_13) 
	{
		//TODO:add the handle for state transfer idle-->fault


		//idle-->fault
		m_fsm->func.transfer(m_fsm,&p_servo->p_fsm->fault_active_state,param);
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
	app_servo_driver_pointer_t *p_servo = (app_servo_driver_pointer_t *)param;
	(void)m_state;

	//TODO:add task for idle
	if(SERVO_APP_IDLE != p_servo->p_fsm->current_app_id)
	{
		p_servo->p_fsm->current_app_id  = SERVO_APP_IDLE;
	}


	return SERVO_OK;
}



//ready state 
#define READY_STATE_NAME "servo_ready"
static  misc_fsm_event_t ready_state_event_handler(misc_fsm_t *m_fsm,misc_fsm_event_t m_event,void *param)
{
	//get pointer
	app_servo_driver_pointer_t *p_servo = (app_servo_driver_pointer_t *)param;
	if(m_event == MISC_FSM_EVENT_ENTER)
	{

		p_servo->p_fsm->status_word.all = ((p_servo->p_fsm->status_word.all & (~SERVO_STATUS_SERVO_MASK)) | SERVO_STATUS_SERVO_READY);
		 
		return MISC_FSM_EVENT_NULL;
	}
	else if (m_event == MISC_FSM_EVENT_EXIT) 
	{
		p_servo->p_fsm->status_word.all = p_servo->p_fsm->status_word.all & SERVO_STATUS_SERVO_MASK;
		return MISC_FSM_EVENT_NULL;
	}
	else if (m_event == SERVO_EVENT_3) 
	{
		//TODO:add the handle for state transfer ready-->switch on

		//init the task
		//p_servo->p_task->servo_task[0][(int16_t)p_servo->p_fsm->cmd_app_id](p_servo->p_task,p_servo->p_object,p_servo->p_fsm);

		////enable the pwm output
		//p_servo->p_object->cur.drv.func.fp_drv_pwm_enable(&p_servo->p_object->cur.drv,\
		//													p_servo->p_object->cur.param.axis_num);

		////set the task id
		//p_servo->p_fsm->current_app_id = p_servo->p_fsm->cmd_app_id;

		//ready-->switch on
		m_fsm->func.transfer(m_fsm,&p_servo->p_fsm->switch_on_state,param);

		return MISC_FSM_EVENT_NULL;
	}
	else if (m_event == SERVO_EVENT_7) 
	{
		//TODO:add the handle for state transfer ready-->idle


		//idle-->ready
		m_fsm->func.transfer(m_fsm,&p_servo->p_fsm->idle_state,param);
		return MISC_FSM_EVENT_NULL;
	}
	else if (m_event == SERVO_EVENT_13) 
	{
		//TODO:add the handle for state transfer ready-->fault


		//ready-->fault
		m_fsm->func.transfer(m_fsm,&p_servo->p_fsm->fault_active_state,param);
		return MISC_FSM_EVENT_NULL;
	}
	else 
	{
		return MISC_FSM_EVENT_NULL;
	}

}

static int16_t ready_state_task(misc_fsm_state_t *m_state , void *param)
{
	(void)m_state;
	//get pointer
	app_servo_driver_pointer_t *p_servo = (app_servo_driver_pointer_t *)param;

	//TODO:add task for servo ready state
	if(SERVO_APP_IDLE != p_servo->p_fsm->current_app_id)
	{
		p_servo->p_fsm->current_app_id  = SERVO_APP_IDLE;
	}

	return SERVO_OK;
}



//switch on state 
#define SWITCH_ON_STATE_NAME "switch_on"
static  misc_fsm_event_t switch_on_state_event_handler(misc_fsm_t *m_fsm,misc_fsm_event_t m_event,void *param)
{

	//get pointer
	app_servo_driver_pointer_t *p_servo = (app_servo_driver_pointer_t *)param;
	if(m_event == MISC_FSM_EVENT_ENTER)
	{

		p_servo->p_fsm->status_word.all = ((p_servo->p_fsm->status_word.all & (~SERVO_STATUS_SERVO_MASK)) | SERVO_STATUS_SERVO_ON);
		
		//clear all buffer
		p_servo->p_task->func.fp_servo_task_var_init(p_servo->p_task);
	 
		return MISC_FSM_EVENT_NULL;
	}
	else if (m_event == MISC_FSM_EVENT_EXIT) 
	{
		p_servo->p_fsm->status_word.all = p_servo->p_fsm->status_word.all & SERVO_STATUS_SERVO_MASK;
		return MISC_FSM_EVENT_NULL;
	}
	else if (m_event == SERVO_EVENT_4) 
	{
		//TODO:add the handle for state transfer switch on-->op
		
		//set operation state
		//p_servo->p_fsm->status_word.all = ((p_servo->p_fsm->status_word.all & (~SERVO_STATUS_SERVO_MASK)) | SERVO_STATUS_SERVO_OP);

		//init the task
		p_servo->p_task->servo_task[0][(int16_t)p_servo->p_fsm->cmd_app_id](p_servo->p_task,p_servo->p_object,p_servo->p_fsm);

		//enable the pwm output
		p_servo->p_object->cur.drv.func.fp_drv_pwm_enable(&p_servo->p_object->cur.drv,\
															p_servo->p_object->cur.param.axis_num);

		//set the task id
		p_servo->p_fsm->current_app_id = p_servo->p_fsm->cmd_app_id;

		m_fsm->func.transfer(m_fsm,&p_servo->p_fsm->operation_state,param);

		return MISC_FSM_EVENT_NULL;
	}
	else if (m_event == SERVO_EVENT_6) 
	{
		//TODO:add the handle for state transfer switch on-->ready


		//switch on-->ready
		m_fsm->func.transfer(m_fsm,&p_servo->p_fsm->ready_state,param);
		return MISC_FSM_EVENT_NULL;
	}
	else if (m_event == SERVO_EVENT_10) 
	{
		//TODO:add the handle for state transfer switch on-->idle



		//switch on-->idle
		m_fsm->func.transfer(m_fsm,&p_servo->p_fsm->idle_state,param);
		return MISC_FSM_EVENT_NULL;
	}
	else if (m_event == SERVO_EVENT_13)
	{
		//TODO:add the handle for state transfer switch on-->fault


		//switch on-->fault
		m_fsm->func.transfer(m_fsm,&p_servo->p_fsm->fault_active_state,param);
		return MISC_FSM_EVENT_NULL;
	}
	else 
	{
		return MISC_FSM_EVENT_NULL;
	}


}

static int16_t switch_on_state_task(misc_fsm_state_t *m_state , void *param)
{
	//get pointer
	app_servo_driver_pointer_t *p_servo = (app_servo_driver_pointer_t *)param;
    (void)p_servo;
	(void)m_state;

	//TODO:add task for servo on state
	//clear command and command cache
	//p_servo->p_task->func.fp_servo_task_var_init(p_servo->p_task);
	//p_servo->p_fsm->func.servo_state_machine_reset(p_servo->p_fsm);


	return SERVO_OK;
}




//servo operation state 
#define SERVO_OP_STATE_NAME "servo_op"
static  misc_fsm_event_t servo_op_state_event_handler(misc_fsm_t *m_fsm,misc_fsm_event_t m_event,void *param)
{

	//get pointer
	app_servo_driver_pointer_t *p_servo = (app_servo_driver_pointer_t *)param;
	if(m_event == MISC_FSM_EVENT_ENTER)
	{
		//set state
		p_servo->p_fsm->status_word.all = ((p_servo->p_fsm->status_word.all & (~SERVO_STATUS_SERVO_MASK)) | SERVO_STATUS_SERVO_OP);

		//realse the brake
		if(SERVO_FALSE == p_servo->p_object->cur.pwr.in_brake_disc_flag)
		{
			p_servo->p_object->cur.pwr.in_brake_disc_flag = SERVO_TRUE;
		}

		return MISC_FSM_EVENT_NULL;
	}
	else if (m_event == MISC_FSM_EVENT_EXIT) 
	{
		p_servo->p_fsm->status_word.all = p_servo->p_fsm->status_word.all & SERVO_STATUS_SERVO_MASK;
		
		//close the pwm

		return MISC_FSM_EVENT_NULL;
	}
	else if (m_event == SERVO_EVENT_5) 
	{
		//TODO:add the handle for state transfer op-->servo on

		if(p_servo->p_fsm->current_app_id != SERVO_APP_STOP)
		{
			p_servo->p_task->servo_task[0][SERVO_APP_STOP](p_servo->p_task,p_servo->p_object,p_servo->p_fsm);
			//save the current id
			p_servo->p_task->task_id_lst = p_servo->p_fsm->current_app_id;
			//set the task id
			p_servo->p_fsm->current_app_id = SERVO_APP_STOP;
		}

		if(((p_servo->p_task->stop_flag == SERVO_TRUE) && (p_servo->p_task->task_id_lst != SERVO_APP_USER)) ||\
		   ((p_servo->p_object->seq.var.qs_flag == SERVO_TRUE) && (p_servo->p_task->task_id_lst == SERVO_APP_USER)))
		{
			p_servo->p_object->cur.pwr.in_brake_disc_flag = SERVO_FALSE;
		}
		else 
		{
			return MISC_FSM_EVENT_NULL;
		}

		if((SERVO_FALSE == p_servo->p_object->cur.pwr.brake_hold_flag) || \
			(SERVO_TRUE == p_servo->p_object->cur.pwr.ex_brake_disc_flag))
		{

			//disable the pwm output
			p_servo->p_object->cur.drv.func.fp_drv_pwm_disable(&p_servo->p_object->cur.drv,\
																	p_servo->p_object->cur.param.axis_num);

			// op-->servo on
			m_fsm->func.transfer(m_fsm,&p_servo->p_fsm->switch_on_state,param);
		}

		return MISC_FSM_EVENT_NULL;
	}
	else if (m_event == SERVO_EVENT_8) 
	{
		//TODO:add the handle for state transfer operation-->ready

		//init the stop task
		if(p_servo->p_fsm->current_app_id != SERVO_APP_STOP)
		{
			p_servo->p_task->servo_task[0][SERVO_APP_STOP](p_servo->p_task,p_servo->p_object,p_servo->p_fsm);
			//save the current id
			p_servo->p_task->task_id_lst = p_servo->p_fsm->current_app_id;
			//set the task id
			p_servo->p_fsm->current_app_id = SERVO_APP_STOP;
		}

		
		if(((p_servo->p_task->stop_flag == SERVO_TRUE) && (p_servo->p_task->task_id_lst != SERVO_APP_USER)) ||\
		   ((p_servo->p_object->seq.var.qs_flag == SERVO_TRUE) && (p_servo->p_task->task_id_lst == SERVO_APP_USER)))
		{
			p_servo->p_object->cur.pwr.in_brake_disc_flag = SERVO_FALSE;
		}
		else 
		{
			return MISC_FSM_EVENT_NULL;
		}

		if((SERVO_FALSE == p_servo->p_object->cur.pwr.brake_hold_flag) || \
			(SERVO_TRUE == p_servo->p_object->cur.pwr.ex_brake_disc_flag))
		{

			//disable the pwm output
			p_servo->p_object->cur.drv.func.fp_drv_pwm_disable(&p_servo->p_object->cur.drv,\
																	p_servo->p_object->cur.param.axis_num);
		
			//operation-->ready
			m_fsm->func.transfer(m_fsm,&p_servo->p_fsm->ready_state,param);
		}
		return MISC_FSM_EVENT_NULL;
	}
	else if (m_event == SERVO_EVENT_9) 
	{
		//TODO:add the handle for state transfer operation-->idle

		//init the stop task
		if(p_servo->p_fsm->current_app_id != SERVO_APP_STOP)
		{
			p_servo->p_task->servo_task[0][SERVO_APP_STOP](p_servo->p_task,p_servo->p_object,p_servo->p_fsm);
			//save the current id
			p_servo->p_task->task_id_lst = p_servo->p_fsm->current_app_id;
			//set the task id
			p_servo->p_fsm->current_app_id = SERVO_APP_STOP;
		}

		if(((p_servo->p_task->stop_flag == SERVO_TRUE) && (p_servo->p_task->task_id_lst != SERVO_APP_USER)) ||\
		   ((p_servo->p_object->seq.var.qs_flag == SERVO_TRUE) && (p_servo->p_task->task_id_lst == SERVO_APP_USER)))
		{
			p_servo->p_object->cur.pwr.in_brake_disc_flag = SERVO_FALSE;
		}
		else 
		{
			return MISC_FSM_EVENT_NULL;
		}
		
		if((SERVO_FALSE == p_servo->p_object->cur.pwr.brake_hold_flag) || \
			(SERVO_TRUE == p_servo->p_object->cur.pwr.ex_brake_disc_flag))
		{
			//disable the pwm output
			p_servo->p_object->cur.drv.func.fp_drv_pwm_disable(&p_servo->p_object->cur.drv,\
																	p_servo->p_object->cur.param.axis_num);
			//operation-->idle
			m_fsm->func.transfer(m_fsm,&p_servo->p_fsm->idle_state,param);
		}

		return MISC_FSM_EVENT_NULL;
	}
	else if (m_event == SERVO_EVENT_11) 
	{
		//TODO:add the handle for state transfer operation-->stop
		
		//init the stop task
		p_servo->p_task->servo_task[0][SERVO_APP_STOP](p_servo->p_task,p_servo->p_object,p_servo->p_fsm);
		//save the current id
		p_servo->p_task->task_id_lst = p_servo->p_fsm->current_app_id;
		//set the task id
		p_servo->p_fsm->current_app_id = SERVO_APP_STOP;

		//operation-->stop
		m_fsm->func.transfer(m_fsm,&p_servo->p_fsm->quick_stop_state,param);

		return MISC_FSM_EVENT_NULL;
	}
	else if (m_event == SERVO_EVENT_13)
	{
		//TODO:add the handle for state transfer operation-->fault

		//disable the pwm output
		p_servo->p_object->cur.drv.func.fp_drv_pwm_disable(&p_servo->p_object->cur.drv,\
																p_servo->p_object->cur.param.axis_num);
		//p_servo->p_object->cur.pwr.in_brake_disc_flag = SERVO_FALSE;
		//operation-->fault
		m_fsm->func.transfer(m_fsm,&p_servo->p_fsm->fault_active_state,param);
		return MISC_FSM_EVENT_NULL;
	}
	else 
	{
		return MISC_FSM_EVENT_NULL;
	}



}

static int16_t servo_op_state_task(misc_fsm_state_t *m_state , void *param)
{
	//get pointer
	app_servo_driver_pointer_t *p_servo = (app_servo_driver_pointer_t *)param;
	(void)m_state;

	//TODO:add task for servo operation state


	//check the brake status
	if(SERVO_TRUE != p_servo->p_object->cur.pwr.brake_hold_flag)
	{
		return SERVO_OK;
	}

	//set status word bit12 
	switch (p_servo->p_object->seq.param.user_mode) 
	{
		case APP_USER_CTRL_MODE_CSP:
		case APP_USER_CTRL_MODE_CSV:
		case APP_USER_CTRL_MODE_CST:

			USER_SW_SET_BIT12(p_servo->p_fsm->status_word.all);

		break;

		default:
		break;

	}

	//TODO:get the user command for every task(just for debug)
	switch (p_servo->p_fsm->current_app_id)
	{
		case SERVO_APP_AOA:
			//start
			p_servo->p_object->cur.adc.adc_adj_start = 1;
			break;
		case SERVO_APP_MIPA:
			//start
			p_servo->p_object->fpj.flux_adj_start = 1;
			p_servo->p_task->pos_adj_ref = p_servo->p_fsm->pos_adjr_tmp;
			break;
		case SERVO_APP_VOLD:
			p_servo->p_task->ua_ref      = p_servo->p_fsm->uar_tmp;
			p_servo->p_task->ub_ref      = p_servo->p_fsm->ubr_tmp;
			p_servo->p_task->uc_ref      = p_servo->p_fsm->ucr_tmp;

			p_servo->p_task->ud_ref      = p_servo->p_fsm->udr_tmp;
			p_servo->p_task->uq_ref      = p_servo->p_fsm->uqr_tmp;

			break;
	
		case SERVO_APP_CCLD:
			p_servo->p_task->id_ref      = p_servo->p_fsm->idr_tmp;
			p_servo->p_task->iq_ref      = p_servo->p_fsm->iqr_tmp;
		
			break;

		case SERVO_APP_VCLD:

			p_servo->p_task->spd_ref     = p_servo->p_fsm->spdr_tmp;
			p_servo->p_task->id_ref      = 0;

			break;
		case SERVO_APP_PCLD:
			if((p_servo->p_fsm->pos_stop_ref_tmp != p_servo->p_task->pos_stop_ref) ||\
			   (p_servo->p_fsm->vel_stop_ref_tmp != p_servo->p_task->vel_stop_ref) ||\
			   (p_servo->p_fsm->vmax_ref_tmp != p_servo->p_task->vmax_ref) ||\
			   (p_servo->p_fsm->acc_ref_tmp != p_servo->p_task->acc_ref) ||\
			   (p_servo->p_fsm->dec_ref_tmp != p_servo->p_task->dec_ref))
			{
				p_servo->p_task->pos_stop_ref = p_servo->p_fsm->pos_stop_ref_tmp;
				p_servo->p_task->vel_stop_ref = p_servo->p_fsm->vel_stop_ref_tmp;
				p_servo->p_task->vmax_ref     = p_servo->p_fsm->vmax_ref_tmp;
				p_servo->p_task->acc_ref      = p_servo->p_fsm->acc_ref_tmp;
				p_servo->p_task->dec_ref      = p_servo->p_fsm->dec_ref_tmp;

				p_servo->p_task->pos_update = SERVO_TRUE;
			}
			break;

		case SERVO_APP_JRAT:
		
			//FIXME:Just for test
			p_servo->p_task->jrate_ref = p_servo->p_fsm->jrate_ref_tmp;
			p_servo->p_task->id_ref      = 0;
			if(p_servo->p_object->jrat.jrate_start == JRATE_INITIAL)
			{
				p_servo->p_object->jrat.jrate_start = JRATE_CW_START;
			}
		break;
		case SERVO_APP_PREC:

			p_servo->p_task->pre_ref     = p_servo->p_fsm->pre_ref_tmp;
			p_servo->p_task->id_ref      = 0;

			if((p_servo->p_fsm->pos_stop_ref_tmp != p_servo->p_task->pos_stop_ref) ||\
			   (p_servo->p_fsm->vel_stop_ref_tmp != p_servo->p_task->vel_stop_ref) ||\
			   (p_servo->p_fsm->vmax_ref_tmp != p_servo->p_task->vmax_ref) ||\
			   (p_servo->p_fsm->acc_ref_tmp != p_servo->p_task->acc_ref) ||\
			   (p_servo->p_fsm->dec_ref_tmp != p_servo->p_task->dec_ref))
			{
				p_servo->p_task->pos_stop_ref = p_servo->p_fsm->pos_stop_ref_tmp;
				p_servo->p_task->vel_stop_ref = p_servo->p_fsm->vel_stop_ref_tmp;
				p_servo->p_task->vmax_ref     = p_servo->p_fsm->vmax_ref_tmp;
				p_servo->p_task->acc_ref      = p_servo->p_fsm->acc_ref_tmp;
				p_servo->p_task->dec_ref      = p_servo->p_fsm->dec_ref_tmp;

				p_servo->p_task->pos_update = SERVO_TRUE;
			}

			break;

		case SERVO_APP_USER:

			switch (p_servo->p_object->seq.param.ctrl_mode) 
			{
			
				case SERVO_CTRL_POS:
					if((p_servo->p_fsm->pos_stop_ref_tmp != p_servo->p_task->pos_stop_ref) ||\
				   (p_servo->p_fsm->vel_stop_ref_tmp != p_servo->p_task->vel_stop_ref) ||\
				   (p_servo->p_fsm->vmax_ref_tmp != p_servo->p_task->vmax_ref) ||\
				   (p_servo->p_fsm->acc_ref_tmp != p_servo->p_task->acc_ref) ||\
				   (p_servo->p_fsm->dec_ref_tmp != p_servo->p_task->dec_ref))
				{
					p_servo->p_task->pos_stop_ref = p_servo->p_fsm->pos_stop_ref_tmp;
					p_servo->p_task->vel_stop_ref = p_servo->p_fsm->vel_stop_ref_tmp;
					p_servo->p_task->vmax_ref     = p_servo->p_fsm->vmax_ref_tmp;
					p_servo->p_task->acc_ref      = p_servo->p_fsm->acc_ref_tmp;
					p_servo->p_task->dec_ref      = p_servo->p_fsm->dec_ref_tmp;

				}
				break;

				case SERVO_CTRL_SPD:
					if(p_servo->p_task->spd_ref != p_servo->p_fsm->spdr_tmp)
					{
						p_servo->p_task->spd_ref     = p_servo->p_fsm->spdr_tmp;
					}
				break;

				case SERVO_CTRL_TRQ:
					p_servo->p_task->iq_ref = p_servo->p_fsm->iqr_tmp;
				break;
				default:

				break;
		
			}

		default:

			break;
	}

	return SERVO_OK;
}




//servo stop state 
#define SERVO_STOP_STATE_NAME "servo_stop"
static  misc_fsm_event_t servo_stop_state_event_handler(misc_fsm_t *m_fsm,misc_fsm_event_t m_event,void *param)
{

	//get pointer
	app_servo_driver_pointer_t *p_servo = (app_servo_driver_pointer_t *)param;
	if(m_event == MISC_FSM_EVENT_ENTER)
	{
		p_servo->p_fsm->status_word.all = ((p_servo->p_fsm->status_word.all & (~SERVO_STATUS_SERVO_MASK)) | SERVO_STATUS_SERVO_QS);
		return MISC_FSM_EVENT_NULL;
	}
	else if (m_event == MISC_FSM_EVENT_EXIT) 
	{
		p_servo->p_fsm->status_word.all = p_servo->p_fsm->status_word.all & SERVO_STATUS_SERVO_MASK;
		return MISC_FSM_EVENT_NULL;
	}
	else if (m_event == SERVO_EVENT_12) 
	{
		//TODO:add the handle for state transfer stop-->idle
		p_servo->p_object->cur.pwr.in_brake_disc_flag = SERVO_FALSE;

		if((SERVO_FALSE == p_servo->p_object->cur.pwr.brake_hold_flag) || \
			(SERVO_TRUE == p_servo->p_object->cur.pwr.ex_brake_disc_flag))
		{
			//disable the pwm output
			p_servo->p_object->cur.drv.func.fp_drv_pwm_disable(&p_servo->p_object->cur.drv,\
																	p_servo->p_object->cur.param.axis_num);
			//p_servo->p_object->cur.pwr.in_brake_disc_flag = SERVO_FALSE;
			//stop-->idle
			m_fsm->func.transfer(m_fsm,&p_servo->p_fsm->idle_state,param);
		}
		return MISC_FSM_EVENT_NULL;
	}
	else if (m_event == SERVO_EVENT_16) 
	{
		//TODO:add the handle for state transfer stop-->operation

		//init the task
		p_servo->p_task->servo_task[0][(int16_t)p_servo->p_fsm->cmd_app_id](p_servo->p_task,p_servo->p_object,p_servo->p_fsm);

		//clear cmd cache
		p_servo->p_fsm->func.servo_state_machine_reset(p_servo->p_fsm);
		p_servo->p_task->func.fp_servo_task_var_init(p_servo->p_task);

		//set the task id
		p_servo->p_fsm->current_app_id = p_servo->p_fsm->cmd_app_id;
		
		//stop-->operation
		m_fsm->func.transfer(m_fsm,&p_servo->p_fsm->operation_state,param);
		return MISC_FSM_EVENT_NULL;
	}
	else if (m_event == SERVO_EVENT_13)
	{
		//TODO:add the handle for state transfer stop-->fault reaction active

		//disable the pwm output
		p_servo->p_object->cur.drv.func.fp_drv_pwm_disable(&p_servo->p_object->cur.drv,\
																p_servo->p_object->cur.param.axis_num);
	
		//p_servo->p_object->cur.pwr.in_brake_disc_flag = SERVO_FALSE;

                                                                      		
		//stop-->fault
		m_fsm->func.transfer(m_fsm,&p_servo->p_fsm->fault_active_state,param);
		return MISC_FSM_EVENT_NULL;
	}
	else 
	{
		return MISC_FSM_EVENT_NULL;
	}

}


static int16_t servo_stop_state_task(misc_fsm_state_t *m_state , void *param)
{
	//get pointer
	(void)m_state;
	(void)param;
	//app_servo_driver_pointer_t *p_servo = (app_servo_driver_pointer_t *)param;

	//TODO:add task for servo stop state
	
	
	return SERVO_OK;
}

//servo fault active state 
#define SERVO_FAULT_ACTIVE_STATE_NAME "servo_active_fault"
static  misc_fsm_event_t servo_fault_active_state_event_handler(misc_fsm_t *m_fsm,misc_fsm_event_t m_event,void *param)
{
	//get pointer
	app_servo_driver_pointer_t *p_servo = (app_servo_driver_pointer_t *)param;
	if(m_event == MISC_FSM_EVENT_ENTER)
	{
		//fault active
		p_servo->p_fsm->status_word.all = ((p_servo->p_fsm->status_word.all & (~SERVO_STATUS_SERVO_MASK)) | SERVO_STATUS_SERVO_FRA);
		
		//open db
		p_servo->p_object->cur.db.func.fp_dynamic_brake_open(&p_servo->p_object->cur.db,\
																p_servo->p_object,\
																p_servo->p_object->cur.param.axis_num);
		p_servo->p_object->cur.db.db_on_flag = SERVO_TRUE;	

		return MISC_FSM_EVENT_NULL;
	}
	else if (m_event == MISC_FSM_EVENT_EXIT) 
	{
		//disable db
		p_servo->p_object->cur.db.db_on_flag = SERVO_FALSE;

		p_servo->p_object->cur.db.func.fp_dynamic_brake_close(&p_servo->p_object->cur.db,\
																p_servo->p_object,\
																p_servo->p_object->cur.param.axis_num);
		
		return MISC_FSM_EVENT_NULL;
	}
	else if (m_event == SERVO_EVENT_14) 
	{
		//DONE:add the handle for state transfer fault reaction active-->fault
		
		//fault active-->fault
		m_fsm->func.transfer(m_fsm,&p_servo->p_fsm->fault_state,param);
		return MISC_FSM_EVENT_NULL;
	}
	else 
	{
		return MISC_FSM_EVENT_NULL;
	}

}

static int16_t servo_fault_active_state_task(misc_fsm_state_t *m_state , void *param)
{
	//get pointer
	(void)m_state;
	(void)param;

	app_servo_driver_pointer_t *p_servo = (app_servo_driver_pointer_t *)param;
	
	//set as idle task
	if(SERVO_APP_IDLE != p_servo->p_fsm->current_app_id)
	{
		p_servo->p_fsm->current_app_id  = SERVO_APP_IDLE;
	}

	return SERVO_OK;
}


//servo fault state 
#define SERVO_FAULT_STATE_NAME "servo_fault"
static  misc_fsm_event_t servo_fault_state_event_handler(misc_fsm_t *m_fsm,misc_fsm_event_t m_event,void *param)
{
	//get pointer
	app_servo_driver_pointer_t *p_servo = (app_servo_driver_pointer_t *)param;
	if(m_event == MISC_FSM_EVENT_ENTER)
	{
		//fault reaction active enter fault
		hal_core_notice_fault(gdev_group.p_core);

		//close brake
		p_servo->p_object->cur.pwr.in_brake_disc_flag = SERVO_FALSE;

		p_servo->p_fsm->status_word.all = ((p_servo->p_fsm->status_word.all & (~SERVO_STATUS_SERVO_MASK)) | SERVO_STATUS_SERVO_FAULT);

		return MISC_FSM_EVENT_NULL;
	}
	else if (m_event == MISC_FSM_EVENT_EXIT) 
	{
		hal_core_clear_fault(gdev_group.p_core);

		p_servo->p_fsm->status_word.all = p_servo->p_fsm->status_word.all & SERVO_STATUS_SERVO_MASK;
		return MISC_FSM_EVENT_NULL;
	}
	else if (m_event == SERVO_EVENT_15) 
	{
		//DONE:add the handle for state transfer fault-->idle
		hal_core_clear_fault(gdev_group.p_core);
		
		//set the clear alarm flag true
		//p_servo->p_task->clr_alarm = SERVO_TRUE;
		
		if(p_servo->p_fsm->servo_ready)
		{
			//fault-->idle
			m_fsm->func.transfer(m_fsm,&p_servo->p_fsm->idle_state,param);
		}

		return MISC_FSM_EVENT_NULL;
	}
	else 
	{
		return MISC_FSM_EVENT_NULL;
	}

}

static int16_t servo_fault_state_task(misc_fsm_state_t *m_state , void *param)
{
	//get pointer
	(void)m_state;
	app_servo_driver_pointer_t *p_servo = (app_servo_driver_pointer_t *)param;

	//TODO:add task for servo fault state
	if(SERVO_APP_IDLE != p_servo->p_fsm->current_app_id)
	{
		p_servo->p_fsm->current_app_id  = SERVO_APP_IDLE;
	}
	
	return SERVO_OK;
}



int16_t app_servo_state_init(struct app_servo_state *m_fsm)
{
	//servo no ready
	misc_fsm_state_create(&m_fsm->nready_state,NOREADY_STATE_NAME,\
							nready_state_event_handler, NULL,NULL);
	//servo idle
	misc_fsm_state_create(&m_fsm->idle_state,IDLE_STATE_NAME,\
							idle_state_event_handler, idle_state_task,NULL);
	//servo ready
	misc_fsm_state_create(&m_fsm->ready_state,READY_STATE_NAME,\
							ready_state_event_handler, ready_state_task,NULL);
	//servo on
	misc_fsm_state_create(&m_fsm->switch_on_state,SWITCH_ON_STATE_NAME,\
							 switch_on_state_event_handler, switch_on_state_task,NULL);
	//servo operation
	misc_fsm_state_create(&m_fsm->operation_state,SERVO_OP_STATE_NAME,\
							 servo_op_state_event_handler, servo_op_state_task,NULL);
	//servo stop
	misc_fsm_state_create(&m_fsm->quick_stop_state,SERVO_STOP_STATE_NAME,\
							 servo_stop_state_event_handler, servo_stop_state_task,NULL);
	//servo fault active 
	misc_fsm_state_create(&m_fsm->fault_active_state,SERVO_FAULT_ACTIVE_STATE_NAME,\
							 servo_fault_active_state_event_handler, servo_fault_active_state_task,NULL);
	//servo fault 
	misc_fsm_state_create(&m_fsm->fault_state,SERVO_FAULT_STATE_NAME,\
							 servo_fault_state_event_handler, servo_fault_state_task,NULL);

	//servo fsm-->nready
	misc_fsm_create(&m_fsm->fsm, &m_fsm->nready_state);

	//variable set
	m_fsm->control_word_temp.all = 0x0000;
	m_fsm->control_word_last.all = 0x0000;
	m_fsm->control_word.all      = 0x0000;
	m_fsm->status_word.all       = 0x0000;

	m_fsm->soft_on     = SERVO_FALSE;
	m_fsm->alarm_on    = SERVO_FALSE;
	m_fsm->servo_ready = SERVO_FALSE;

	m_fsm->current_app_id = SERVO_APP_IDLE;
	m_fsm->last_app_id    = SERVO_APP_IDLE;
	m_fsm->cmd_app_id_tmp = SERVO_USER_TASK_ID;
	m_fsm->cmd_app_id     = SERVO_USER_TASK_ID;
	

	//cmd cache set
	m_fsm->idr_tmp = 0;
	m_fsm->iqr_tmp = 0;
	m_fsm->uar_tmp = 0;
	m_fsm->ubr_tmp = 0;
	m_fsm->ucr_tmp = 0;
	m_fsm->udr_tmp = 0;
	m_fsm->uqr_tmp = 0;
	m_fsm->spdr_tmp = 0;
	m_fsm->posr_tmp = 0;
	m_fsm->pos_adjr_tmp = 0;


	//function init
	m_fsm->func.servo_state_machine       = app_servo_state_machine;
	m_fsm->func.servo_state_machine_reset = app_servo_state_machine_reset;

	//
	return SERVO_OK;
}

int16_t app_servo_state_machine_reset(struct app_servo_state *m_fsm)
{
	//variable set
	//m_fsm->control_word_temp.all = 0x0000;
	//m_fsm->control_word_last.all = 0x0000;
	//m_fsm->control_word.all      = 0x0000;
	//m_fsm->status_word.all       = 0x0000;

	//m_fsm->soft_on     = SERVO_FALSE;
	//m_fsm->alarm_on    = SERVO_FALSE;
	//m_fsm->servo_ready = SERVO_FALSE;

	//m_fsm->current_app_id = SERVO_APP_IDLE;
	//m_fsm->cmd_app_id_tmp = SERVO_APP_IDLE;
	//m_fsm->cmd_app_id     = SERVO_APP_IDLE;
	//m_fsm->last_app_id    = SERVO_APP_IDLE;

	//cmd cache set
	m_fsm->idr_tmp = 0;
	m_fsm->iqr_tmp = 0;
	m_fsm->uar_tmp = 0;
	m_fsm->ubr_tmp = 0;
	m_fsm->ucr_tmp = 0;
	m_fsm->udr_tmp = 0;
	m_fsm->uqr_tmp = 0;
	m_fsm->spdr_tmp = 0;
	m_fsm->posr_tmp = 0;
	m_fsm->pos_adjr_tmp = 0;
	m_fsm->jrate_ref_tmp = 0;

	//pcld for planning
	m_fsm->pos_stop_ref_tmp = 0;				
	m_fsm->vel_stop_ref_tmp = 0;
	m_fsm->vmax_ref_tmp     = 0;
	m_fsm->acc_ref_tmp      = 0;
	m_fsm->dec_ref_tmp      = 0;

	return SERVO_OK;

}

static misc_fsm_event_t get_event_from_control_word(servo_state_machine_t *m_state)
{
	//pointer check
	if(m_state != NULL)
	{
		//get control bits
		switch (m_state->control_word.all & 0xF) 
		{
			case SERVO_CMD_SHUT_DOWN0:
			case SERVO_CMD_SHUT_DOWN1:
				if(m_state->fsm.current_state == &m_state->idle_state)
				{
					return SERVO_EVENT_2;
				}
				else if (m_state->fsm.current_state == &m_state->switch_on_state) 
				{
					return SERVO_EVENT_6;
				}
				else if (m_state->fsm.current_state == &m_state->operation_state) 
				{
					return SERVO_EVENT_8;
				}
				else 
				{
					return MISC_FSM_EVENT_NULL;
				}

			break;

			case SERVO_CMD_SWITCH_ON0:
				if(m_state->fsm.current_state == &m_state->ready_state)
				{
					return SERVO_EVENT_3;
				}
				else if (m_state->fsm.current_state == &m_state->operation_state) 
				{
					return SERVO_EVENT_5;
				}
				else 
				{
					return MISC_FSM_EVENT_NULL;
				}

			break;
			case SERVO_CMD_ENABLE_OPENRATION:
				if(m_state->fsm.current_state == &m_state->ready_state)
				{
					return SERVO_EVENT_3;
				}
				else if (m_state->fsm.current_state == &m_state->switch_on_state) 
				{
					return SERVO_EVENT_4;
				}
				else if(m_state->fsm.current_state == &m_state->quick_stop_state) 
				{
					return SERVO_EVENT_16;
				}
				else 
				{
					return MISC_FSM_EVENT_NULL;
				}

			break;
			case SERVO_CMD_DISABLE_VOLTAGE0:
			case SERVO_CMD_DISABLE_VOLTAGE1:
			case SERVO_CMD_DISABLE_VOLTAGE2:
			case SERVO_CMD_DISABLE_VOLTAGE3:
			case SERVO_CMD_DISABLE_VOLTAGE4:
			case SERVO_CMD_DISABLE_VOLTAGE5:
			case SERVO_CMD_DISABLE_VOLTAGE6:
			case SERVO_CMD_DISABLE_VOLTAGE7:
				if(m_state->fsm.current_state == &m_state->ready_state)
				{
					return SERVO_EVENT_7;
				}
				else if (m_state->fsm.current_state == &m_state->switch_on_state) 
				{
					return SERVO_EVENT_10;
				}
				else if (m_state->fsm.current_state == &m_state->operation_state) 
				{
					return SERVO_EVENT_9;
				}
				else if (m_state->fsm.current_state == &m_state->quick_stop_state) 
				{
					return SERVO_EVENT_12;
				}
				else 
				{
					return MISC_FSM_EVENT_NULL;
				}
			break;

			case SERVO_CMD_QUICK_STOP0:
			case SERVO_CMD_QUICK_STOP1:
			case SERVO_CMD_QUICK_STOP2:
			case SERVO_CMD_QUICK_STOP3:
				if(m_state->fsm.current_state == &m_state->ready_state)
				{
					return SERVO_EVENT_7;
				}
				else if (m_state->fsm.current_state == &m_state->switch_on_state) 
				{
					return SERVO_EVENT_10;
				}
				else if (m_state->fsm.current_state == &m_state->operation_state) 
				{
					return SERVO_EVENT_11;
				}
				else 
				{
					return MISC_FSM_EVENT_NULL;
				}

			break;

			default:
				return MISC_FSM_EVENT_NULL;
			break;
		}

	}

	return MISC_FSM_EVENT_NULL;
}

//
int16_t app_servo_state_machine(void *m_state,void *m_task,void *m_obj)
{
	//get pointer
	servo_state_machine_t	*m_pstate	= (servo_state_machine_t *)m_state;
    servo_task_t			*m_ptask	= (servo_task_t *)m_task;
    servo_object_t			*m_pobj		= (servo_object_t *)m_obj;

	//set pointer for fsm event handler
	app_servo_driver_pointer_t p_servo = 
	{
		.p_fsm    = m_pstate,
		.p_object = m_pobj,
		.p_task   = m_ptask, 
	};
	
	//state event
	misc_fsm_event_t m_event = MISC_FSM_EVENT_NULL;

	//get control word from cache
	if((m_pstate->control_word_temp.all & SERVO_CMD_HALT_MASK))
	{
		//halt function handle step into quickstop
		m_pstate->control_word.all =  ((m_pstate->control_word_temp.all & (~SERVO_CMD_MASK)) | SERVO_CMD_QUICK_STOP3);
	}
	else 
	{
		m_pstate->control_word.all = m_pstate->control_word_temp.all;
	}

	//servo mode get
	if(((m_pstate->cmd_app_id_tmp & 0xFF00) == 0xDC00))
	{
		//run into user mode
		m_pstate->cmd_app_id = SERVO_MAX_TASK_NUM;
	}
	else 
	{
		//run into debug mode
		m_pstate->cmd_app_id   = (m_pstate->cmd_app_id_tmp & 0xFF);
	}

	//get softswitch and alarm state for servo ready signal
	m_pstate->soft_on		= m_pobj->cur.pwr.soft_start_flag;
	m_pstate->alarm_on		= (!m_pobj->cur.alm.alarm);
	m_pstate->servo_ready	=  m_pstate->soft_on & m_pstate->alarm_on;

//get fsm event==========================================================================

	//set fault event or get event from control word
	if(m_pstate->servo_ready)
	{
		//no alarm
		//get event from control word
		m_event = get_event_from_control_word(m_pstate);

	}
	else 
	{
		//error occurs(trigger fault active event)
		m_event = SERVO_EVENT_13;
	}

	//fault reaction active
	if(m_pstate->fsm.current_state == &m_pstate->fault_active_state)
	{	
		//deceleration process is completed
		int32_t mot_spd = QABS(m_pobj->cur.rsv.mot_spd);
		if(mot_spd <= m_pobj->cur.db.param.stop_spd_lim)
		{
			//transfer state fault
			m_event = SERVO_EVENT_14;
		}
	}

	//fault reset
	if(m_pstate->fsm.current_state == &m_pstate->fault_state)
	{
		//clear event
		m_event = MISC_FSM_EVENT_NULL;

		//reset fault
		if(((1 == m_pstate->control_word.bits.fr) && \
		    (0 == m_pstate->control_word_last.bits.fr)))
		{
			//set the clear alarm flag true
			m_ptask->clr_alarm = SERVO_TRUE;
			
		}
		
		//alarm is cleared
		if(m_pstate->servo_ready)
		{
			m_event = SERVO_EVENT_15;
		}
		
	}

	//wait self check done
	if((m_pstate->fsm.current_state == &m_pstate->nready_state) &&\
		(m_pobj->cur.alm.self_check_flag == SERVO_TRUE))
	{
		m_event = SERVO_EVENT_1;
	}

	//qucik stop
	if((m_pstate->fsm.current_state == &m_pstate->quick_stop_state) &&\
		(m_pstate->cmd_app_id == SERVO_MAX_TASK_NUM) &&(m_pobj->seq.var.qs_flag == SERVO_TRUE))
	{
		switch (m_pobj->seq.param.qs_mode) 
		{

			case 1:
			case 2:
			case 3:
				//step into switch on disable
				m_event = SERVO_EVENT_12;
			break;
			default:

			break;
		}
	}

//end of get event=======================================================================


	//fsm dispatch
	m_pstate->fsm.func.dispatch(&m_pstate->fsm,m_event,&p_servo);


	//current state task
	m_pstate->fsm.func.task(&m_pstate->fsm,&p_servo);
	

	//save controlword
	m_pstate->control_word_last = m_pstate->control_word;

	return SERVO_OK;

}



