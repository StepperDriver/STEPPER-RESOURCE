#include "app_servo_home.h"
#include "app_servo_object.h"
#include "inter_memory_list.h"
#include "sev_fram_operate.h"


//encoder handle

static int32_t _enc_align(servo_object_t  *p_obj)
{
    int32_t diff = 0;
    int32_t ltmp,ltemp;

    diff = p_obj->cur.rsv.pos3_org - p_obj->cur.rsv.pos2_org;

    ltmp  = p_obj->cur.rsv.param.line_num_trd >> 1;

    ltemp = (diff + ltmp) % p_obj->cur.rsv.param.line_num_trd;
    if(ltemp < 0) ltemp += p_obj->cur.rsv.param.line_num_trd;
    ltemp -= ltmp;

    ltemp = p_obj->cur.rsv.pos2_org + p_obj->cur.rsv.pos2_org + ltemp;

    ltemp = (p_obj->cur.rsv.param.line_num_pctl + ltemp) % p_obj->cur.rsv.param.line_num_pctl;

    return ltemp;
}


//parent state for searching home--------------------------------------------------------------------------
static misc_fsm_event_t _search_home_root_handler(misc_fsm_t *m_fsm,misc_fsm_event_t m_event,void *param)
{

	(void)m_fsm;
	(void)m_event;
	(void)param;

	return MISC_FSM_EVENT_NULL;
}

//the search home fsm root
static misc_fsm_state_t _search_home_fsm_root = 
{
	.parent				= NULL,
	.state_list.next	= NULL,
	.state_list.prev	= NULL,
	.handler			= _search_home_root_handler,
	.name				= "SEARCH_HOME_ROOT",
	.level				= 0,

};


//idle state ----------------------------------------------------------------------------------------------
#define SEARCH_HOME_IDLE_STATE_NAME "idle_state"
static  misc_fsm_event_t idle_state_event_handler(misc_fsm_t *m_fsm,misc_fsm_event_t m_event,void *param)
{
	//get pointer
    
    servo_object_t        *p_obj   = (servo_object_t *)param;

    if(m_event == MISC_FSM_EVENT_ENTER)
	{
        

		return MISC_FSM_EVENT_NULL;
	}
    else if (m_event == SEARCH_HOME_EVENT_1) 
    {
        //TODO:add the handle for state transfer idle-->ready
        p_obj->seq.home.var.home_finish = SERVO_FALSE;
        p_obj->seq.home.var.ready_flag = SERVO_FALSE;
        
        m_fsm->func.transfer(m_fsm,&p_obj->seq.home.fsm.ready_search_state,param);

        return MISC_FSM_EVENT_NULL;
    }
    else if (m_event == MISC_FSM_EVENT_EXIT) 
	{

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
    servo_object_t        *p_obj   = (servo_object_t *)param;

    //set position command
    p_obj->seq.home.var.home_dpos_out = 0;

	return SERVO_OK;
}

//ready state----------------------------------------------------------------------------------------------
#define SEARCH_HOME_READY_STATE_NAME "ready_state"
static  misc_fsm_event_t ready_state_event_handler(misc_fsm_t *m_fsm,misc_fsm_event_t m_event,void *param)
{
	//get pointer
    servo_object_t        *p_obj   = (servo_object_t *)param;
    int32_t kx,ky;

    if(m_event == MISC_FSM_EVENT_ENTER)
	{
        p_obj->seq.home.var.home_search_cnt = 0;
        p_obj->seq.home.var.ready_flag = SERVO_FALSE;

		return MISC_FSM_EVENT_NULL;
	}
    else if (m_event == SEARCH_HOME_EVENT_2)
    {
        //TODO: plan traj
#if 0
        p_obj->seq.home.traj.func.var_reset(&p_obj->seq.home.traj);
        p_obj->seq.home.traj.param.mode = TRAJ_MODE_TARPEZPIDAL;
        //planning
        p_obj->seq.home.traj.func.plan(&p_obj->seq.home.traj,&p_obj->seq.home.var.home_pos_start_ref,\
                                        &p_obj->seq.home.var.home_pos_stop_ref,&p_obj->seq.home.var.home_vel_start_ref,\
                                        &p_obj->seq.home.var.home_vel_stop_ref,&p_obj->seq.home.var.home_vel_max_ref,\
                                        &p_obj->seq.home.var.home_acc_ref,&p_obj->seq.home.var.home_dec_ref);
#endif
        m_fsm->func.transfer(m_fsm,&p_obj->seq.home.fsm.search_switch_state,param);
        return MISC_FSM_EVENT_NULL;
    }
    else if(m_event == SEARCH_HOME_EVENT_6)
    {
#if 0
        p_obj->seq.home.traj.func.var_reset(&p_obj->seq.home.traj);
        p_obj->seq.home.traj.param.mode = TRAJ_MODE_TARPEZPIDAL;
        //planning
        p_obj->seq.home.traj.func.plan(&p_obj->seq.home.traj,&p_obj->seq.home.var.home_pos_start_ref,\
                                        &p_obj->seq.home.var.home_pos_stop_ref,&p_obj->seq.home.var.home_vel_start_ref,\
                                        &p_obj->seq.home.var.home_vel_stop_ref,&p_obj->seq.home.var.home_vel_max_ref,\
                                        &p_obj->seq.home.var.home_acc_ref,&p_obj->seq.home.var.home_dec_ref);
#endif
        m_fsm->func.transfer(m_fsm,&p_obj->seq.home.fsm.search_index_state,param);

        return MISC_FSM_EVENT_NULL;
    }
    else if (m_event == MISC_FSM_EVENT_EXIT) 
	{
        //reset status
        p_obj->seq.home.var.home_search_cnt = 0;
        p_obj->seq.home.var.ready_flag = SERVO_FALSE;
        
        //planning
        p_obj->seq.home.traj.func.var_reset(&p_obj->seq.home.traj);
        p_obj->seq.home.traj.param.mode = TRAJ_MODE_TARPEZPIDAL;
        p_obj->seq.home.traj.func.plan(&p_obj->seq.home.traj,&p_obj->seq.home.var.home_pos_start_ref,\
                                        &p_obj->seq.home.var.home_pos_stop_ref,&p_obj->seq.home.var.home_vel_start_ref,\
                                        &p_obj->seq.home.var.home_vel_stop_ref,&p_obj->seq.home.var.home_vel_max_ref,\
                                        &p_obj->seq.home.var.home_acc_ref,&p_obj->seq.home.var.home_dec_ref);
        
        //Set torque limitation
        //200F 0C
        if(p_obj->seq.param.hm_mode == 101 ||\
           p_obj->seq.param.hm_mode == 102 ||\
           p_obj->seq.param.hm_mode == 103 ||\
           p_obj->seq.param.hm_mode == 104)
        {
            if(p_obj->vel.ctrl.param.abs_rat != p_obj->seq.home.param.stall_trq_rat)
            {
                kx = (int32_t)p_obj->seq.home.param.stall_trq_rat * p_obj->vel.ctrl.param.pos_rat;
                ky = -((int32_t)p_obj->seq.home.param.stall_trq_rat * p_obj->vel.ctrl.param.neg_rat);

                p_obj->vel.ctrl.param.ulim_kv = QSATLMT(kx,0x04000000,0);
                p_obj->vel.ctrl.param.llim_kv = QSATLMT(ky,0,-0x04000000);

                p_obj->vel.ctrl.param.ulim_ki = QSATLMT(kx,0x04000000,0);
                p_obj->vel.ctrl.param.llim_ki = QSATLMT(ky,0,-0x04000000);
            }
        }
 

		return MISC_FSM_EVENT_NULL;
	}
    else
	{
		return MISC_FSM_EVENT_NULL;
	}

}

static int16_t ready_state_task(misc_fsm_state_t *m_state , void *param)
{
	//get pointer
    (void)m_state;
    servo_object_t        *p_obj   = (servo_object_t *)param;

    p_obj->seq.home.var.home_search_cnt++;

    if(p_obj->seq.home.var.home_search_cnt >= p_obj->seq.home.param.home_delay_tim)
    {
        switch (p_obj->seq.param.hm_mode) 
        {
            case 1:
                p_obj->seq.home.var.neg_lim_sw_io_sts_lst = p_obj->seq.home.var.neg_lim_sw_io_sts;

                if(p_obj->seq.home.var.neg_lim_sw_io_sts == SERVO_FALSE)
                {
                    //TODO:set position aim
                    p_obj->seq.home.var.home_pos_stop_ref = -DBL_MAX;
                    p_obj->seq.home.var.home_vel_max_ref  = (double)(p_obj->seq.var.hm_spd_search_sw * 1.0f);
                }
                else 
                {
                    p_obj->seq.home.var.home_pos_stop_ref = DBL_MAX;
                    p_obj->seq.home.var.home_vel_max_ref  = (double)(p_obj->seq.var.hm_spd_search_inx * 1.0f);
                }


            break;

            case 2:
                p_obj->seq.home.var.pos_lim_sw_io_sts_lst = p_obj->seq.home.var.pos_lim_sw_io_sts;

                if(p_obj->seq.home.var.pos_lim_sw_io_sts == SERVO_FALSE)
                {
                    //TODO:set position aim
                    p_obj->seq.home.var.home_pos_stop_ref = DBL_MAX;
                    p_obj->seq.home.var.home_vel_max_ref  = (double)(p_obj->seq.var.hm_spd_search_sw * 1.0f);
                }
                else 
                {
                    p_obj->seq.home.var.home_pos_stop_ref = -DBL_MAX;
                    p_obj->seq.home.var.home_vel_max_ref  = (double)(p_obj->seq.var.hm_spd_search_inx * 1.0f);
                };

            break;

            case 3:
            case 4:
            case 19:
            case 20:
                if(p_obj->seq.home.var.home_sw_io_sts == SERVO_FALSE)
                {
                    //TODO:set position aim
                    p_obj->seq.home.var.home_pos_stop_ref = DBL_MAX;
                    p_obj->seq.home.var.home_vel_max_ref  = (double)(p_obj->seq.var.hm_spd_search_sw * 1.0f);
                }
                else 
                {
                    p_obj->seq.home.var.home_pos_stop_ref = -DBL_MAX;
                    p_obj->seq.home.var.home_vel_max_ref  = (double)(p_obj->seq.var.hm_spd_search_sw * 1.0f);
                };
            break;
            case 5:
            case 6:
            case 21:
            case 22:
                if(p_obj->seq.home.var.home_sw_io_sts == SERVO_FALSE)
                {
                    //TODO:set position aim
                    p_obj->seq.home.var.home_pos_stop_ref = -DBL_MAX;
                    p_obj->seq.home.var.home_vel_max_ref  = (double)(p_obj->seq.var.hm_spd_search_sw * 1.0f);
                }
                else 
                {
                    p_obj->seq.home.var.home_pos_stop_ref = DBL_MAX;
                    p_obj->seq.home.var.home_vel_max_ref  = (double)(p_obj->seq.var.hm_spd_search_sw * 1.0f);
                };
            break;
            case 7:
            case 8:
            case 23:
            case 24:
                if((p_obj->seq.home.var.home_sw_io_sts == SERVO_FALSE) && (p_obj->seq.home.var.pos_lim_sw_io_sts == SERVO_FALSE))
                {
                    //TODO:set position aim
                    p_obj->seq.home.var.home_pos_stop_ref = DBL_MAX;
                    p_obj->seq.home.var.home_vel_max_ref  = (double)(p_obj->seq.var.hm_spd_search_sw * 1.0f);
                }
                else 
                {
                    p_obj->seq.home.var.home_pos_stop_ref = -DBL_MAX;
                    p_obj->seq.home.var.home_vel_max_ref  = (double)(p_obj->seq.var.hm_spd_search_sw * 1.0f);
                };
            break;
            case 9:
            case 10:
            case 18:
            case 25:
            case 26:
                if(p_obj->seq.home.var.pos_lim_sw_io_sts == SERVO_TRUE)
                {
                    //TODO:set position aim
                    p_obj->seq.home.var.home_pos_stop_ref = -DBL_MAX;
                    p_obj->seq.home.var.home_vel_max_ref  = (double)(p_obj->seq.var.hm_spd_search_sw * 1.0f);
                }
                else 
                {
                    //TODO:set position aim
                    p_obj->seq.home.var.home_pos_stop_ref = DBL_MAX;
                    p_obj->seq.home.var.home_vel_max_ref  = (double)(p_obj->seq.var.hm_spd_search_sw * 1.0f);
                }
            break;
            case 11:
            case 12:
            case 27:
            case 28:
                if((p_obj->seq.home.var.home_sw_io_sts == SERVO_FALSE) && (p_obj->seq.home.var.neg_lim_sw_io_sts == SERVO_FALSE))
                {
                    //TODO:set position aim
                    p_obj->seq.home.var.home_pos_stop_ref = -DBL_MAX;
                    p_obj->seq.home.var.home_vel_max_ref  = (double)(p_obj->seq.var.hm_spd_search_sw * 1.0f);
                }
                else 
                {
                    p_obj->seq.home.var.home_pos_stop_ref = DBL_MAX;
                    p_obj->seq.home.var.home_vel_max_ref  = (double)(p_obj->seq.var.hm_spd_search_sw * 1.0f);
                };
            break;
            case 13:
            case 14:
            case 17:
            case 29:
            case 30:
                if(p_obj->seq.home.var.neg_lim_sw_io_sts == SERVO_TRUE)
                {
                    //TODO:set position aim
                    p_obj->seq.home.var.home_pos_stop_ref = DBL_MAX;
                    p_obj->seq.home.var.home_vel_max_ref  = (double)(p_obj->seq.var.hm_spd_search_sw * 1.0f);
                }
                else 
                {
                    //TODO:set position aim
                    p_obj->seq.home.var.home_pos_stop_ref = -DBL_MAX;
                    p_obj->seq.home.var.home_vel_max_ref  = (double)(p_obj->seq.var.hm_spd_search_sw * 1.0f);
                }

            break;
  
            case 33:
            case 101:
            case 103:

                //TODO:set position aim
                p_obj->seq.home.var.home_pos_stop_ref = -DBL_MAX;
                p_obj->seq.home.var.home_vel_max_ref  = (double)(p_obj->seq.var.hm_spd_search_inx * 1.0f);


            break;

            case 34:
            case 102:
            case 104:

                //TODO:set position aim
                p_obj->seq.home.var.home_pos_stop_ref = DBL_MAX;
                p_obj->seq.home.var.home_vel_max_ref  = (double)(p_obj->seq.var.hm_spd_search_inx * 1.0f);
      
            break;

            default:

            break;
        
        }
        
        //common
        p_obj->seq.home.var.home_pos_start_ref = 0.0f;
        p_obj->seq.home.var.home_vel_stop_ref  = 0.0f;
        p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.var.spd_act * 1.0f);
        p_obj->seq.home.var.home_acc_ref       = (double)(p_obj->seq.var.hm_acc  * 1.0f);
        p_obj->seq.home.var.home_dec_ref       = (double)(p_obj->seq.var.hm_acc  * 1.0f);

        p_obj->seq.home.var.ready_flag = SERVO_TRUE;

    }

    //set position command
    p_obj->seq.home.var.home_dpos_out = 0;

	return SERVO_OK;
}

//search sw state------------------------------------------------------------------------------------------
#define SEARCH_HOME_SEARCH_SW_STATE_NAME "search_sw_state"
static  misc_fsm_event_t search_sw_state_event_handler(misc_fsm_t *m_fsm,misc_fsm_event_t m_event,void *param)
{
	//get pointer
    servo_object_t        *p_obj   = (servo_object_t *)param;

    if(m_event == MISC_FSM_EVENT_ENTER)
	{

        p_obj->seq.home.var.switch_flag = SERVO_FALSE;

		return MISC_FSM_EVENT_NULL;
	}
    else if (m_event == SEARCH_HOME_EVENT_3) 
    {

        m_fsm->func.transfer(m_fsm,&p_obj->seq.home.fsm.search_index_state,param);
        return MISC_FSM_EVENT_NULL;
    }
    else if (m_event == MISC_FSM_EVENT_EXIT) 
	{
        p_obj->seq.home.var.switch_flag = SERVO_FALSE;
        p_obj->seq.home.var.first_flag  = SERVO_FALSE;

		return MISC_FSM_EVENT_NULL;
	}
    else
	{
		return MISC_FSM_EVENT_NULL;
	}

}

static int16_t search_sw_state_task(misc_fsm_state_t *m_state , void *param)
{
    (void)m_state;
	//get pointer
    servo_object_t        *p_obj   = (servo_object_t *)param;
    int32_t ltmp = 0;

    switch (p_obj->seq.param.hm_mode) 
    {
        case 1:
            //rising edge
            if((p_obj->seq.home.var.neg_lim_sw_io_sts == SERVO_TRUE) &&\
               (p_obj->seq.home.var.neg_lim_sw_io_sts_lst == SERVO_FALSE) )
            {
                //get switch
                p_obj->seq.home.var.home_pos_stop_ref = DBL_MAX;
                //p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.var.spd_act * 1.0f);
                p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.home.traj.var.vel_curr);
                p_obj->seq.home.var.home_vel_max_ref  = (double)(p_obj->seq.var.hm_spd_search_inx * 1.0f);
                p_obj->seq.home.var.home_pos_start_ref = p_obj->seq.home.var.home_pos_acc_ref;

                p_obj->seq.home.traj.func.var_reset(&p_obj->seq.home.traj);
                p_obj->seq.home.traj.param.mode = TRAJ_MODE_TARPEZPIDAL;
                //planning
                p_obj->seq.home.traj.func.plan(&p_obj->seq.home.traj,&p_obj->seq.home.var.home_pos_start_ref,\
                                                &p_obj->seq.home.var.home_pos_stop_ref,&p_obj->seq.home.var.home_vel_start_ref,\
                                                &p_obj->seq.home.var.home_vel_stop_ref,&p_obj->seq.home.var.home_vel_max_ref,\
                                                &p_obj->seq.home.var.home_acc_ref,&p_obj->seq.home.var.home_dec_ref);
            }
            else if((p_obj->seq.home.var.neg_lim_sw_io_sts == SERVO_FALSE) &&\
               (p_obj->seq.home.var.neg_lim_sw_io_sts_lst == SERVO_TRUE) )
            {
                //leave switch
                p_obj->seq.home.var.switch_flag = SERVO_TRUE;
            }
            else 
            {
                ;
            }
            
            //searching
            p_obj->seq.home.traj.func.calculate(&p_obj->seq.home.traj,\
                                                    &p_obj->seq.home.var.home_pos_acc_ref,\
                                                    &p_obj->seq.home.var.home_traj_vel,\
                                                    &p_obj->seq.home.var.home_traj_acc);

            //set pos cmd
            p_obj->seq.home.var.home_dpos_out = p_obj->seq.home.var.home_pos_acc_ref - p_obj->seq.home.var.home_pos_acc_ref_lst;
            
            p_obj->seq.home.var.home_pos_acc_ref_lst = p_obj->seq.home.var.home_pos_acc_ref;


        break;
        case 2:
            //rasing edge
            if((p_obj->seq.home.var.pos_lim_sw_io_sts == SERVO_TRUE) &&\
               (p_obj->seq.home.var.pos_lim_sw_io_sts_lst == SERVO_FALSE) )
            {
                //get switch

                p_obj->seq.home.var.home_pos_stop_ref = -DBL_MAX;
                //p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.var.spd_act * 1.0f);
                p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.home.traj.var.vel_curr);
                p_obj->seq.home.var.home_vel_max_ref  = (double)(p_obj->seq.var.hm_spd_search_inx * 1.0f);
                p_obj->seq.home.var.home_pos_start_ref = p_obj->seq.home.var.home_pos_acc_ref;

                p_obj->seq.home.traj.func.var_reset(&p_obj->seq.home.traj);
                p_obj->seq.home.traj.param.mode = TRAJ_MODE_TARPEZPIDAL;
                //planning
                p_obj->seq.home.traj.func.plan(&p_obj->seq.home.traj,&p_obj->seq.home.var.home_pos_start_ref,\
                                                &p_obj->seq.home.var.home_pos_stop_ref,&p_obj->seq.home.var.home_vel_start_ref,\
                                                &p_obj->seq.home.var.home_vel_stop_ref,&p_obj->seq.home.var.home_vel_max_ref,\
                                                &p_obj->seq.home.var.home_acc_ref,&p_obj->seq.home.var.home_dec_ref);
            }
            else if((p_obj->seq.home.var.pos_lim_sw_io_sts == SERVO_FALSE) &&\
               (p_obj->seq.home.var.pos_lim_sw_io_sts_lst == SERVO_TRUE) )
            {
                //leave switch
                p_obj->seq.home.var.switch_flag = SERVO_TRUE;
            }
            else 
            {
                ;
            }
            
            //searching
            p_obj->seq.home.traj.func.calculate(&p_obj->seq.home.traj,\
                                                    &p_obj->seq.home.var.home_pos_acc_ref,\
                                                    &p_obj->seq.home.var.home_traj_vel,\
                                                    &p_obj->seq.home.var.home_traj_acc);

            //set pos cmd
            p_obj->seq.home.var.home_dpos_out = p_obj->seq.home.var.home_pos_acc_ref - p_obj->seq.home.var.home_pos_acc_ref_lst;
            
            p_obj->seq.home.var.home_pos_acc_ref_lst = p_obj->seq.home.var.home_pos_acc_ref;


        break;
        case 3:
        case 19:
            //rasing edge
            if((p_obj->seq.home.var.home_sw_io_sts == SERVO_TRUE) &&\
               (p_obj->seq.home.var.home_sw_io_sts_lst == SERVO_FALSE) )
            {
                //get positive limitation switch
                p_obj->seq.home.var.first_flag = SERVO_TRUE;
                p_obj->seq.home.var.home_pos_stop_ref = -DBL_MAX;
                //p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.var.spd_act * 1.0f);
                p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.home.traj.var.vel_curr);
                p_obj->seq.home.var.home_vel_max_ref  = (double)(p_obj->seq.var.hm_spd_search_inx * 1.0f);
                p_obj->seq.home.var.home_pos_start_ref = p_obj->seq.home.var.home_pos_acc_ref;

                p_obj->seq.home.traj.func.var_reset(&p_obj->seq.home.traj);
                p_obj->seq.home.traj.param.mode = TRAJ_MODE_TARPEZPIDAL;
                //planning
                p_obj->seq.home.traj.func.plan(&p_obj->seq.home.traj,&p_obj->seq.home.var.home_pos_start_ref,\
                                                &p_obj->seq.home.var.home_pos_stop_ref,&p_obj->seq.home.var.home_vel_start_ref,\
                                                &p_obj->seq.home.var.home_vel_stop_ref,&p_obj->seq.home.var.home_vel_max_ref,\
                                                &p_obj->seq.home.var.home_acc_ref,&p_obj->seq.home.var.home_dec_ref);
            }
            else if((p_obj->seq.home.var.home_sw_io_sts == SERVO_FALSE) &&\
                    (p_obj->seq.home.var.home_sw_io_sts_lst == SERVO_TRUE)&&\
                     (p_obj->seq.home.var.first_flag == SERVO_FALSE))
            {
                //leave home switch
                p_obj->seq.home.var.home_pos_stop_ref = DBL_MAX;
                //p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.var.spd_act * 1.0f);
                p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.home.traj.var.vel_curr);
                p_obj->seq.home.var.home_vel_max_ref  = (double)(p_obj->seq.var.hm_spd_search_sw * 1.0f);
                p_obj->seq.home.var.home_pos_start_ref = p_obj->seq.home.var.home_pos_acc_ref;

                p_obj->seq.home.traj.func.var_reset(&p_obj->seq.home.traj);
                p_obj->seq.home.traj.param.mode = TRAJ_MODE_TARPEZPIDAL;
                //planning
                p_obj->seq.home.traj.func.plan(&p_obj->seq.home.traj,&p_obj->seq.home.var.home_pos_start_ref,\
                                                &p_obj->seq.home.var.home_pos_stop_ref,&p_obj->seq.home.var.home_vel_start_ref,\
                                                &p_obj->seq.home.var.home_vel_stop_ref,&p_obj->seq.home.var.home_vel_max_ref,\
                                                &p_obj->seq.home.var.home_acc_ref,&p_obj->seq.home.var.home_dec_ref);
            }
            else if((p_obj->seq.home.var.home_sw_io_sts == SERVO_FALSE) &&\
                    (p_obj->seq.home.var.home_sw_io_sts_lst == SERVO_TRUE)&&\
                     (p_obj->seq.home.var.first_flag == SERVO_TRUE))
            {
                p_obj->seq.home.var.home_acc_offset = p_obj->cur.rsv.acc_enc_fb2;
                p_obj->seq.home.var.switch_flag = SERVO_TRUE;
            }
            else 
            {
                ;
            }
            
            //searching
            p_obj->seq.home.traj.func.calculate(&p_obj->seq.home.traj,\
                                                    &p_obj->seq.home.var.home_pos_acc_ref,\
                                                    &p_obj->seq.home.var.home_traj_vel,\
                                                    &p_obj->seq.home.var.home_traj_acc);

            //set pos cmd
            p_obj->seq.home.var.home_dpos_out = p_obj->seq.home.var.home_pos_acc_ref - p_obj->seq.home.var.home_pos_acc_ref_lst;
            
            p_obj->seq.home.var.home_pos_acc_ref_lst = p_obj->seq.home.var.home_pos_acc_ref;
        break;
        case 4:
        case 20:
            //rasing edge
            if((p_obj->seq.home.var.home_sw_io_sts == SERVO_FALSE) &&\
               (p_obj->seq.home.var.home_sw_io_sts_lst == SERVO_TRUE) )
            {
                //get positive limitation switch
                p_obj->seq.home.var.first_flag = SERVO_TRUE;
                p_obj->seq.home.var.home_pos_stop_ref = DBL_MAX;
                //p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.var.spd_act * 1.0f);
                p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.home.traj.var.vel_curr);
                p_obj->seq.home.var.home_vel_max_ref  = (double)(p_obj->seq.var.hm_spd_search_inx * 1.0f);
                p_obj->seq.home.var.home_pos_start_ref = p_obj->seq.home.var.home_pos_acc_ref;

                p_obj->seq.home.traj.func.var_reset(&p_obj->seq.home.traj);
                p_obj->seq.home.traj.param.mode = TRAJ_MODE_TARPEZPIDAL;
                //planning
                p_obj->seq.home.traj.func.plan(&p_obj->seq.home.traj,&p_obj->seq.home.var.home_pos_start_ref,\
                                                &p_obj->seq.home.var.home_pos_stop_ref,&p_obj->seq.home.var.home_vel_start_ref,\
                                                &p_obj->seq.home.var.home_vel_stop_ref,&p_obj->seq.home.var.home_vel_max_ref,\
                                                &p_obj->seq.home.var.home_acc_ref,&p_obj->seq.home.var.home_dec_ref);
            }
            else if((p_obj->seq.home.var.home_sw_io_sts == SERVO_TRUE) &&\
                    (p_obj->seq.home.var.home_sw_io_sts_lst == SERVO_FALSE)&&\
                     (p_obj->seq.home.var.first_flag == SERVO_FALSE))
            {
                //leave home switch
                p_obj->seq.home.var.home_pos_stop_ref = -DBL_MAX;
                //p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.var.spd_act * 1.0f);
                p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.home.traj.var.vel_curr);
                p_obj->seq.home.var.home_vel_max_ref  = (double)(p_obj->seq.var.hm_spd_search_sw * 1.0f);
                p_obj->seq.home.var.home_pos_start_ref = p_obj->seq.home.var.home_pos_acc_ref;

                p_obj->seq.home.traj.func.var_reset(&p_obj->seq.home.traj);
                p_obj->seq.home.traj.param.mode = TRAJ_MODE_TARPEZPIDAL;
                //planning
                p_obj->seq.home.traj.func.plan(&p_obj->seq.home.traj,&p_obj->seq.home.var.home_pos_start_ref,\
                                                &p_obj->seq.home.var.home_pos_stop_ref,&p_obj->seq.home.var.home_vel_start_ref,\
                                                &p_obj->seq.home.var.home_vel_stop_ref,&p_obj->seq.home.var.home_vel_max_ref,\
                                                &p_obj->seq.home.var.home_acc_ref,&p_obj->seq.home.var.home_dec_ref);
            }
            else if((p_obj->seq.home.var.home_sw_io_sts == SERVO_TRUE) &&\
                    (p_obj->seq.home.var.home_sw_io_sts_lst == SERVO_FALSE)&&\
                     (p_obj->seq.home.var.first_flag == SERVO_TRUE))
            {
                p_obj->seq.home.var.home_acc_offset = p_obj->cur.rsv.acc_enc_fb2;
                p_obj->seq.home.var.switch_flag = SERVO_TRUE;
            }
            else 
            {
                ;
            }
            
            //searching
            p_obj->seq.home.traj.func.calculate(&p_obj->seq.home.traj,\
                                                    &p_obj->seq.home.var.home_pos_acc_ref,\
                                                    &p_obj->seq.home.var.home_traj_vel,\
                                                    &p_obj->seq.home.var.home_traj_acc);

            //set pos cmd
            p_obj->seq.home.var.home_dpos_out = p_obj->seq.home.var.home_pos_acc_ref - p_obj->seq.home.var.home_pos_acc_ref_lst;
            
            p_obj->seq.home.var.home_pos_acc_ref_lst = p_obj->seq.home.var.home_pos_acc_ref;

        break;
        case 5:
        case 21:
            //rasing edge
            if((p_obj->seq.home.var.home_sw_io_sts == SERVO_TRUE) &&\
               (p_obj->seq.home.var.home_sw_io_sts_lst == SERVO_FALSE) )
            {
                //get positive limitation switch
                p_obj->seq.home.var.first_flag = SERVO_TRUE;
                p_obj->seq.home.var.home_pos_stop_ref = DBL_MAX;
                //p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.var.spd_act * 1.0f);
                p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.home.traj.var.vel_curr);
                p_obj->seq.home.var.home_vel_max_ref  = (double)(p_obj->seq.var.hm_spd_search_inx * 1.0f);
                p_obj->seq.home.var.home_pos_start_ref = p_obj->seq.home.var.home_pos_acc_ref;

                p_obj->seq.home.traj.func.var_reset(&p_obj->seq.home.traj);
                p_obj->seq.home.traj.param.mode = TRAJ_MODE_TARPEZPIDAL;
                //planning
                p_obj->seq.home.traj.func.plan(&p_obj->seq.home.traj,&p_obj->seq.home.var.home_pos_start_ref,\
                                                &p_obj->seq.home.var.home_pos_stop_ref,&p_obj->seq.home.var.home_vel_start_ref,\
                                                &p_obj->seq.home.var.home_vel_stop_ref,&p_obj->seq.home.var.home_vel_max_ref,\
                                                &p_obj->seq.home.var.home_acc_ref,&p_obj->seq.home.var.home_dec_ref);
            }
            else if((p_obj->seq.home.var.home_sw_io_sts == SERVO_FALSE) &&\
                    (p_obj->seq.home.var.home_sw_io_sts_lst == SERVO_TRUE)&&\
                     (p_obj->seq.home.var.first_flag == SERVO_FALSE))
            {
                //leave home switch
                p_obj->seq.home.var.home_pos_stop_ref = -DBL_MAX;
                //p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.var.spd_act * 1.0f);
                p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.home.traj.var.vel_curr);
                p_obj->seq.home.var.home_vel_max_ref  = (double)(p_obj->seq.var.hm_spd_search_sw * 1.0f);
                p_obj->seq.home.var.home_pos_start_ref = p_obj->seq.home.var.home_pos_acc_ref;

                p_obj->seq.home.traj.func.var_reset(&p_obj->seq.home.traj);
                p_obj->seq.home.traj.param.mode = TRAJ_MODE_TARPEZPIDAL;
                //planning
                p_obj->seq.home.traj.func.plan(&p_obj->seq.home.traj,&p_obj->seq.home.var.home_pos_start_ref,\
                                                &p_obj->seq.home.var.home_pos_stop_ref,&p_obj->seq.home.var.home_vel_start_ref,\
                                                &p_obj->seq.home.var.home_vel_stop_ref,&p_obj->seq.home.var.home_vel_max_ref,\
                                                &p_obj->seq.home.var.home_acc_ref,&p_obj->seq.home.var.home_dec_ref);
            }
            else if((p_obj->seq.home.var.home_sw_io_sts == SERVO_FALSE) &&\
                    (p_obj->seq.home.var.home_sw_io_sts_lst == SERVO_TRUE)&&\
                     (p_obj->seq.home.var.first_flag == SERVO_TRUE))
            {
                p_obj->seq.home.var.home_acc_offset = p_obj->cur.rsv.acc_enc_fb2;
                p_obj->seq.home.var.switch_flag = SERVO_TRUE;
            }
            else 
            {
                ;
            }
            
            //searching
            p_obj->seq.home.traj.func.calculate(&p_obj->seq.home.traj,\
                                                    &p_obj->seq.home.var.home_pos_acc_ref,\
                                                    &p_obj->seq.home.var.home_traj_vel,\
                                                    &p_obj->seq.home.var.home_traj_acc);

            //set pos cmd
            p_obj->seq.home.var.home_dpos_out = p_obj->seq.home.var.home_pos_acc_ref - p_obj->seq.home.var.home_pos_acc_ref_lst;
            
            p_obj->seq.home.var.home_pos_acc_ref_lst = p_obj->seq.home.var.home_pos_acc_ref;

        break;
        case 6:
        case 22:
            //rasing edge
            if((p_obj->seq.home.var.home_sw_io_sts == SERVO_FALSE) &&\
               (p_obj->seq.home.var.home_sw_io_sts_lst == SERVO_TRUE) )
            {
                //get positive limitation switch
                p_obj->seq.home.var.first_flag = SERVO_TRUE;
                p_obj->seq.home.var.home_pos_stop_ref = -DBL_MAX;
                //p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.var.spd_act * 1.0f);
                p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.home.traj.var.vel_curr);
                p_obj->seq.home.var.home_vel_max_ref  = (double)(p_obj->seq.var.hm_spd_search_inx * 1.0f);
                p_obj->seq.home.var.home_pos_start_ref = p_obj->seq.home.var.home_pos_acc_ref;

                p_obj->seq.home.traj.func.var_reset(&p_obj->seq.home.traj);
                p_obj->seq.home.traj.param.mode = TRAJ_MODE_TARPEZPIDAL;
                //planning
                p_obj->seq.home.traj.func.plan(&p_obj->seq.home.traj,&p_obj->seq.home.var.home_pos_start_ref,\
                                                &p_obj->seq.home.var.home_pos_stop_ref,&p_obj->seq.home.var.home_vel_start_ref,\
                                                &p_obj->seq.home.var.home_vel_stop_ref,&p_obj->seq.home.var.home_vel_max_ref,\
                                                &p_obj->seq.home.var.home_acc_ref,&p_obj->seq.home.var.home_dec_ref);
            }
            else if((p_obj->seq.home.var.home_sw_io_sts == SERVO_TRUE) &&\
                    (p_obj->seq.home.var.home_sw_io_sts_lst == SERVO_FALSE)&&\
                     (p_obj->seq.home.var.first_flag == SERVO_FALSE))
            {
                //leave home switch
                p_obj->seq.home.var.home_pos_stop_ref = DBL_MAX;
                //p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.var.spd_act * 1.0f);
                p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.home.traj.var.vel_curr);
                p_obj->seq.home.var.home_vel_max_ref  = (double)(p_obj->seq.var.hm_spd_search_sw * 1.0f);
                p_obj->seq.home.var.home_pos_start_ref = p_obj->seq.home.var.home_pos_acc_ref;

                p_obj->seq.home.traj.func.var_reset(&p_obj->seq.home.traj);
                p_obj->seq.home.traj.param.mode = TRAJ_MODE_TARPEZPIDAL;
                //planning
                p_obj->seq.home.traj.func.plan(&p_obj->seq.home.traj,&p_obj->seq.home.var.home_pos_start_ref,\
                                                &p_obj->seq.home.var.home_pos_stop_ref,&p_obj->seq.home.var.home_vel_start_ref,\
                                                &p_obj->seq.home.var.home_vel_stop_ref,&p_obj->seq.home.var.home_vel_max_ref,\
                                                &p_obj->seq.home.var.home_acc_ref,&p_obj->seq.home.var.home_dec_ref);
            }
            else if((p_obj->seq.home.var.home_sw_io_sts == SERVO_TRUE) &&\
                    (p_obj->seq.home.var.home_sw_io_sts_lst == SERVO_FALSE)&&\
                     (p_obj->seq.home.var.first_flag == SERVO_TRUE))
            {
                p_obj->seq.home.var.home_acc_offset = p_obj->cur.rsv.acc_enc_fb2;
                p_obj->seq.home.var.switch_flag = SERVO_TRUE;
            }
            else 
            {
                ;
            }
            
            //searching
            p_obj->seq.home.traj.func.calculate(&p_obj->seq.home.traj,\
                                                    &p_obj->seq.home.var.home_pos_acc_ref,\
                                                    &p_obj->seq.home.var.home_traj_vel,\
                                                    &p_obj->seq.home.var.home_traj_acc);

            //set pos cmd
            p_obj->seq.home.var.home_dpos_out = p_obj->seq.home.var.home_pos_acc_ref - p_obj->seq.home.var.home_pos_acc_ref_lst;
            
            p_obj->seq.home.var.home_pos_acc_ref_lst = p_obj->seq.home.var.home_pos_acc_ref;

        break;
        case 7:
        case 23:
            //rasing edge
            if((p_obj->seq.home.var.pos_lim_sw_io_sts == SERVO_TRUE) &&\
               (p_obj->seq.home.var.pos_lim_sw_io_sts_lst == SERVO_FALSE) )
            {
                //get positive limitation switch
                p_obj->seq.home.var.home_pos_stop_ref = -DBL_MAX;
                //p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.var.spd_act * 1.0f);
                p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.home.traj.var.vel_curr);
                p_obj->seq.home.var.home_vel_max_ref  = (double)(p_obj->seq.var.hm_spd_search_sw * 1.0f);
                p_obj->seq.home.var.home_pos_start_ref = p_obj->seq.home.var.home_pos_acc_ref;

                p_obj->seq.home.traj.func.var_reset(&p_obj->seq.home.traj);
                p_obj->seq.home.traj.param.mode = TRAJ_MODE_TARPEZPIDAL;
                //planning
                p_obj->seq.home.traj.func.plan(&p_obj->seq.home.traj,&p_obj->seq.home.var.home_pos_start_ref,\
                                                &p_obj->seq.home.var.home_pos_stop_ref,&p_obj->seq.home.var.home_vel_start_ref,\
                                                &p_obj->seq.home.var.home_vel_stop_ref,&p_obj->seq.home.var.home_vel_max_ref,\
                                                &p_obj->seq.home.var.home_acc_ref,&p_obj->seq.home.var.home_dec_ref);
            }
            else if((p_obj->seq.home.var.home_sw_io_sts == SERVO_TRUE) &&\
                    (p_obj->seq.home.var.home_sw_io_sts_lst == SERVO_FALSE) &&\
                    (p_obj->seq.home.var.home_dpos_out > 0))
            {
                
                //get home switch
                p_obj->seq.home.var.first_flag = SERVO_TRUE;

                p_obj->seq.home.var.home_pos_stop_ref = -DBL_MAX;
                //p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.var.spd_act * 1.0f);
                p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.home.traj.var.vel_curr);
                p_obj->seq.home.var.home_vel_max_ref  = (double)(p_obj->seq.var.hm_spd_search_inx * 1.0f);
                p_obj->seq.home.var.home_pos_start_ref = p_obj->seq.home.var.home_pos_acc_ref;

                p_obj->seq.home.traj.func.var_reset(&p_obj->seq.home.traj);
                p_obj->seq.home.traj.param.mode = TRAJ_MODE_TARPEZPIDAL;
                //planning
                p_obj->seq.home.traj.func.plan(&p_obj->seq.home.traj,&p_obj->seq.home.var.home_pos_start_ref,\
                                                &p_obj->seq.home.var.home_pos_stop_ref,&p_obj->seq.home.var.home_vel_start_ref,\
                                                &p_obj->seq.home.var.home_vel_stop_ref,&p_obj->seq.home.var.home_vel_max_ref,\
                                                &p_obj->seq.home.var.home_acc_ref,&p_obj->seq.home.var.home_dec_ref);
                
            }
            else if((p_obj->seq.home.var.home_sw_io_sts == SERVO_FALSE) &&\
                    (p_obj->seq.home.var.home_sw_io_sts_lst == SERVO_TRUE)&&\
                     (p_obj->seq.home.var.first_flag == SERVO_FALSE))
            {
                //leave home switch
                p_obj->seq.home.var.home_pos_stop_ref = DBL_MAX;
                //p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.var.spd_act * 1.0f);
                p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.home.traj.var.vel_curr);
                p_obj->seq.home.var.home_vel_max_ref  = (double)(p_obj->seq.var.hm_spd_search_sw * 1.0f);
                p_obj->seq.home.var.home_pos_start_ref = p_obj->seq.home.var.home_pos_acc_ref;

                p_obj->seq.home.traj.func.var_reset(&p_obj->seq.home.traj);
                p_obj->seq.home.traj.param.mode = TRAJ_MODE_TARPEZPIDAL;
                //planning
                p_obj->seq.home.traj.func.plan(&p_obj->seq.home.traj,&p_obj->seq.home.var.home_pos_start_ref,\
                                                &p_obj->seq.home.var.home_pos_stop_ref,&p_obj->seq.home.var.home_vel_start_ref,\
                                                &p_obj->seq.home.var.home_vel_stop_ref,&p_obj->seq.home.var.home_vel_max_ref,\
                                                &p_obj->seq.home.var.home_acc_ref,&p_obj->seq.home.var.home_dec_ref);
            }
            else if((p_obj->seq.home.var.home_sw_io_sts == SERVO_FALSE) &&\
                    (p_obj->seq.home.var.home_sw_io_sts_lst == SERVO_TRUE)&&\
                     (p_obj->seq.home.var.first_flag == SERVO_TRUE))
            {
                p_obj->seq.home.var.home_acc_offset = p_obj->cur.rsv.acc_enc_fb2;
                p_obj->seq.home.var.switch_flag = SERVO_TRUE;
            }
            else 
            {
                ;
            }
            
            //searching
            p_obj->seq.home.traj.func.calculate(&p_obj->seq.home.traj,\
                                                    &p_obj->seq.home.var.home_pos_acc_ref,\
                                                    &p_obj->seq.home.var.home_traj_vel,\
                                                    &p_obj->seq.home.var.home_traj_acc);

            //set pos cmd
            p_obj->seq.home.var.home_dpos_out = p_obj->seq.home.var.home_pos_acc_ref - p_obj->seq.home.var.home_pos_acc_ref_lst;
            
            p_obj->seq.home.var.home_pos_acc_ref_lst = p_obj->seq.home.var.home_pos_acc_ref;
        break;
        case 8:
        case 24:
            //rasing edge
            if((p_obj->seq.home.var.pos_lim_sw_io_sts == SERVO_TRUE) &&\
               (p_obj->seq.home.var.pos_lim_sw_io_sts_lst == SERVO_FALSE) )
            {
                //get positive limitation switch

                p_obj->seq.home.var.home_pos_stop_ref = -DBL_MAX;
                //p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.var.spd_act * 1.0f);
                p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.home.traj.var.vel_curr);
                p_obj->seq.home.var.home_vel_max_ref  = (double)(p_obj->seq.var.hm_spd_search_sw * 1.0f);
                p_obj->seq.home.var.home_pos_start_ref = p_obj->seq.home.var.home_pos_acc_ref;

                p_obj->seq.home.traj.func.var_reset(&p_obj->seq.home.traj);
                p_obj->seq.home.traj.param.mode = TRAJ_MODE_TARPEZPIDAL;
                //planning
                p_obj->seq.home.traj.func.plan(&p_obj->seq.home.traj,&p_obj->seq.home.var.home_pos_start_ref,\
                                                &p_obj->seq.home.var.home_pos_stop_ref,&p_obj->seq.home.var.home_vel_start_ref,\
                                                &p_obj->seq.home.var.home_vel_stop_ref,&p_obj->seq.home.var.home_vel_max_ref,\
                                                &p_obj->seq.home.var.home_acc_ref,&p_obj->seq.home.var.home_dec_ref);
            }
            else if((p_obj->seq.home.var.home_sw_io_sts == SERVO_FALSE) &&\
                    (p_obj->seq.home.var.home_sw_io_sts_lst == SERVO_TRUE) )
            {
                //leave home switch
                p_obj->seq.home.var.first_flag = SERVO_TRUE;

                p_obj->seq.home.var.home_pos_stop_ref = DBL_MAX;
                //p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.var.spd_act * 1.0f);
                p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.home.traj.var.vel_curr);
                p_obj->seq.home.var.home_vel_max_ref  = (double)(p_obj->seq.var.hm_spd_search_inx * 1.0f);
                p_obj->seq.home.var.home_pos_start_ref = p_obj->seq.home.var.home_pos_acc_ref;

                p_obj->seq.home.traj.func.var_reset(&p_obj->seq.home.traj);
                p_obj->seq.home.traj.param.mode = TRAJ_MODE_TARPEZPIDAL;
                //planning
                p_obj->seq.home.traj.func.plan(&p_obj->seq.home.traj,&p_obj->seq.home.var.home_pos_start_ref,\
                                                &p_obj->seq.home.var.home_pos_stop_ref,&p_obj->seq.home.var.home_vel_start_ref,\
                                                &p_obj->seq.home.var.home_vel_stop_ref,&p_obj->seq.home.var.home_vel_max_ref,\
                                                &p_obj->seq.home.var.home_acc_ref,&p_obj->seq.home.var.home_dec_ref);
                
            }
            else if((p_obj->seq.home.var.home_sw_io_sts == SERVO_TRUE) &&\
               (p_obj->seq.home.var.home_sw_io_sts_lst == SERVO_FALSE) &&\
               (p_obj->seq.home.var.home_dpos_out > 0) &&\
               (p_obj->seq.home.var.first_flag == SERVO_FALSE))
            {
                
                //get home switch
                p_obj->seq.home.var.home_pos_stop_ref = -DBL_MAX;
                //p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.var.spd_act * 1.0f);
                p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.home.traj.var.vel_curr);
                p_obj->seq.home.var.home_vel_max_ref  = (double)(p_obj->seq.var.hm_spd_search_sw * 1.0f);
                p_obj->seq.home.var.home_pos_start_ref = p_obj->seq.home.var.home_pos_acc_ref;

                p_obj->seq.home.traj.func.var_reset(&p_obj->seq.home.traj);
                p_obj->seq.home.traj.param.mode = TRAJ_MODE_TARPEZPIDAL;

                //planning
                p_obj->seq.home.traj.func.plan(&p_obj->seq.home.traj,&p_obj->seq.home.var.home_pos_start_ref,\
                                                &p_obj->seq.home.var.home_pos_stop_ref,&p_obj->seq.home.var.home_vel_start_ref,\
                                                &p_obj->seq.home.var.home_vel_stop_ref,&p_obj->seq.home.var.home_vel_max_ref,\
                                                &p_obj->seq.home.var.home_acc_ref,&p_obj->seq.home.var.home_dec_ref);

            }
            else if((p_obj->seq.home.var.home_sw_io_sts == SERVO_TRUE) &&\
               (p_obj->seq.home.var.home_sw_io_sts_lst == SERVO_FALSE) &&\
               (p_obj->seq.home.var.first_flag == SERVO_TRUE) )
            {
                //get
                p_obj->seq.home.var.home_acc_offset = p_obj->cur.rsv.acc_enc_fb2;
                p_obj->seq.home.var.switch_flag = SERVO_TRUE;
            }
            else 
            {
                ;
            }
            
            //searching
            p_obj->seq.home.traj.func.calculate(&p_obj->seq.home.traj,\
                                                    &p_obj->seq.home.var.home_pos_acc_ref,\
                                                    &p_obj->seq.home.var.home_traj_vel,\
                                                    &p_obj->seq.home.var.home_traj_acc);

            //set pos cmd
            p_obj->seq.home.var.home_dpos_out = p_obj->seq.home.var.home_pos_acc_ref - p_obj->seq.home.var.home_pos_acc_ref_lst;
            
            p_obj->seq.home.var.home_pos_acc_ref_lst = p_obj->seq.home.var.home_pos_acc_ref;
        
        break;
    
        case 9:
        case 25:
            //rasing edge
            if((p_obj->seq.home.var.pos_lim_sw_io_sts == SERVO_TRUE) &&\
               (p_obj->seq.home.var.pos_lim_sw_io_sts_lst == SERVO_FALSE) )
            {
                //get positive limitation switch

                p_obj->seq.home.var.home_pos_stop_ref = -DBL_MAX;
                //p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.var.spd_act * 1.0f);
                p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.home.traj.var.vel_curr);
                p_obj->seq.home.var.home_vel_max_ref  = (double)(p_obj->seq.var.hm_spd_search_sw * 1.0f);
                p_obj->seq.home.var.home_pos_start_ref = p_obj->seq.home.var.home_pos_acc_ref;

                p_obj->seq.home.traj.func.var_reset(&p_obj->seq.home.traj);
                p_obj->seq.home.traj.param.mode = TRAJ_MODE_TARPEZPIDAL;
                //planning
                p_obj->seq.home.traj.func.plan(&p_obj->seq.home.traj,&p_obj->seq.home.var.home_pos_start_ref,\
                                                &p_obj->seq.home.var.home_pos_stop_ref,&p_obj->seq.home.var.home_vel_start_ref,\
                                                &p_obj->seq.home.var.home_vel_stop_ref,&p_obj->seq.home.var.home_vel_max_ref,\
                                                &p_obj->seq.home.var.home_acc_ref,&p_obj->seq.home.var.home_dec_ref);
            }
            else if((p_obj->seq.home.var.home_sw_io_sts == SERVO_FALSE) &&\
                    (p_obj->seq.home.var.home_sw_io_sts_lst == SERVO_TRUE) )
            {
                //leave home switch
                p_obj->seq.home.var.first_flag = SERVO_TRUE;

                p_obj->seq.home.var.home_pos_stop_ref = -DBL_MAX;
                //p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.var.spd_act * 1.0f);
                p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.home.traj.var.vel_curr);
                p_obj->seq.home.var.home_vel_max_ref  = (double)(p_obj->seq.var.hm_spd_search_inx * 1.0f);
                p_obj->seq.home.var.home_pos_start_ref = p_obj->seq.home.var.home_pos_acc_ref;

                p_obj->seq.home.traj.func.var_reset(&p_obj->seq.home.traj);
                p_obj->seq.home.traj.param.mode = TRAJ_MODE_TARPEZPIDAL;
                //planning
                p_obj->seq.home.traj.func.plan(&p_obj->seq.home.traj,&p_obj->seq.home.var.home_pos_start_ref,\
                                                &p_obj->seq.home.var.home_pos_stop_ref,&p_obj->seq.home.var.home_vel_start_ref,\
                                                &p_obj->seq.home.var.home_vel_stop_ref,&p_obj->seq.home.var.home_vel_max_ref,\
                                                &p_obj->seq.home.var.home_acc_ref,&p_obj->seq.home.var.home_dec_ref);
                
            }
            else if((p_obj->seq.home.var.home_sw_io_sts == SERVO_TRUE) &&\
               (p_obj->seq.home.var.home_sw_io_sts_lst == SERVO_FALSE) &&\
               (p_obj->seq.home.var.home_dpos_out < 0) &&\
               (p_obj->seq.home.var.first_flag == SERVO_FALSE))
            {
                
                //get home switch
                p_obj->seq.home.var.home_pos_stop_ref = DBL_MAX;
                //p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.var.spd_act * 1.0f);
                p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.home.traj.var.vel_curr);
                p_obj->seq.home.var.home_vel_max_ref  = (double)(p_obj->seq.var.hm_spd_search_sw * 1.0f);
                p_obj->seq.home.var.home_pos_start_ref = p_obj->seq.home.var.home_pos_acc_ref;

                p_obj->seq.home.traj.func.var_reset(&p_obj->seq.home.traj);
                p_obj->seq.home.traj.param.mode = TRAJ_MODE_TARPEZPIDAL;

                //planning
                p_obj->seq.home.traj.func.plan(&p_obj->seq.home.traj,&p_obj->seq.home.var.home_pos_start_ref,\
                                                &p_obj->seq.home.var.home_pos_stop_ref,&p_obj->seq.home.var.home_vel_start_ref,\
                                                &p_obj->seq.home.var.home_vel_stop_ref,&p_obj->seq.home.var.home_vel_max_ref,\
                                                &p_obj->seq.home.var.home_acc_ref,&p_obj->seq.home.var.home_dec_ref);

            }
            else if((p_obj->seq.home.var.home_sw_io_sts == SERVO_TRUE) &&\
               (p_obj->seq.home.var.home_sw_io_sts_lst == SERVO_FALSE) &&\
               (p_obj->seq.home.var.first_flag == SERVO_TRUE) )
            {
                //get
                p_obj->seq.home.var.home_acc_offset = p_obj->cur.rsv.acc_enc_fb2;
                p_obj->seq.home.var.switch_flag = SERVO_TRUE;
            }
            else 
            {
                ;
            }
            
            //searching
            p_obj->seq.home.traj.func.calculate(&p_obj->seq.home.traj,\
                                                    &p_obj->seq.home.var.home_pos_acc_ref,\
                                                    &p_obj->seq.home.var.home_traj_vel,\
                                                    &p_obj->seq.home.var.home_traj_acc);

            //set pos cmd
            p_obj->seq.home.var.home_dpos_out = p_obj->seq.home.var.home_pos_acc_ref - p_obj->seq.home.var.home_pos_acc_ref_lst;
            
            p_obj->seq.home.var.home_pos_acc_ref_lst = p_obj->seq.home.var.home_pos_acc_ref;

        break;
        case 10:
        case 26:
            //rasing edge
            if((p_obj->seq.home.var.pos_lim_sw_io_sts == SERVO_TRUE) &&\
               (p_obj->seq.home.var.pos_lim_sw_io_sts_lst == SERVO_FALSE) )
            {
                //get positive limitation switch
                p_obj->seq.home.var.home_pos_stop_ref = -DBL_MAX;
                //p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.var.spd_act * 1.0f);
                p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.home.traj.var.vel_curr);
                p_obj->seq.home.var.home_vel_max_ref  = (double)(p_obj->seq.var.hm_spd_search_sw * 1.0f);
                p_obj->seq.home.var.home_pos_start_ref = p_obj->seq.home.var.home_pos_acc_ref;

                p_obj->seq.home.traj.func.var_reset(&p_obj->seq.home.traj);
                p_obj->seq.home.traj.param.mode = TRAJ_MODE_TARPEZPIDAL;
                //planning
                p_obj->seq.home.traj.func.plan(&p_obj->seq.home.traj,&p_obj->seq.home.var.home_pos_start_ref,\
                                                &p_obj->seq.home.var.home_pos_stop_ref,&p_obj->seq.home.var.home_vel_start_ref,\
                                                &p_obj->seq.home.var.home_vel_stop_ref,&p_obj->seq.home.var.home_vel_max_ref,\
                                                &p_obj->seq.home.var.home_acc_ref,&p_obj->seq.home.var.home_dec_ref);
            }
            else if((p_obj->seq.home.var.home_sw_io_sts == SERVO_TRUE) &&\
                    (p_obj->seq.home.var.home_sw_io_sts_lst == SERVO_FALSE) &&\
                    (p_obj->seq.home.var.home_dpos_out < 0))
            {
                
                //get home switch
                p_obj->seq.home.var.first_flag = SERVO_TRUE;

                p_obj->seq.home.var.home_pos_stop_ref = DBL_MAX;
                //p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.var.spd_act * 1.0f);
                p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.home.traj.var.vel_curr);
                p_obj->seq.home.var.home_vel_max_ref  = (double)(p_obj->seq.var.hm_spd_search_inx * 1.0f);
                p_obj->seq.home.var.home_pos_start_ref = p_obj->seq.home.var.home_pos_acc_ref;

                p_obj->seq.home.traj.func.var_reset(&p_obj->seq.home.traj);
                p_obj->seq.home.traj.param.mode = TRAJ_MODE_TARPEZPIDAL;
                //planning
                p_obj->seq.home.traj.func.plan(&p_obj->seq.home.traj,&p_obj->seq.home.var.home_pos_start_ref,\
                                                &p_obj->seq.home.var.home_pos_stop_ref,&p_obj->seq.home.var.home_vel_start_ref,\
                                                &p_obj->seq.home.var.home_vel_stop_ref,&p_obj->seq.home.var.home_vel_max_ref,\
                                                &p_obj->seq.home.var.home_acc_ref,&p_obj->seq.home.var.home_dec_ref);
                
            }
            else if((p_obj->seq.home.var.home_sw_io_sts == SERVO_FALSE) &&\
                    (p_obj->seq.home.var.home_sw_io_sts_lst == SERVO_TRUE)&&\
                     (p_obj->seq.home.var.first_flag == SERVO_FALSE))
            {
                //leave home switch
                p_obj->seq.home.var.home_pos_stop_ref = -DBL_MAX;
                //p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.var.spd_act * 1.0f);
                p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.home.traj.var.vel_curr);
                p_obj->seq.home.var.home_vel_max_ref  = (double)(p_obj->seq.var.hm_spd_search_sw * 1.0f);
                p_obj->seq.home.var.home_pos_start_ref = p_obj->seq.home.var.home_pos_acc_ref;

                p_obj->seq.home.traj.func.var_reset(&p_obj->seq.home.traj);
                p_obj->seq.home.traj.param.mode = TRAJ_MODE_TARPEZPIDAL;
                //planning
                p_obj->seq.home.traj.func.plan(&p_obj->seq.home.traj,&p_obj->seq.home.var.home_pos_start_ref,\
                                                &p_obj->seq.home.var.home_pos_stop_ref,&p_obj->seq.home.var.home_vel_start_ref,\
                                                &p_obj->seq.home.var.home_vel_stop_ref,&p_obj->seq.home.var.home_vel_max_ref,\
                                                &p_obj->seq.home.var.home_acc_ref,&p_obj->seq.home.var.home_dec_ref);
            }
            else if((p_obj->seq.home.var.home_sw_io_sts == SERVO_FALSE) &&\
                    (p_obj->seq.home.var.home_sw_io_sts_lst == SERVO_TRUE)&&\
                     (p_obj->seq.home.var.first_flag == SERVO_TRUE))
            {
                p_obj->seq.home.var.home_acc_offset = p_obj->cur.rsv.acc_enc_fb2;
                p_obj->seq.home.var.switch_flag = SERVO_TRUE;
            }
            else 
            {
                ;
            }
            
            //searching
            p_obj->seq.home.traj.func.calculate(&p_obj->seq.home.traj,\
                                                    &p_obj->seq.home.var.home_pos_acc_ref,\
                                                    &p_obj->seq.home.var.home_traj_vel,\
                                                    &p_obj->seq.home.var.home_traj_acc);

            //set pos cmd
            p_obj->seq.home.var.home_dpos_out = p_obj->seq.home.var.home_pos_acc_ref - p_obj->seq.home.var.home_pos_acc_ref_lst;
            
            p_obj->seq.home.var.home_pos_acc_ref_lst = p_obj->seq.home.var.home_pos_acc_ref;
        break;
        case 11:
        case 27:
            //rasing edge
            if((p_obj->seq.home.var.neg_lim_sw_io_sts == SERVO_TRUE) &&\
               (p_obj->seq.home.var.neg_lim_sw_io_sts_lst == SERVO_FALSE) )
            {
                //get positive limitation switch
                p_obj->seq.home.var.home_pos_stop_ref = DBL_MAX;
                //p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.var.spd_act * 1.0f);
                p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.home.traj.var.vel_curr);
                p_obj->seq.home.var.home_vel_max_ref  = (double)(p_obj->seq.var.hm_spd_search_sw * 1.0f);
                p_obj->seq.home.var.home_pos_start_ref = p_obj->seq.home.var.home_pos_acc_ref;

                p_obj->seq.home.traj.func.var_reset(&p_obj->seq.home.traj);
                p_obj->seq.home.traj.param.mode = TRAJ_MODE_TARPEZPIDAL;
                //planning
                p_obj->seq.home.traj.func.plan(&p_obj->seq.home.traj,&p_obj->seq.home.var.home_pos_start_ref,\
                                                &p_obj->seq.home.var.home_pos_stop_ref,&p_obj->seq.home.var.home_vel_start_ref,\
                                                &p_obj->seq.home.var.home_vel_stop_ref,&p_obj->seq.home.var.home_vel_max_ref,\
                                                &p_obj->seq.home.var.home_acc_ref,&p_obj->seq.home.var.home_dec_ref);
            }
            else if((p_obj->seq.home.var.home_sw_io_sts == SERVO_TRUE) &&\
                    (p_obj->seq.home.var.home_sw_io_sts_lst == SERVO_FALSE) &&\
                    (p_obj->seq.home.var.home_dpos_out < 0))
            {
                
                //get home switch
                p_obj->seq.home.var.first_flag = SERVO_TRUE;

                p_obj->seq.home.var.home_pos_stop_ref = DBL_MAX;
                //p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.var.spd_act * 1.0f);
                p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.home.traj.var.vel_curr);
                p_obj->seq.home.var.home_vel_max_ref  = (double)(p_obj->seq.var.hm_spd_search_inx * 1.0f);
                p_obj->seq.home.var.home_pos_start_ref = p_obj->seq.home.var.home_pos_acc_ref;

                p_obj->seq.home.traj.func.var_reset(&p_obj->seq.home.traj);
                p_obj->seq.home.traj.param.mode = TRAJ_MODE_TARPEZPIDAL;
                //planning
                p_obj->seq.home.traj.func.plan(&p_obj->seq.home.traj,&p_obj->seq.home.var.home_pos_start_ref,\
                                                &p_obj->seq.home.var.home_pos_stop_ref,&p_obj->seq.home.var.home_vel_start_ref,\
                                                &p_obj->seq.home.var.home_vel_stop_ref,&p_obj->seq.home.var.home_vel_max_ref,\
                                                &p_obj->seq.home.var.home_acc_ref,&p_obj->seq.home.var.home_dec_ref);
                
            }
            else if((p_obj->seq.home.var.home_sw_io_sts == SERVO_FALSE) &&\
                    (p_obj->seq.home.var.home_sw_io_sts_lst == SERVO_TRUE)&&\
                     (p_obj->seq.home.var.first_flag == SERVO_FALSE))
            {
                //leave home switch
                p_obj->seq.home.var.home_pos_stop_ref = -DBL_MAX;
                //p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.var.spd_act * 1.0f);
                p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.home.traj.var.vel_curr);
                p_obj->seq.home.var.home_vel_max_ref  = (double)(p_obj->seq.var.hm_spd_search_sw * 1.0f);
                p_obj->seq.home.var.home_pos_start_ref = p_obj->seq.home.var.home_pos_acc_ref;

                p_obj->seq.home.traj.func.var_reset(&p_obj->seq.home.traj);
                p_obj->seq.home.traj.param.mode = TRAJ_MODE_TARPEZPIDAL;
                //planning
                p_obj->seq.home.traj.func.plan(&p_obj->seq.home.traj,&p_obj->seq.home.var.home_pos_start_ref,\
                                                &p_obj->seq.home.var.home_pos_stop_ref,&p_obj->seq.home.var.home_vel_start_ref,\
                                                &p_obj->seq.home.var.home_vel_stop_ref,&p_obj->seq.home.var.home_vel_max_ref,\
                                                &p_obj->seq.home.var.home_acc_ref,&p_obj->seq.home.var.home_dec_ref);
            }
            else if((p_obj->seq.home.var.home_sw_io_sts == SERVO_FALSE) &&\
                    (p_obj->seq.home.var.home_sw_io_sts_lst == SERVO_TRUE)&&\
                     (p_obj->seq.home.var.first_flag == SERVO_TRUE))
            {
                p_obj->seq.home.var.home_acc_offset = p_obj->cur.rsv.acc_enc_fb2;
                p_obj->seq.home.var.switch_flag = SERVO_TRUE;
            }
            else 
            {
                ;
            }
            
            //searching
            p_obj->seq.home.traj.func.calculate(&p_obj->seq.home.traj,\
                                                    &p_obj->seq.home.var.home_pos_acc_ref,\
                                                    &p_obj->seq.home.var.home_traj_vel,\
                                                    &p_obj->seq.home.var.home_traj_acc);

            //set pos cmd
            p_obj->seq.home.var.home_dpos_out = p_obj->seq.home.var.home_pos_acc_ref - p_obj->seq.home.var.home_pos_acc_ref_lst;
            
            p_obj->seq.home.var.home_pos_acc_ref_lst = p_obj->seq.home.var.home_pos_acc_ref;
        break;
        case 12:
        case 28:
            //rasing edge
            if((p_obj->seq.home.var.neg_lim_sw_io_sts == SERVO_TRUE) &&\
               (p_obj->seq.home.var.neg_lim_sw_io_sts_lst == SERVO_FALSE) )
            {
                //get limitation switch
                p_obj->seq.home.var.home_pos_stop_ref = DBL_MAX;
                //p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.var.spd_act * 1.0f);
                p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.home.traj.var.vel_curr);
                p_obj->seq.home.var.home_vel_max_ref  = (double)(p_obj->seq.var.hm_spd_search_sw * 1.0f);
                p_obj->seq.home.var.home_pos_start_ref = p_obj->seq.home.var.home_pos_acc_ref;

                p_obj->seq.home.traj.func.var_reset(&p_obj->seq.home.traj);
                p_obj->seq.home.traj.param.mode = TRAJ_MODE_TARPEZPIDAL;
                //planning
                p_obj->seq.home.traj.func.plan(&p_obj->seq.home.traj,&p_obj->seq.home.var.home_pos_start_ref,\
                                                &p_obj->seq.home.var.home_pos_stop_ref,&p_obj->seq.home.var.home_vel_start_ref,\
                                                &p_obj->seq.home.var.home_vel_stop_ref,&p_obj->seq.home.var.home_vel_max_ref,\
                                                &p_obj->seq.home.var.home_acc_ref,&p_obj->seq.home.var.home_dec_ref);
            }
            else if((p_obj->seq.home.var.home_sw_io_sts == SERVO_FALSE) &&\
                    (p_obj->seq.home.var.home_sw_io_sts_lst == SERVO_TRUE) )
            {
                //leave home switch
                p_obj->seq.home.var.first_flag = SERVO_TRUE;

                p_obj->seq.home.var.home_pos_stop_ref = -DBL_MAX;
                //p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.var.spd_act * 1.0f);
                p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.home.traj.var.vel_curr);
                p_obj->seq.home.var.home_vel_max_ref  = (double)(p_obj->seq.var.hm_spd_search_inx * 1.0f);
                p_obj->seq.home.var.home_pos_start_ref = p_obj->seq.home.var.home_pos_acc_ref;

                p_obj->seq.home.traj.func.var_reset(&p_obj->seq.home.traj);
                p_obj->seq.home.traj.param.mode = TRAJ_MODE_TARPEZPIDAL;
                //planning
                p_obj->seq.home.traj.func.plan(&p_obj->seq.home.traj,&p_obj->seq.home.var.home_pos_start_ref,\
                                                &p_obj->seq.home.var.home_pos_stop_ref,&p_obj->seq.home.var.home_vel_start_ref,\
                                                &p_obj->seq.home.var.home_vel_stop_ref,&p_obj->seq.home.var.home_vel_max_ref,\
                                                &p_obj->seq.home.var.home_acc_ref,&p_obj->seq.home.var.home_dec_ref);
                
            }
            else if((p_obj->seq.home.var.home_sw_io_sts == SERVO_TRUE) &&\
               (p_obj->seq.home.var.home_sw_io_sts_lst == SERVO_FALSE) &&\
               (p_obj->seq.home.var.home_dpos_out < 0) &&\
               (p_obj->seq.home.var.first_flag == SERVO_FALSE))
            {
                
                //get home switch
                p_obj->seq.home.var.home_pos_stop_ref = DBL_MAX;
                //p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.var.spd_act * 1.0f);
                p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.home.traj.var.vel_curr);
                p_obj->seq.home.var.home_vel_max_ref  = (double)(p_obj->seq.var.hm_spd_search_sw * 1.0f);
                p_obj->seq.home.var.home_pos_start_ref = p_obj->seq.home.var.home_pos_acc_ref;

                p_obj->seq.home.traj.func.var_reset(&p_obj->seq.home.traj);
                p_obj->seq.home.traj.param.mode = TRAJ_MODE_TARPEZPIDAL;

                //planning
                p_obj->seq.home.traj.func.plan(&p_obj->seq.home.traj,&p_obj->seq.home.var.home_pos_start_ref,\
                                                &p_obj->seq.home.var.home_pos_stop_ref,&p_obj->seq.home.var.home_vel_start_ref,\
                                                &p_obj->seq.home.var.home_vel_stop_ref,&p_obj->seq.home.var.home_vel_max_ref,\
                                                &p_obj->seq.home.var.home_acc_ref,&p_obj->seq.home.var.home_dec_ref);

            }
            else if((p_obj->seq.home.var.home_sw_io_sts == SERVO_TRUE) &&\
               (p_obj->seq.home.var.home_sw_io_sts_lst == SERVO_FALSE) &&\
               (p_obj->seq.home.var.first_flag == SERVO_TRUE) )
            {
                //get
                p_obj->seq.home.var.home_acc_offset = p_obj->cur.rsv.acc_enc_fb2;
                p_obj->seq.home.var.switch_flag = SERVO_TRUE;
            }
            else 
            {
                ;
            }
            
            //searching
            p_obj->seq.home.traj.func.calculate(&p_obj->seq.home.traj,\
                                                    &p_obj->seq.home.var.home_pos_acc_ref,\
                                                    &p_obj->seq.home.var.home_traj_vel,\
                                                    &p_obj->seq.home.var.home_traj_acc);

            //set pos cmd
            p_obj->seq.home.var.home_dpos_out = p_obj->seq.home.var.home_pos_acc_ref - p_obj->seq.home.var.home_pos_acc_ref_lst;
            
            p_obj->seq.home.var.home_pos_acc_ref_lst = p_obj->seq.home.var.home_pos_acc_ref;

        break;
        case 13:
        case 29:
            //rasing edge
            if((p_obj->seq.home.var.neg_lim_sw_io_sts == SERVO_TRUE) &&\
               (p_obj->seq.home.var.neg_lim_sw_io_sts_lst == SERVO_FALSE) )
            {
                //get positive limitation switch

                p_obj->seq.home.var.home_pos_stop_ref = DBL_MAX;
                //p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.var.spd_act * 1.0f);
                p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.home.traj.var.vel_curr);
                p_obj->seq.home.var.home_vel_max_ref  = (double)(p_obj->seq.var.hm_spd_search_sw * 1.0f);
                p_obj->seq.home.var.home_pos_start_ref = p_obj->seq.home.var.home_pos_acc_ref;

                p_obj->seq.home.traj.func.var_reset(&p_obj->seq.home.traj);
                p_obj->seq.home.traj.param.mode = TRAJ_MODE_TARPEZPIDAL;
                //planning
                p_obj->seq.home.traj.func.plan(&p_obj->seq.home.traj,&p_obj->seq.home.var.home_pos_start_ref,\
                                                &p_obj->seq.home.var.home_pos_stop_ref,&p_obj->seq.home.var.home_vel_start_ref,\
                                                &p_obj->seq.home.var.home_vel_stop_ref,&p_obj->seq.home.var.home_vel_max_ref,\
                                                &p_obj->seq.home.var.home_acc_ref,&p_obj->seq.home.var.home_dec_ref);
            }
            else if((p_obj->seq.home.var.home_sw_io_sts == SERVO_FALSE) &&\
                    (p_obj->seq.home.var.home_sw_io_sts_lst == SERVO_TRUE) )
            {
                //leave home switch
                p_obj->seq.home.var.first_flag = SERVO_TRUE;

                p_obj->seq.home.var.home_pos_stop_ref = DBL_MAX;
                //p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.var.spd_act * 1.0f);
                p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.home.traj.var.vel_curr);
                p_obj->seq.home.var.home_vel_max_ref  = (double)(p_obj->seq.var.hm_spd_search_inx * 1.0f);
                p_obj->seq.home.var.home_pos_start_ref = p_obj->seq.home.var.home_pos_acc_ref;

                p_obj->seq.home.traj.func.var_reset(&p_obj->seq.home.traj);
                p_obj->seq.home.traj.param.mode = TRAJ_MODE_TARPEZPIDAL;
                //planning
                p_obj->seq.home.traj.func.plan(&p_obj->seq.home.traj,&p_obj->seq.home.var.home_pos_start_ref,\
                                                &p_obj->seq.home.var.home_pos_stop_ref,&p_obj->seq.home.var.home_vel_start_ref,\
                                                &p_obj->seq.home.var.home_vel_stop_ref,&p_obj->seq.home.var.home_vel_max_ref,\
                                                &p_obj->seq.home.var.home_acc_ref,&p_obj->seq.home.var.home_dec_ref);
                
            }
            else if((p_obj->seq.home.var.home_sw_io_sts == SERVO_TRUE) &&\
               (p_obj->seq.home.var.home_sw_io_sts_lst == SERVO_FALSE) &&\
               (p_obj->seq.home.var.home_dpos_out > 0) &&\
               (p_obj->seq.home.var.first_flag == SERVO_FALSE))
            {
                
                //get home switch
                p_obj->seq.home.var.home_pos_stop_ref = -DBL_MAX;
                //p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.var.spd_act * 1.0f);
                p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.home.traj.var.vel_curr);
                p_obj->seq.home.var.home_vel_max_ref  = (double)(p_obj->seq.var.hm_spd_search_sw * 1.0f);
                p_obj->seq.home.var.home_pos_start_ref = p_obj->seq.home.var.home_pos_acc_ref;

                p_obj->seq.home.traj.func.var_reset(&p_obj->seq.home.traj);
                p_obj->seq.home.traj.param.mode = TRAJ_MODE_TARPEZPIDAL;

                //planning
                p_obj->seq.home.traj.func.plan(&p_obj->seq.home.traj,&p_obj->seq.home.var.home_pos_start_ref,\
                                                &p_obj->seq.home.var.home_pos_stop_ref,&p_obj->seq.home.var.home_vel_start_ref,\
                                                &p_obj->seq.home.var.home_vel_stop_ref,&p_obj->seq.home.var.home_vel_max_ref,\
                                                &p_obj->seq.home.var.home_acc_ref,&p_obj->seq.home.var.home_dec_ref);

            }
            else if((p_obj->seq.home.var.home_sw_io_sts == SERVO_TRUE) &&\
               (p_obj->seq.home.var.home_sw_io_sts_lst == SERVO_FALSE) &&\
               (p_obj->seq.home.var.first_flag == SERVO_TRUE) )
            {
                //get
                p_obj->seq.home.var.home_acc_offset = p_obj->cur.rsv.acc_enc_fb2;
                p_obj->seq.home.var.switch_flag = SERVO_TRUE;
            }
            else 
            {
                ;
            }
            
            //searching
            p_obj->seq.home.traj.func.calculate(&p_obj->seq.home.traj,\
                                                    &p_obj->seq.home.var.home_pos_acc_ref,\
                                                    &p_obj->seq.home.var.home_traj_vel,\
                                                    &p_obj->seq.home.var.home_traj_acc);

            //set pos cmd
            p_obj->seq.home.var.home_dpos_out = p_obj->seq.home.var.home_pos_acc_ref - p_obj->seq.home.var.home_pos_acc_ref_lst;
            
            p_obj->seq.home.var.home_pos_acc_ref_lst = p_obj->seq.home.var.home_pos_acc_ref;


        break;
        case 14:
        case 30:

            //rasing edge
            if((p_obj->seq.home.var.neg_lim_sw_io_sts == SERVO_TRUE) &&\
               (p_obj->seq.home.var.neg_lim_sw_io_sts_lst == SERVO_FALSE) )
            {
                //get positive limitation switch
                p_obj->seq.home.var.home_pos_stop_ref = DBL_MAX;
                //p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.var.spd_act * 1.0f);
                p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.home.traj.var.vel_curr);
                p_obj->seq.home.var.home_vel_max_ref  = (double)(p_obj->seq.var.hm_spd_search_sw * 1.0f);
                p_obj->seq.home.var.home_pos_start_ref = p_obj->seq.home.var.home_pos_acc_ref;

                p_obj->seq.home.traj.func.var_reset(&p_obj->seq.home.traj);
                p_obj->seq.home.traj.param.mode = TRAJ_MODE_TARPEZPIDAL;
                //planning
                p_obj->seq.home.traj.func.plan(&p_obj->seq.home.traj,&p_obj->seq.home.var.home_pos_start_ref,\
                                                &p_obj->seq.home.var.home_pos_stop_ref,&p_obj->seq.home.var.home_vel_start_ref,\
                                                &p_obj->seq.home.var.home_vel_stop_ref,&p_obj->seq.home.var.home_vel_max_ref,\
                                                &p_obj->seq.home.var.home_acc_ref,&p_obj->seq.home.var.home_dec_ref);
            }
            else if((p_obj->seq.home.var.home_sw_io_sts == SERVO_TRUE) &&\
                    (p_obj->seq.home.var.home_sw_io_sts_lst == SERVO_FALSE) &&\
                    (p_obj->seq.home.var.home_dpos_out > 0))
            {
                
                //get home switch
                p_obj->seq.home.var.first_flag = SERVO_TRUE;

                p_obj->seq.home.var.home_pos_stop_ref = -DBL_MAX;
                //p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.var.spd_act * 1.0f);
                p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.home.traj.var.vel_curr);
                p_obj->seq.home.var.home_vel_max_ref  = (double)(p_obj->seq.var.hm_spd_search_inx * 1.0f);
                p_obj->seq.home.var.home_pos_start_ref = p_obj->seq.home.var.home_pos_acc_ref;

                p_obj->seq.home.traj.func.var_reset(&p_obj->seq.home.traj);
                p_obj->seq.home.traj.param.mode = TRAJ_MODE_TARPEZPIDAL;
                //planning
                p_obj->seq.home.traj.func.plan(&p_obj->seq.home.traj,&p_obj->seq.home.var.home_pos_start_ref,\
                                                &p_obj->seq.home.var.home_pos_stop_ref,&p_obj->seq.home.var.home_vel_start_ref,\
                                                &p_obj->seq.home.var.home_vel_stop_ref,&p_obj->seq.home.var.home_vel_max_ref,\
                                                &p_obj->seq.home.var.home_acc_ref,&p_obj->seq.home.var.home_dec_ref);
                
            }
            else if((p_obj->seq.home.var.home_sw_io_sts == SERVO_FALSE) &&\
                    (p_obj->seq.home.var.home_sw_io_sts_lst == SERVO_TRUE)&&\
                     (p_obj->seq.home.var.first_flag == SERVO_FALSE))
            {
                //leave home switch
                p_obj->seq.home.var.home_pos_stop_ref = DBL_MAX;
                //p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.var.spd_act * 1.0f);
                p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.home.traj.var.vel_curr);
                p_obj->seq.home.var.home_vel_max_ref  = (double)(p_obj->seq.var.hm_spd_search_sw * 1.0f);
                p_obj->seq.home.var.home_pos_start_ref = p_obj->seq.home.var.home_pos_acc_ref;

                p_obj->seq.home.traj.func.var_reset(&p_obj->seq.home.traj);
                p_obj->seq.home.traj.param.mode = TRAJ_MODE_TARPEZPIDAL;
                //planning
                p_obj->seq.home.traj.func.plan(&p_obj->seq.home.traj,&p_obj->seq.home.var.home_pos_start_ref,\
                                                &p_obj->seq.home.var.home_pos_stop_ref,&p_obj->seq.home.var.home_vel_start_ref,\
                                                &p_obj->seq.home.var.home_vel_stop_ref,&p_obj->seq.home.var.home_vel_max_ref,\
                                                &p_obj->seq.home.var.home_acc_ref,&p_obj->seq.home.var.home_dec_ref);
            }
            else if((p_obj->seq.home.var.home_sw_io_sts == SERVO_FALSE) &&\
                    (p_obj->seq.home.var.home_sw_io_sts_lst == SERVO_TRUE)&&\
                     (p_obj->seq.home.var.first_flag == SERVO_TRUE))
            {
                p_obj->seq.home.var.home_acc_offset = p_obj->cur.rsv.acc_enc_fb2;
                p_obj->seq.home.var.switch_flag = SERVO_TRUE;
            }
            else 
            {
                ;
            }
            
            //searching
            p_obj->seq.home.traj.func.calculate(&p_obj->seq.home.traj,\
                                                    &p_obj->seq.home.var.home_pos_acc_ref,\
                                                    &p_obj->seq.home.var.home_traj_vel,\
                                                    &p_obj->seq.home.var.home_traj_acc);

            //set pos cmd
            p_obj->seq.home.var.home_dpos_out = p_obj->seq.home.var.home_pos_acc_ref - p_obj->seq.home.var.home_pos_acc_ref_lst;
            
            p_obj->seq.home.var.home_pos_acc_ref_lst = p_obj->seq.home.var.home_pos_acc_ref;

        break;

        case 17:
            //rasing edge
            if((p_obj->seq.home.var.neg_lim_sw_io_sts == SERVO_TRUE) &&\
               (p_obj->seq.home.var.neg_lim_sw_io_sts_lst == SERVO_FALSE))
            {
                //get positive limitation switch
                p_obj->seq.home.var.first_flag = SERVO_TRUE;
                p_obj->seq.home.var.home_pos_stop_ref = DBL_MAX;
                //p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.var.spd_act * 1.0f);
                p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.home.traj.var.vel_curr);
                p_obj->seq.home.var.home_vel_max_ref  = (double)(p_obj->seq.var.hm_spd_search_inx * 1.0f);
                p_obj->seq.home.var.home_pos_start_ref = p_obj->seq.home.var.home_pos_acc_ref;

                p_obj->seq.home.traj.func.var_reset(&p_obj->seq.home.traj);
                p_obj->seq.home.traj.param.mode = TRAJ_MODE_TARPEZPIDAL;
                //planning
                p_obj->seq.home.traj.func.plan(&p_obj->seq.home.traj,&p_obj->seq.home.var.home_pos_start_ref,\
                                                &p_obj->seq.home.var.home_pos_stop_ref,&p_obj->seq.home.var.home_vel_start_ref,\
                                                &p_obj->seq.home.var.home_vel_stop_ref,&p_obj->seq.home.var.home_vel_max_ref,\
                                                &p_obj->seq.home.var.home_acc_ref,&p_obj->seq.home.var.home_dec_ref);
            }
            else if((p_obj->seq.home.var.neg_lim_sw_io_sts == SERVO_FALSE) &&\
                    (p_obj->seq.home.var.neg_lim_sw_io_sts_lst == SERVO_TRUE)&&\
                     (p_obj->seq.home.var.first_flag == SERVO_FALSE))
            {
                //leave home switch
                p_obj->seq.home.var.home_pos_stop_ref = -DBL_MAX;
                //p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.var.spd_act * 1.0f);
                p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.home.traj.var.vel_curr);
                p_obj->seq.home.var.home_vel_max_ref  = (double)(p_obj->seq.var.hm_spd_search_sw * 1.0f);
                p_obj->seq.home.var.home_pos_start_ref = p_obj->seq.home.var.home_pos_acc_ref;

                p_obj->seq.home.traj.func.var_reset(&p_obj->seq.home.traj);
                p_obj->seq.home.traj.param.mode = TRAJ_MODE_TARPEZPIDAL;
                //planning
                p_obj->seq.home.traj.func.plan(&p_obj->seq.home.traj,&p_obj->seq.home.var.home_pos_start_ref,\
                                                &p_obj->seq.home.var.home_pos_stop_ref,&p_obj->seq.home.var.home_vel_start_ref,\
                                                &p_obj->seq.home.var.home_vel_stop_ref,&p_obj->seq.home.var.home_vel_max_ref,\
                                                &p_obj->seq.home.var.home_acc_ref,&p_obj->seq.home.var.home_dec_ref);
            }
            else if((p_obj->seq.home.var.neg_lim_sw_io_sts == SERVO_FALSE) &&\
                    (p_obj->seq.home.var.neg_lim_sw_io_sts_lst == SERVO_TRUE)&&\
                     (p_obj->seq.home.var.first_flag == SERVO_TRUE))
            {
                p_obj->seq.home.var.home_acc_offset = p_obj->cur.rsv.acc_enc_fb2;
                p_obj->seq.home.var.switch_flag = SERVO_TRUE;
            }
            else 
            {
                ;
            }
            
            //searching
            p_obj->seq.home.traj.func.calculate(&p_obj->seq.home.traj,\
                                                    &p_obj->seq.home.var.home_pos_acc_ref,\
                                                    &p_obj->seq.home.var.home_traj_vel,\
                                                    &p_obj->seq.home.var.home_traj_acc);

            //set pos cmd
            p_obj->seq.home.var.home_dpos_out = p_obj->seq.home.var.home_pos_acc_ref - p_obj->seq.home.var.home_pos_acc_ref_lst;
            
            p_obj->seq.home.var.home_pos_acc_ref_lst = p_obj->seq.home.var.home_pos_acc_ref;

        break;
        case 18:
            //rasing edge
            if((p_obj->seq.home.var.pos_lim_sw_io_sts == SERVO_TRUE) &&\
               (p_obj->seq.home.var.pos_lim_sw_io_sts_lst == SERVO_FALSE))
            {
                //get positive limitation switch
                p_obj->seq.home.var.first_flag = SERVO_TRUE;
                p_obj->seq.home.var.home_pos_stop_ref = -DBL_MAX;
                //p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.var.spd_act * 1.0f);
                p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.home.traj.var.vel_curr);
                p_obj->seq.home.var.home_vel_max_ref  = (double)(p_obj->seq.var.hm_spd_search_inx * 1.0f);
                p_obj->seq.home.var.home_pos_start_ref = p_obj->seq.home.var.home_pos_acc_ref;

                p_obj->seq.home.traj.func.var_reset(&p_obj->seq.home.traj);
                p_obj->seq.home.traj.param.mode = TRAJ_MODE_TARPEZPIDAL;
                //planning
                p_obj->seq.home.traj.func.plan(&p_obj->seq.home.traj,&p_obj->seq.home.var.home_pos_start_ref,\
                                                &p_obj->seq.home.var.home_pos_stop_ref,&p_obj->seq.home.var.home_vel_start_ref,\
                                                &p_obj->seq.home.var.home_vel_stop_ref,&p_obj->seq.home.var.home_vel_max_ref,\
                                                &p_obj->seq.home.var.home_acc_ref,&p_obj->seq.home.var.home_dec_ref);
            }
            else if((p_obj->seq.home.var.pos_lim_sw_io_sts == SERVO_FALSE) &&\
                    (p_obj->seq.home.var.pos_lim_sw_io_sts_lst == SERVO_TRUE)&&\
                     (p_obj->seq.home.var.first_flag == SERVO_FALSE))
            {
                //leave home switch
                p_obj->seq.home.var.home_pos_stop_ref = DBL_MAX;
                //p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.var.spd_act * 1.0f);
                p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.home.traj.var.vel_curr);
                p_obj->seq.home.var.home_vel_max_ref  = (double)(p_obj->seq.var.hm_spd_search_sw * 1.0f);
                p_obj->seq.home.var.home_pos_start_ref = p_obj->seq.home.var.home_pos_acc_ref;

                p_obj->seq.home.traj.func.var_reset(&p_obj->seq.home.traj);
                p_obj->seq.home.traj.param.mode = TRAJ_MODE_TARPEZPIDAL;
                //planning
                p_obj->seq.home.traj.func.plan(&p_obj->seq.home.traj,&p_obj->seq.home.var.home_pos_start_ref,\
                                                &p_obj->seq.home.var.home_pos_stop_ref,&p_obj->seq.home.var.home_vel_start_ref,\
                                                &p_obj->seq.home.var.home_vel_stop_ref,&p_obj->seq.home.var.home_vel_max_ref,\
                                                &p_obj->seq.home.var.home_acc_ref,&p_obj->seq.home.var.home_dec_ref);
            }
            else if((p_obj->seq.home.var.pos_lim_sw_io_sts == SERVO_FALSE) &&\
                    (p_obj->seq.home.var.pos_lim_sw_io_sts_lst == SERVO_TRUE)&&\
                     (p_obj->seq.home.var.first_flag == SERVO_TRUE))
            {
                p_obj->seq.home.var.home_acc_offset = p_obj->cur.rsv.acc_enc_fb2;
                p_obj->seq.home.var.switch_flag = SERVO_TRUE;
            }
            else 
            {
                ;
            }
            
            //searching
            p_obj->seq.home.traj.func.calculate(&p_obj->seq.home.traj,\
                                                    &p_obj->seq.home.var.home_pos_acc_ref,\
                                                    &p_obj->seq.home.var.home_traj_vel,\
                                                    &p_obj->seq.home.var.home_traj_acc);

            //set pos cmd
            p_obj->seq.home.var.home_dpos_out = p_obj->seq.home.var.home_pos_acc_ref - p_obj->seq.home.var.home_pos_acc_ref_lst;
            
            p_obj->seq.home.var.home_pos_acc_ref_lst = p_obj->seq.home.var.home_pos_acc_ref;

        break;
        case 101:
        case 102:
        case 103:
        case 104:
            //TODO:add judge hardware limitation 
            if(p_obj->seq.home.var.switch_flag != SERVO_TRUE)
            {
                //get spd
                ltmp = QABS(p_obj->cur.rsv.mot_spd);
                if(ltmp <= p_obj->seq.home.param.stall_spd_lim)
                {
                    p_obj->seq.home.var.home_search_cnt++;
                }

                if(p_obj->seq.home.var.home_search_cnt >= p_obj->seq.home.param.stall_jdg_tim)
                {
                    
                    //leave hardware limitation
                    if(p_obj->seq.param.hm_mode == 101)
                    {
                        p_obj->seq.home.var.home_pos_stop_ref = DBL_MAX;
                    }
                    else if (p_obj->seq.param.hm_mode == 102) 
                    {
                        p_obj->seq.home.var.home_pos_stop_ref = -DBL_MAX;
                    }
                    else 
                    {
                        //103 104
                        p_obj->seq.home.var.home_pos_stop_ref = 0;
                        p_obj->seq.home.var.home_acc_offset = p_obj->cur.rsv.acc_enc_fb2;
                    }

                    //p_obj->seq.home.var.home_pos_stop_ref = (p_obj->seq.param.hm_mode == 101)?DBL_MAX:(-DBL_MAX);

                    //if(p_obj->seq.param.hm_mode == 103 || p_obj->seq.param.hm_mode == 104)
                    //{
                    //    p_obj->seq.home.var.home_pos_stop_ref = 0;
                    //}

                    p_obj->seq.home.var.home_vel_start_ref = 0;
                    p_obj->seq.home.var.home_vel_max_ref  = (double)(p_obj->seq.var.hm_spd_search_inx * 1.0f);
                    //p_obj->seq.home.var.home_pos_start_ref = (double)(p_obj->seq.home.var.home_pos_acc_ref* 1.0f);
                    p_obj->seq.home.var.home_pos_start_ref   = 0;
                    p_obj->seq.home.var.home_pos_acc_ref     = 0;
                    p_obj->seq.home.var.home_pos_acc_ref_lst = 0;

                    p_obj->seq.home.traj.func.var_reset(&p_obj->seq.home.traj);
                    p_obj->seq.home.traj.param.mode = TRAJ_MODE_TARPEZPIDAL;
                    //planning
                    p_obj->seq.home.traj.func.plan(&p_obj->seq.home.traj,&p_obj->seq.home.var.home_pos_start_ref,\
                                                    &p_obj->seq.home.var.home_pos_stop_ref,&p_obj->seq.home.var.home_vel_start_ref,\
                                                    &p_obj->seq.home.var.home_vel_stop_ref,&p_obj->seq.home.var.home_vel_max_ref,\
                                                    &p_obj->seq.home.var.home_acc_ref,&p_obj->seq.home.var.home_dec_ref);
                    
                    p_obj->seq.home.var.switch_flag = SERVO_TRUE;
                    //p_obj->seq.home.var.stall_flag  = SERVO_FALSE;

                    //pos ctrl var clear
                    p_obj->pos.ctrl.func.fp_pos_loop_var_init(&p_obj->pos.ctrl,&p_obj->cur);
                    p_obj->pos.egear_ex.func.fp_egear_var_init(&p_obj->pos.egear_ex);
                    p_obj->pos.egear_in.func.fp_egear_var_init(&p_obj->pos.egear_in);
                    p_obj->pos.filter.func.fp_posref_filter_var_init(&p_obj->pos.filter);
                    p_obj->vel.ctrl.func.fp_vel_loop_var_init(&p_obj->vel.ctrl);
                    p_obj->cur.ctrl.func.fp_curctl_vars_init(&p_obj->cur.ctrl);
                }
            
            }

            //searching
            p_obj->seq.home.traj.func.calculate(&p_obj->seq.home.traj,\
                                                &p_obj->seq.home.var.home_pos_acc_ref,\
                                                &p_obj->seq.home.var.home_traj_vel,\
                                                &p_obj->seq.home.var.home_traj_acc);

            //set pos cmd
            p_obj->seq.home.var.home_dpos_out = p_obj->seq.home.var.home_pos_acc_ref - p_obj->seq.home.var.home_pos_acc_ref_lst;
        
            p_obj->seq.home.var.home_pos_acc_ref_lst = p_obj->seq.home.var.home_pos_acc_ref;

        break;

        default:

        break;
    
    }

	return SERVO_OK;
}

//search inx state------------------------------------------------------------------------------------------
#define SEARCH_HOME_SEARCH_INX_STATE_NAME "search_inx_state"
static  misc_fsm_event_t search_inx_state_event_handler(misc_fsm_t *m_fsm,misc_fsm_event_t m_event,void *param)
{
	//get pointer
    servo_object_t        *p_obj   = (servo_object_t *)param;

    if(m_event == MISC_FSM_EVENT_ENTER)
	{
        
        //enable z capture
        p_obj->cur.rsv.func.fp_enc_enable_z_capture(&p_obj->cur.rsv);
        p_obj->seq.home.var.home_search_cnt = 0;

		return MISC_FSM_EVENT_NULL;
	}
    else if (m_event == SEARCH_HOME_EVENT_4) 
    {
        
        p_obj->seq.home.var.index_flag = SERVO_FALSE;
        m_fsm->func.transfer(m_fsm,&p_obj->seq.home.fsm.search_done_state,param);
        return MISC_FSM_EVENT_NULL;
    }
    else if (m_event == MISC_FSM_EVENT_EXIT) 
	{
        p_obj->seq.home.var.home_search_cnt = 0;
		return MISC_FSM_EVENT_NULL;
	}
    else
	{
		return MISC_FSM_EVENT_NULL;
	}

}

static int16_t search_inx_state_task(misc_fsm_state_t *m_state , void *param)
{
	//get pointer
    (void)m_state;
    servo_object_t        *p_obj   = (servo_object_t *)param;

    switch (p_obj->seq.param.hm_mode) 
    {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 33:
        case 34:
        case 101:
        case 102:
            //get index flag
            p_obj->cur.rsv.func.fp_enc_get_capture_flag(&p_obj->cur.rsv,(uint8_t*)&p_obj->seq.home.var.index_flag);
            
            //get capture position
            if(p_obj->seq.home.var.index_flag == SERVO_TRUE)
            {
                p_obj->cur.rsv.func.fp_enc_get_capture_pos(&p_obj->cur.rsv,&p_obj->seq.home.var.home_acc_offset);
            }

        break;

        case 17:
        case 18:
        case 19:
        case 20:
        case 21:
        case 22:
        case 23:
        case 24:
        case 25:
        case 26:
        case 27:
        case 28:
        case 29:
        case 30:
        case 103:
        case 104:
            p_obj->seq.home.var.index_flag = SERVO_TRUE;

#if 0
            p_obj->seq.home.var.get_index_flag = SERVO_TRUE;
            
            //103 104 type special handling
            if(p_obj->seq.param.hm_mode != 103 &&  p_obj->seq.param.hm_mode != 104)
            {
                p_obj->cur.rsv.func.fp_enc_get_capture_flag(&p_obj->cur.rsv,(uint8_t*)&p_obj->seq.home.var.index_flag);
            }
            else 
            {
                p_obj->seq.home.var.index_flag = SERVO_TRUE;
            }
            

            if(p_obj->seq.home.var.index_flag == SERVO_TRUE)
            {
                if(p_obj->seq.param.hm_mode != 103 && p_obj->seq.param.hm_mode != 104)
                {
                    p_obj->cur.rsv.func.fp_enc_get_capture_pos(&p_obj->cur.rsv,&p_obj->seq.home.var.home_acc_offset);
                }
                else 
                {
                    ;
                }   

                
                //store the encoder data
                if(0 == p_obj->cur.rsv.param.maskflag.bit.TENC)
                {
                    p_obj->seq.home.var.hm_enc_mul = p_obj->cur.rsv.pos2_mul;
                    p_obj->seq.home.var.hm_enc_sig = p_obj->cur.rsv.pos2_org + p_obj->cur.rsv.pos3_org;
                }
                else 
                {
                    p_obj->seq.home.var.hm_enc_mul = p_obj->cur.rsv.pos2_mul;
                    p_obj->seq.home.var.hm_enc_sig = p_obj->cur.rsv.pos2_org;
                }
                //stop
  
                p_obj->seq.home.var.home_vel_max_ref   = (double)(p_obj->seq.var.hm_spd_search_sw     * 1.0f);
                p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.home.traj.var.vel_curr);
                //p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.var.spd_act * 1.0f);

                if(p_obj->seq.param.mask_flag.bits.HMOFT)
                {
                    p_obj->seq.home.var.home_pos_start_ref = (double)(p_obj->seq.home.var.home_pos_acc_ref * 1.0f);
                    p_obj->seq.home.var.home_pos_stop_ref  = p_obj->seq.home.var.home_pos_start_ref;
                }
                else 
                {
                    //run back
                    p_obj->seq.var.pos_act = p_obj->cur.rsv.acc_enc_fb2 -\
                                             p_obj->seq.home.var.home_acc_offset +\
                                             p_obj->seq.param.pos_home_offset;


                    //get delta pos command
                    //lltmp = (p_obj->seq.home.var.home_pos_acc_ref -  p_obj->seq.home.var.home_index_pos_ref);
                    
                    p_obj->seq.home.var.home_pos_start_ref = (double)(p_obj->seq.var.pos_act * 1.0f);
                    p_obj->seq.home.var.home_pos_acc_ref   = p_obj->seq.home.var.home_pos_start_ref;
                    p_obj->seq.home.var.home_pos_acc_ref_lst = p_obj->seq.home.var.home_pos_acc_ref;
                    p_obj->seq.home.var.home_pos_stop_ref  = 0;
                }

                


                p_obj->seq.home.traj.func.var_reset(&p_obj->seq.home.traj);
                p_obj->seq.home.traj.param.mode = TRAJ_MODE_TARPEZPIDAL;

                //planning
                p_obj->seq.home.traj.func.plan(&p_obj->seq.home.traj,&p_obj->seq.home.var.home_pos_start_ref,\
                                                &p_obj->seq.home.var.home_pos_stop_ref,&p_obj->seq.home.var.home_vel_start_ref,\
                                                &p_obj->seq.home.var.home_vel_stop_ref,&p_obj->seq.home.var.home_vel_max_ref,\
                                                &p_obj->seq.home.var.home_acc_ref,&p_obj->seq.home.var.home_dec_ref);
                
                //pos ctrl var clear
                p_obj->pos.ctrl.func.fp_pos_loop_var_init(&p_obj->pos.ctrl,&p_obj->cur);
                p_obj->pos.egear_ex.func.fp_egear_var_init(&p_obj->pos.egear_ex);
                p_obj->pos.egear_in.func.fp_egear_var_init(&p_obj->pos.egear_in);
                p_obj->pos.filter.func.fp_posref_filter_var_init(&p_obj->pos.filter);
                //p_obj->vel.ctrl.func.fp_vel_loop_var_init(&p_obj->vel.ctrl);
                //p_obj->cur.ctrl.func.fp_curctl_vars_init(&p_obj->cur.ctrl);
                
            }
                        
            //searching
            p_obj->seq.home.traj.func.calculate(&p_obj->seq.home.traj,\
                                                    &p_obj->seq.home.var.home_pos_acc_ref,\
                                                    &p_obj->seq.home.var.home_traj_vel,\
                                                    &p_obj->seq.home.var.home_traj_acc);

            //set pos cmd
            p_obj->seq.home.var.home_dpos_out = p_obj->seq.home.var.home_pos_acc_ref - p_obj->seq.home.var.home_pos_acc_ref_lst;
            
            p_obj->seq.home.var.home_pos_acc_ref_lst = p_obj->seq.home.var.home_pos_acc_ref;
#endif

        break;

        default:

        break;
    
    }

    if(p_obj->seq.home.var.index_flag == SERVO_TRUE)
    {

        //store the encoder data
        if(0 == p_obj->cur.rsv.param.maskflag.bit.TENC)
        {
            p_obj->seq.home.var.hm_enc_mul = p_obj->cur.rsv.pos2_mul;
            //p_obj->seq.home.var.hm_enc_sig = p_obj->cur.rsv.pos2_org + p_obj->cur.rsv.pos3_org;
            p_obj->seq.home.var.hm_enc_sig = _enc_align(p_obj);
        }
        else 
        {
            p_obj->seq.home.var.hm_enc_mul = p_obj->cur.rsv.pos2_mul;
            p_obj->seq.home.var.hm_enc_sig = p_obj->cur.rsv.pos2_org;
        }
        //stop

        p_obj->seq.home.var.home_vel_max_ref   = (double)(p_obj->seq.var.hm_spd_search_sw     * 1.0f);
        p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.home.traj.var.vel_curr);
        //p_obj->seq.home.var.home_vel_start_ref = (double)(p_obj->seq.var.spd_act * 1.0f);

        if(p_obj->seq.param.mask_flag.bits.HMOFT)
        {
            p_obj->seq.home.var.home_pos_start_ref = (double)(p_obj->seq.home.var.home_pos_acc_ref * 1.0f);
            p_obj->seq.home.var.home_pos_stop_ref  = p_obj->seq.home.var.home_pos_start_ref;
        }
        else 
        {
            //run back
            p_obj->seq.var.pos_act = p_obj->cur.rsv.acc_enc_fb2 -\
                                     p_obj->seq.home.var.home_acc_offset +\
                                     p_obj->seq.param.pos_home_offset;


            //get delta pos command
            //lltmp = (p_obj->seq.home.var.home_pos_acc_ref -  p_obj->seq.home.var.home_index_pos_ref);
            
            p_obj->seq.home.var.home_pos_start_ref = (double)(p_obj->seq.var.pos_act * 1.0f);
            p_obj->seq.home.var.home_pos_acc_ref   = p_obj->seq.home.var.home_pos_start_ref;
            p_obj->seq.home.var.home_pos_acc_ref_lst = p_obj->seq.home.var.home_pos_acc_ref;
            p_obj->seq.home.var.home_pos_stop_ref  = 0;
        }

        


        p_obj->seq.home.traj.func.var_reset(&p_obj->seq.home.traj);
        p_obj->seq.home.traj.param.mode = TRAJ_MODE_TARPEZPIDAL;

        //planning
        p_obj->seq.home.traj.func.plan(&p_obj->seq.home.traj,&p_obj->seq.home.var.home_pos_start_ref,\
                                        &p_obj->seq.home.var.home_pos_stop_ref,&p_obj->seq.home.var.home_vel_start_ref,\
                                        &p_obj->seq.home.var.home_vel_stop_ref,&p_obj->seq.home.var.home_vel_max_ref,\
                                        &p_obj->seq.home.var.home_acc_ref,&p_obj->seq.home.var.home_dec_ref);
        
        //pos ctrl var clear
        p_obj->pos.ctrl.func.fp_pos_loop_var_init(&p_obj->pos.ctrl,&p_obj->cur);
        p_obj->pos.egear_ex.func.fp_egear_var_init(&p_obj->pos.egear_ex);
        p_obj->pos.egear_in.func.fp_egear_var_init(&p_obj->pos.egear_in);
        p_obj->pos.filter.func.fp_posref_filter_var_init(&p_obj->pos.filter);

    }

    //searching
    p_obj->seq.home.traj.func.calculate(&p_obj->seq.home.traj,\
                                            &p_obj->seq.home.var.home_pos_acc_ref,\
                                            &p_obj->seq.home.var.home_traj_vel,\
                                            &p_obj->seq.home.var.home_traj_acc);

    //set pos cmd
    p_obj->seq.home.var.home_dpos_out = p_obj->seq.home.var.home_pos_acc_ref - p_obj->seq.home.var.home_pos_acc_ref_lst;
    
    p_obj->seq.home.var.home_pos_acc_ref_lst = p_obj->seq.home.var.home_pos_acc_ref;

	return SERVO_OK;
}


//search done state------------------------------------------------------------------------------------------
#define SEARCH_HOME_SEARCH_DONE_STATE_NAME "search_done_state"
static  misc_fsm_event_t search_done_state_event_handler(misc_fsm_t *m_fsm,misc_fsm_event_t m_event,void *param)
{
	//get pointer
    servo_object_t        *p_obj   = (servo_object_t *)param;
    int32_t kx,ky;
    if(m_event == MISC_FSM_EVENT_ENTER)
	{


		return MISC_FSM_EVENT_NULL;
	}
    else if (m_event == SEARCH_HOME_EVENT_5) 
    {
        p_obj->seq.home.var.home_finish = SERVO_TRUE;
        p_obj->seq.home.var.done_flag   = SERVO_FALSE;
        m_fsm->func.transfer(m_fsm,&p_obj->seq.home.fsm.idle_state,param);
        return MISC_FSM_EVENT_NULL;
    }
    else if (m_event == MISC_FSM_EVENT_EXIT) 
	{
        //recover parameters

        //Set torque limitation
        //200F 0C
        if(p_obj->seq.param.hm_mode == 101 ||\
           p_obj->seq.param.hm_mode == 102 ||\
           p_obj->seq.param.hm_mode == 103 ||\
           p_obj->seq.param.hm_mode == 104)
        {
            if(p_obj->vel.ctrl.param.abs_rat != p_obj->seq.home.param.stall_trq_rat)
            {
                kx = (int32_t)p_obj->vel.ctrl.param.abs_rat * p_obj->vel.ctrl.param.pos_rat;
                ky = -((int32_t)p_obj->vel.ctrl.param.abs_rat * p_obj->vel.ctrl.param.neg_rat);

                p_obj->vel.ctrl.param.ulim_kv = QSATLMT(kx,0x04000000,0);
                p_obj->vel.ctrl.param.llim_kv = QSATLMT(ky,0,-0x04000000);

                p_obj->vel.ctrl.param.ulim_ki = QSATLMT(kx,0x04000000,0);
                p_obj->vel.ctrl.param.llim_ki = QSATLMT(ky,0,-0x04000000);
            }
        }

		return MISC_FSM_EVENT_NULL;
	}
    else
	{
		return MISC_FSM_EVENT_NULL;
	}

}

static int16_t search_done_state_task(misc_fsm_state_t *m_state , void *param)
{
	//get pointer
    (void)m_state;
    servo_object_t        *p_obj   = (servo_object_t *)param;
    switch (p_obj->seq.param.hm_mode) 
    {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 17:
        case 18:
        case 19:
        case 20:
        case 21:
        case 22:
        case 23:
        case 24:
        case 25:
        case 26:
        case 27:
        case 28:
        case 29:
        case 30:
        case 33:
        case 34:
        case 101:
        case 102:
        case 103:
        case 104:
                        
            //searching
            p_obj->seq.home.traj.func.calculate(&p_obj->seq.home.traj,\
                                                    &p_obj->seq.home.var.home_pos_acc_ref,\
                                                    &p_obj->seq.home.var.home_traj_vel,\
                                                    &p_obj->seq.home.var.home_traj_acc);

            //set pos cmd
            p_obj->seq.home.var.home_dpos_out = p_obj->seq.home.var.home_pos_acc_ref - p_obj->seq.home.var.home_pos_acc_ref_lst;
            
            p_obj->seq.home.var.home_pos_acc_ref_lst = p_obj->seq.home.var.home_pos_acc_ref;
            
            if(p_obj->seq.home.traj.var.finish == SERVO_TRUE)
            {
                p_obj->seq.home.var.home_search_cnt++;
                if(p_obj->seq.home.var.home_search_cnt >=p_obj->seq.home.param.home_delay_tim)
                {
                    p_obj->seq.home.var.done_flag = SERVO_TRUE;
                }
            }


        break;

        default:

        break;
    
    }

	return SERVO_OK;
}

int16_t app_servo_home_init(struct app_servo_home *m_home,void *m_obj,int16_t m_axis)
{

    int16_t rtn = SERVO_OK;

    if(SERVO_PARAMS_EX_MEM_EN == SERVO_ENABLE)
    {

        sev_param_read16(OBJ_MEM_2020_01_ADDR, (uint16_t*)&m_home->param.home_delay_tim,m_axis);
        sev_param_read16(OBJ_MEM_2020_02_ADDR, (uint16_t*)&m_home->param.stall_trq_rat,m_axis);
        sev_param_read16(OBJ_MEM_2020_03_ADDR, (uint16_t*)&m_home->param.stall_jdg_tim,m_axis);
        sev_param_read32(OBJ_MEM_2020_04_ADDR, (uint32_t*)&m_home->param.stall_spd_lim,m_axis);

    }
    else 
    {
        m_home->param.home_delay_tim = 1600;

        m_home->param.stall_spd_lim  = 150;
        m_home->param.stall_jdg_tim  = 3200;
        m_home->param.stall_trq_rat  = 409;
    }

    //sub module init
    traj_module_init(&m_home->traj,m_obj,m_axis);
    


    //init fsm
    misc_fsm_state_create(&m_home->fsm.idle_state,SEARCH_HOME_IDLE_STATE_NAME,\
							idle_state_event_handler, idle_state_task,&_search_home_fsm_root);

    misc_fsm_state_create(&m_home->fsm.ready_search_state,SEARCH_HOME_READY_STATE_NAME,\
							ready_state_event_handler, ready_state_task,&_search_home_fsm_root);
    
    misc_fsm_state_create(&m_home->fsm.search_switch_state,SEARCH_HOME_SEARCH_SW_STATE_NAME,\
							search_sw_state_event_handler, search_sw_state_task,&_search_home_fsm_root);

    misc_fsm_state_create(&m_home->fsm.search_index_state,SEARCH_HOME_SEARCH_INX_STATE_NAME,\
							search_inx_state_event_handler, search_inx_state_task,&_search_home_fsm_root);
    
    misc_fsm_state_create(&m_home->fsm.search_done_state,SEARCH_HOME_SEARCH_DONE_STATE_NAME,\
							search_done_state_event_handler, search_done_state_task,&_search_home_fsm_root);
    //idle state
	misc_fsm_create(&m_home->fsm.fsm, &m_home->fsm.idle_state);

    //var------------------------------------------------------------------------------
    m_home->var.home_search_cnt = 0;
    m_home->var.home_finish     = 0;
    m_home->var.index_flag      = 0;
    m_home->var.ready_flag      = 0;
    m_home->var.switch_flag     = 0;
    m_home->var.done_flag       = 0;
    m_home->var.get_index_flag      = 0;
    m_home->var.first_flag      = 0;


    m_home->var.home_acc_offset = 0;
    m_home->var.home_finish       = 0;
    m_home->var.home_sw_io_sts  = 0;
    m_home->var.neg_lim_sw_io_sts  = 0;
    m_home->var.pos_lim_sw_io_sts  = 0;
    m_home->var.home_sw_io_sts_lst = 0;
    m_home->var.neg_lim_sw_io_sts_lst = 0;
    m_home->var.pos_lim_sw_io_sts_lst = 0;

    m_home->var.home_dpos_out = 0;
    m_home->var.home_traj_vel         = 0;
    m_home->var.home_traj_acc         = 0;
    m_home->var.home_pos_acc_ref      = 0;
    m_home->var.home_pos_acc_ref_lst  = 0;
    m_home->var.home_index_pos_ref    = 0;


    m_home->var.home_pos_start_ref    = 0;
    m_home->var.home_pos_stop_ref     = 0;
    m_home->var.home_vel_start_ref    = 0;
    m_home->var.home_vel_stop_ref     = 0;
    m_home->var.home_vel_max_ref      = 0;
    m_home->var.home_acc_ref          = 0;
    m_home->var.home_dec_ref          = 0;


    //function-------------------------------------------------------------------------
    m_home->func.fp_servo_home_init   = app_servo_home_init;
    m_home->func.fp_servo_search_home = app_servo_search_home;
    m_home->func.fp_servo_home_reset  = app_servo_home_reset;

    return rtn;
}

static misc_fsm_event_t _get_fsm_event(struct app_servo_home *m_home ,void *m_servo)
{
    misc_fsm_event_t m_event       = MISC_FSM_EVENT_NULL;
    servo_object_t        *p_obj   = (servo_object_t *)m_servo;

    //common event get
    if(m_home->fsm.fsm.current_state == &m_home->fsm.idle_state &&\
        p_obj->seq.var.hm_start == SERVO_TRUE)
    {
        m_event = SEARCH_HOME_EVENT_1;
    }

    switch (p_obj->seq.param.hm_mode) 
    {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 17:
        case 18:
        case 19:
        case 20:
        case 21:
        case 22:
        case 23:
        case 24:
        case 25:
        case 26:
        case 27:
        case 28:
        case 29:
        case 30:
        case 101:
        case 102:
        case 103:
        case 104:

            if(m_home->fsm.fsm.current_state == &m_home->fsm.ready_search_state &&\
                p_obj->seq.home.var.ready_flag == SERVO_TRUE)
            {
                m_event = SEARCH_HOME_EVENT_2;
            }

            if(m_home->fsm.fsm.current_state == &m_home->fsm.search_switch_state &&\
                p_obj->seq.home.var.switch_flag == SERVO_TRUE)
            {
                m_event = SEARCH_HOME_EVENT_3;
            }

            if(m_home->fsm.fsm.current_state == &m_home->fsm.search_index_state &&\
                p_obj->seq.home.var.index_flag == SERVO_TRUE)
            {
                m_event = SEARCH_HOME_EVENT_4;
            }

        break;

        case 33:
        case 34:

            if(m_home->fsm.fsm.current_state == &m_home->fsm.ready_search_state &&\
                p_obj->seq.home.var.ready_flag == SERVO_TRUE)
            {
                m_event = SEARCH_HOME_EVENT_6;
            }

            if(m_home->fsm.fsm.current_state == &m_home->fsm.search_index_state &&\
                p_obj->seq.home.var.index_flag == SERVO_TRUE)
            {
                m_event = SEARCH_HOME_EVENT_4;
            }

        break;
        case 35:

            //dont need switch fsm state
            m_event = MISC_FSM_EVENT_NULL;


        break;

        default:

        break;


    }

    //common event get
    if(m_home->fsm.fsm.current_state == &m_home->fsm.search_done_state &&\
        p_obj->seq.home.var.done_flag == SERVO_TRUE)
    {

        m_event = SEARCH_HOME_EVENT_5;

    }




    return m_event;
}

int16_t app_servo_search_home(struct app_servo_home *m_home,void *m_servo,int32_t *m_dpos)
{

    int16_t rtn = SERVO_OK;
    uint32_t io_sts = 0;
    misc_fsm_event_t m_event = MISC_FSM_EVENT_NULL;
    servo_object_t        *p_obj   = (servo_object_t *)m_servo;
    int16_t m_axis = p_obj->cur.param.axis_num;

    //DONE:get io input-------------------------------------------------------------------
    rtn = p_obj->cur.drv.func.fp_io_get_input_value(&p_obj->cur.drv,&io_sts,m_axis);
    
    //postive switch
    if(io_sts & p_obj->io.param.plim_sw_ioi_index)
    {
        m_home->var.pos_lim_sw_io_sts = SERVO_TRUE;
    }
    else 
    {
        m_home->var.pos_lim_sw_io_sts = SERVO_FALSE;
    }
    //negative switch
    if(io_sts & p_obj->io.param.nlim_sw_ioi_index)
    {
        m_home->var.neg_lim_sw_io_sts = SERVO_TRUE;
    }
    else 
    {
        m_home->var.neg_lim_sw_io_sts = SERVO_FALSE;
    }
    
    //home switch
    if(io_sts & p_obj->io.param.home_sw_ioi_index)
    {
        m_home->var.home_sw_io_sts = SERVO_TRUE;
    }
    else 
    {
        m_home->var.home_sw_io_sts = SERVO_FALSE;
    }
    //end get io input--------------------------------------------------------------------

    //get fsm event-----------------------------------------------------------------------
    m_event = _get_fsm_event(m_home,m_servo);
    //end get fsm event-------------------------------------------------------------------
    //search home
    switch (p_obj->seq.param.hm_mode) 
    {
        case 35:
            //store the encoder data
            if(0 == p_obj->cur.rsv.param.maskflag.bit.TENC)
            {
                m_home->var.hm_enc_mul = p_obj->cur.rsv.pos2_mul;
                //m_home->var.hm_enc_sig = p_obj->cur.rsv.pos2_org + p_obj->cur.rsv.pos3_org;
                p_obj->seq.home.var.hm_enc_sig = _enc_align(p_obj);
            }
            else 
            {
                m_home->var.hm_enc_mul = p_obj->cur.rsv.pos2_mul;
                m_home->var.hm_enc_sig = p_obj->cur.rsv.pos2_org;
            }

            m_home->var.home_acc_offset = p_obj->cur.rsv.acc_enc_fb2;
            m_home->var.home_finish = SERVO_TRUE;

        break;

        default:

        break;


    }


    //fsm dispatch
	m_home->fsm.fsm.func.dispatch(&m_home->fsm.fsm,m_event,m_servo);

	//current state task
	m_home->fsm.fsm.func.task(&m_home->fsm.fsm,m_servo);
	

    //set switch status
    m_home->var.pos_lim_sw_io_sts_lst = m_home->var.pos_lim_sw_io_sts;
    m_home->var.neg_lim_sw_io_sts_lst = m_home->var.neg_lim_sw_io_sts;
    m_home->var.home_sw_io_sts_lst    = m_home->var.home_sw_io_sts;
    
    

    //TODO:set position command
    *m_dpos = m_home->var.home_dpos_out;

    return rtn;

}


int16_t app_servo_home_reset(struct app_servo_home *m_home)
{

    int16_t rtn = SERVO_OK;

    //reset trajctory planning
    m_home->traj.func.var_reset(&m_home->traj);

    //reset fsm
    m_home->fsm.fsm.current_state = &m_home->fsm.idle_state;


    //var------------------------------------------------------------------------------

    m_home->var.home_search_cnt = 0;
    m_home->var.home_finish     = 0;
    m_home->var.index_flag      = 0;
    m_home->var.ready_flag      = 0;
    m_home->var.switch_flag     = 0;
    m_home->var.done_flag       = 0;
    m_home->var.get_index_flag  = 0;
    m_home->var.first_flag      = 0;


    m_home->var.home_acc_offset = 0;
    m_home->var.home_finish       = 0;
    m_home->var.home_sw_io_sts  = 0;
    m_home->var.neg_lim_sw_io_sts  = 0;
    m_home->var.pos_lim_sw_io_sts  = 0;
    m_home->var.home_sw_io_sts_lst = 0;
    m_home->var.neg_lim_sw_io_sts_lst = 0;
    m_home->var.pos_lim_sw_io_sts_lst = 0;

    m_home->var.home_dpos_out = 0;
    m_home->var.home_traj_vel         = 0;
    m_home->var.home_traj_acc         = 0;
    m_home->var.home_pos_acc_ref      = 0;
    m_home->var.home_pos_acc_ref_lst  = 0;
    m_home->var.home_index_pos_ref    = 0;


    m_home->var.home_pos_start_ref    = 0;
    m_home->var.home_pos_stop_ref     = 0;
    m_home->var.home_vel_start_ref    = 0;
    m_home->var.home_vel_stop_ref     = 0;
    m_home->var.home_vel_max_ref      = 0;
    m_home->var.home_acc_ref          = 0;
    m_home->var.home_dec_ref          = 0;


    return rtn;

}


