#include "app_servo_schedule.h"
#include "app_servo_user.h"
#include "inter_memory_list.h"
#include "sev_fram_operate.h"

/*-------------------------------[SERVO TASK SECTION]----------------------------------*/
int16_t servo_task_init(struct servo_task *m_task , int16_t m_axis)
{
	(void)m_axis;
//parameters-----------------------------------------------------------------------------
    if (SERVO_TRUE == SERVO_PARAMS_EX_MEM_EN)
    {
        //DONE:get parameters form spi flash
		sev_param_read16(OBJ_MEM_201C_01_ADDR, (uint16_t *)&m_task->param.maskflag.all,  m_axis);
		sev_param_read16(OBJ_MEM_201C_02_ADDR, (uint16_t *)&m_task->param.vol_mode,  m_axis);
		sev_param_read32(OBJ_MEM_201C_03_ADDR, (uint32_t *)&m_task->param.spd_stop_lim, m_axis);
		sev_param_read32(OBJ_MEM_201C_04_ADDR, (uint32_t *)&m_task->param.ccld_spd_ulim, m_axis);
		sev_param_read32(OBJ_MEM_201C_05_ADDR, (uint32_t *)&m_task->param.ccld_spd_llim, m_axis);
		sev_param_read32(OBJ_MEM_201C_06_ADDR, (uint32_t *)&m_task->param.rpc_interval, m_axis);
        sev_param_read16(OBJ_MEM_201C_07_ADDR, (uint16_t *)&m_task->param.uq_delta,  m_axis);


    }
    else
    {
        
        m_task->param.vol_mode      = VOL_UQ_FORCE_OUT;
        m_task->param.spd_stop_lim  = 167; //16777216/10000
        m_task->param.ccld_spd_ulim = 16777216;
        m_task->param.ccld_spd_llim = -16777216;

        m_task->param.uq_delta			  = 5;
        m_task->param.maskflag.all        = 0x0000;    //all open
		m_task->param.maskflag.bit.SPDLIM = 0;	//speed limitation
		m_task->param.maskflag.bit.UQRAMP = 0;

		//FIXME
		m_task->param.maskflag.bit.RPC    = 1;
		m_task->param.rpc_interval        = 1600;//100ms
		
    }
    
    
//variables------------------------------------------------------------------------------
    m_task->id_ref = 0;
    m_task->iq_ref = 0;
    m_task->iq_com = 0;
    
    m_task->pos_ref = 0;
    m_task->spd_ref = 0;

	m_task->jrate_ref = 0;

	m_task->pos_update = 0;		
    m_task->pos_ref = 0;      
	m_task->pos_ref_acc = 0;
	m_task->pos_ref_last = 0;
	
	m_task->trq_ff_traj = 0;
	m_task->vel_ff_traj = 0;	

	m_task->vel_ff_cal = 0;		
	m_task->trq_ff_cal = 0;		

	m_task->trq_ff = 0;			
	m_task->vel_ff = 0;
    		

	m_task->pos_stop_ref = 0;		
	m_task->vel_stop_ref = 0;		
	m_task->vmax_ref = 0;			
	m_task->acc_ref = 0;			
	m_task->dec_ref = 0;			

    m_task->pos_adj_ref = 0; 
    m_task->ua_ref = 0;
    m_task->ub_ref = 0;
    m_task->uc_ref = 0;

    m_task->ud_ref = 0;
    m_task->uq_ref = 0;
    m_task->uq_acc = 0;

    m_task->idle_cnt = 0;
	m_task->rpc_cnt  = 0;
	m_task->rpc_flag = false;
    m_task->clr_alarm = SERVO_FALSE;

	m_task->stop_flag = SERVO_FALSE;

//task function pointer setup--------------------------------------------------------------

    //idle task 0
    m_task->servo_task[0][SERVO_IDLE_TASK_ID]  = (fp_three_void_t)servo_app_idle_task_init;
    m_task->servo_task[1][SERVO_IDLE_TASK_ID]  = (fp_three_void_t)servo_app_idle_task_isr0;
    m_task->servo_task[2][SERVO_IDLE_TASK_ID]  = (fp_three_void_t)servo_app_idle_task_isr1;

    //adc adjust offset task 1
    m_task->servo_task[0][SERVO_AOA_TASK_ID]   = (fp_three_void_t)servo_app_aoa_task_init;
    m_task->servo_task[1][SERVO_AOA_TASK_ID]   = (fp_three_void_t)servo_app_aoa_task_isr0;
    m_task->servo_task[2][SERVO_AOA_TASK_ID]   = (fp_three_void_t)servo_app_idle_task_isr1;

    //Motor initial phase correction 2
    m_task->servo_task[0][SERVO_MIPA_TASK_ID]  = (fp_three_void_t)servo_app_mipa_task_init;
    m_task->servo_task[1][SERVO_MIPA_TASK_ID]  = (fp_three_void_t)servo_app_mipa_task_isr0;
    m_task->servo_task[2][SERVO_MIPA_TASK_ID]  = (fp_three_void_t)servo_app_idle_task_isr1;

    //Motor voltage open loop control 3
    m_task->servo_task[0][SERVO_VOLD_TASK_ID]  = (fp_three_void_t)servo_app_vold_task_init;
    m_task->servo_task[1][SERVO_VOLD_TASK_ID]  = (fp_three_void_t)servo_app_vold_task_isr0;
    m_task->servo_task[2][SERVO_VOLD_TASK_ID]  = (fp_three_void_t)servo_app_idle_task_isr1;

    //Motor current close loop control 4
    m_task->servo_task[0][SERVO_CCLD_TASK_ID]  = (fp_three_void_t)servo_app_ccld_task_init;
    m_task->servo_task[1][SERVO_CCLD_TASK_ID]  = (fp_three_void_t)servo_app_ccld_task_isr0;
    m_task->servo_task[2][SERVO_CCLD_TASK_ID]  = (fp_three_void_t)servo_app_ccld_task_isr1;

    //Motor velocity close loop control 5
    m_task->servo_task[0][SERVO_VCLD_TASK_ID]  = (fp_three_void_t)servo_app_vcld_task_init;
    m_task->servo_task[1][SERVO_VCLD_TASK_ID]  = (fp_three_void_t)servo_app_vcld_task_isr0;
    m_task->servo_task[2][SERVO_VCLD_TASK_ID]  = (fp_three_void_t)servo_app_vcld_task_isr1;

    //Motor position close loop control 6
    m_task->servo_task[0][SERVO_PCLD_TASK_ID]  = (fp_three_void_t)servo_app_pcld_task_init;
    m_task->servo_task[1][SERVO_PCLD_TASK_ID]  = (fp_three_void_t)servo_app_pcld_task_isr0;
    m_task->servo_task[2][SERVO_PCLD_TASK_ID]  = (fp_three_void_t)servo_app_pcld_task_isr1;
	
	//Motor stop mode control 7
    m_task->servo_task[0][SERVO_STOP_TASK_ID]  = (fp_three_void_t)servo_app_stop_task_init;
    m_task->servo_task[1][SERVO_STOP_TASK_ID]  = (fp_three_void_t)servo_app_stop_task_isr0;
    m_task->servo_task[2][SERVO_STOP_TASK_ID]  = (fp_three_void_t)servo_app_stop_task_isr1;
	
	//Motor system frequency indentify control 8
	m_task->servo_task[0][SERVO_IF_TASK_ID]   = (fp_three_void_t)servo_app_if_task_init;
    m_task->servo_task[1][SERVO_IF_TASK_ID]   = (fp_three_void_t)servo_app_if_task_isr0;
    m_task->servo_task[2][SERVO_IF_TASK_ID]   = (fp_three_void_t)servo_app_if_task_isr1;

	//Motor Jrate offline estimate 9
    m_task->servo_task[0][SERVO_JRAT_TASK_ID]  = (fp_three_void_t)servo_app_jrat_task_init;
    m_task->servo_task[1][SERVO_JRAT_TASK_ID]  = (fp_three_void_t)servo_app_jrat_task_isr0;
    m_task->servo_task[2][SERVO_JRAT_TASK_ID]  = (fp_three_void_t)servo_app_jrat_task_isr1;

	//Motor pressure close 10
    m_task->servo_task[0][SERVO_PREC_TASK_ID]  = (fp_three_void_t)servo_app_prec_task_init;
    m_task->servo_task[1][SERVO_PREC_TASK_ID]  = (fp_three_void_t)servo_app_prec_task_isr0;
    m_task->servo_task[2][SERVO_PREC_TASK_ID]  = (fp_three_void_t)servo_app_prec_task_isr1;

    //Motor user control max task id
    m_task->servo_task[0][SERVO_MAX_TASK_NUM]  = (fp_three_void_t)servo_app_user_task_init;
    m_task->servo_task[1][SERVO_MAX_TASK_NUM]  = (fp_three_void_t)servo_app_user_task_isr0;
    m_task->servo_task[2][SERVO_MAX_TASK_NUM]  = (fp_three_void_t)servo_app_user_task_isr1;

//functions------------------------------------------------------------------------------

    m_task->func.fp_servo_task_init = servo_task_init;
    m_task->func.fp_servo_task_var_init = servo_task_var_init;



    return SERVO_OK;
}


int16_t servo_task_var_init(struct servo_task *m_task)
{

//variables
    m_task->id_ref = 0;
    m_task->iq_ref = 0;
    m_task->iq_com = 0;
    
    m_task->pos_ref = 0;
    m_task->spd_ref = 0;

	m_task->jrate_ref = 0;

	//m_task->pos_update = 0;		
 //   m_task->pos_ref = 0;      
	//m_task->pos_ref_acc = 0;
	//m_task->pos_ref_last = 0;
	
	//ffd
	m_task->trq_ff_traj = 0;
	m_task->vel_ff_traj = 0;	

	m_task->vel_ff_cal = 0;		
	m_task->trq_ff_cal = 0;		

	m_task->trq_ff = 0;			
	m_task->vel_ff = 0;			

	//pcld for planning
	m_task->pos_stop_ref = 0;		
	m_task->vel_stop_ref = 0;		
	m_task->vmax_ref = 0;			
	m_task->acc_ref = 0;			
	m_task->dec_ref = 0;			

    m_task->pos_adj_ref = 0; 
    m_task->ua_ref = 0;
    m_task->ub_ref = 0;
    m_task->uc_ref = 0;

    m_task->ud_ref = 0;
    m_task->uq_ref = 0;
    m_task->uq_acc = 0;


	m_task->rpc_cnt  = 0;
	m_task->rpc_flag = false;

	m_task->stop_flag = SERVO_FALSE;


    return SERVO_OK;
}

/*----------------------------[SERVO IDLE TASK SECTION]--------------------------------*/
void servo_app_idle_task_init(servo_task_t *m_task , servo_object_t *m_obj,servo_state_machine_t *m_state)
{
	(void)m_task;
	(void)m_obj;
	(void)m_state;
    m_task->idle_cnt = 0;
}

void servo_app_idle_task_isr0(servo_task_t *m_task , servo_object_t *m_obj,servo_state_machine_t *m_state)
{
	(void)m_state;
    if( (m_obj->cur.alm.alarm == SERVO_TRUE) &&\
        (m_task->clr_alarm == SERVO_TRUE))
    {
        m_obj->cur.alm.func.fp_alarm_var_init(&m_obj->cur.alm,m_obj->cur.param.axis_num);
        m_task->clr_alarm = SERVO_FALSE;
    }

    m_task->idle_cnt++;
}

void servo_app_idle_task_isr1(servo_task_t *m_task , servo_object_t *m_obj,servo_state_machine_t *m_state)
{

	(void)m_task;
	(void)m_obj;
	(void)m_state;

}

/*--------------------------[SERVO ADC ADJUST TASK SECTION]----------------------------*/

void servo_app_aoa_task_init(servo_task_t *m_task , servo_object_t *m_obj,servo_state_machine_t *m_state)
{
	(void)m_task;
	(void)m_state;
 //   m_obj->cur.adc.curr_adj_flg = SERVO_FALSE;
 //   m_obj->cur.adc.vol_adj_flg  = SERVO_FALSE;
 //   m_obj->cur.adc.temp_adj_flg  = SERVO_FALSE;
	//m_obj->cur.adc.ana_adj_flg   = SERVO_FALSE;

	m_obj->cur.adc.func.fp_adc_measure_var_init(&m_obj->cur.adc);

}

void servo_app_aoa_task_isr0(servo_task_t *m_task , servo_object_t *m_obj,servo_state_machine_t *m_state)
{	
	(void)m_task;
	(void)m_state;
    //current adc 

    //PWM ready
    if((m_obj->cur.drv.pwm_ready != SERVO_TRUE) || (m_state->fsm.current_state != &m_state->operation_state))
    {
        return;
    }
    
    if(SERVO_FALSE == m_obj->cur.adc.curr_adj_flg &&\
		SERVO_TRUE == m_obj->cur.adc.adc_adj_start)
    {
        m_obj->cur.adc.func.fp_curadc_adjust(&m_obj->cur.adc,m_obj->cur.param.axis_num);
    }

	if(SERVO_FALSE == m_obj->cur.adc.ana_adj_flg &&\
		SERVO_TRUE == m_obj->cur.adc.adc_adj_start)
    {
        m_obj->cur.adc.func.fp_anaadc_adjust(&m_obj->cur.adc,m_obj->cur.param.axis_num);
    }
    ////voltage bus adc 
    //if(SERVO_FALSE == m_obj->cur.adc.vol_adj_flg)
    //{
    //   m_obj->cur.adc.func.fp_voladc_adjust(&m_obj->cur.adc,m_obj->cur.param.axis_num);
    //}

    ////temperature
    //if(SERVO_FALSE == m_obj->cur.adc.temp_adj_flg)
    //{
    //   m_obj->cur.adc.func.fp_tempadc_adjust(&m_obj->cur.adc,m_obj->cur.param.axis_num);
    //}

    //pressure
    if(SERVO_FALSE == m_obj->cur.adc.pre_adj_flg &&\
        SERVO_TRUE == m_obj->cur.adc.adc_adj_start)
    {

        m_obj->cur.adc.func.fp_preadc_adjust(&m_obj->cur.adc,m_obj->cur.param.axis_num);
    }

    m_obj->cur.adc.adc_adj_flg = m_obj->cur.adc.pre_adj_flg &\
                                 m_obj->cur.adc.ana_adj_flg &\
                                 m_obj->cur.adc.curr_adj_flg;

}

/*--------------------------[MOTOR INITIALIZE PHASE ADJUST]----------------------------*/

void servo_app_mipa_task_init(servo_task_t *m_task , servo_object_t *m_obj,servo_state_machine_t *m_state)
{
	(void)m_task;
	(void)m_state;
    //flux adjust
    //m_obj->fpj.func.fp_flux_pos_adjust_init(&m_obj->fpj,m_obj,m_obj->cur.param.axis_num);
    m_obj->fpj.func.fp_flux_pos_adjust_var_init(&m_obj->fpj,m_obj);
    //current object
    m_obj->cur.func.fp_curctrl_object_reset(&m_obj->cur);

}

void servo_app_mipa_task_isr0(servo_task_t *m_task , servo_object_t *m_obj,servo_state_machine_t *m_state)
{
	(void)m_state;
    m_obj->fpj.func.fp_flux_pos_adjust(&m_obj->fpj,&m_task->pos_adj_ref,m_obj);

}

/*----------------------------[MOTOR VOLTAGE OPEN LOOP]--------------------------------*/
void servo_app_vold_task_init(servo_task_t *m_task , servo_object_t *m_obj,servo_state_machine_t *m_state)
{
	(void)m_state;
    //reset current loop
    m_obj->cur.func.fp_curctrl_object_reset(&m_obj->cur);
	m_task->param.maskflag.bit.UQRAMP = SERVO_FALSE;

	//default uq output
	m_task->param.vol_mode      = VOL_UQ_FORCE_OUT;

}


void servo_app_vold_task_isr0(servo_task_t *m_task , servo_object_t *m_obj,servo_state_machine_t *m_state)
{
	(void)m_state;
    int16_t ia,ib,ic;
    int16_t id,iq;
    int16_t ua,ub,uc;
    int32_t uq_tmp;
    int16_t ud,uq;

    //get current feedback of motor
    m_obj->cur.adc.func.fp_curadc_feedback(&m_obj->cur.adc,&ia,&ib,&ic);
    m_obj->cur.dqtr.func.fp_uvw_trans_dq(&m_obj->cur.dqtr,&m_obj->cur.rsv.elec_pos,&ia,&ib,&ic,&id,&iq);

    m_obj->cur.ctrl.id_fed = id;
    m_obj->cur.ctrl.iq_fed = iq; 

    //control voltage
    if(VOL_UABC_FORCE_OUT == m_task->param.vol_mode)
    {

        ua = m_task->ua_ref;
        ub = m_task->ub_ref;
        uc = m_task->uc_ref;
		
		//m_obj->cur.rsv.elec_pos = 0;
        m_obj->cur.dqtr.func.fp_uvw_trans_dq(&m_obj->cur.dqtr,&m_obj->cur.rsv.elec_pos,&ua,&ub,&uc,&ud,&uq);

    }
    else
    {

        if(SERVO_FALSE == m_task->param.maskflag.bit.UQRAMP)
        {
            uq_tmp = (int32_t)m_task->uq_ref << 10;
            m_task->uq_acc = std_ramp_filter(uq_tmp,m_task->uq_acc,m_task->param.uq_delta);

            uq = m_task->uq_acc >> 10;
        }
        else
        {
            uq = m_task->uq_ref;
        }

        ud = m_task->ud_ref;
    }


    //svpwm
    m_obj->cur.svpwm.func.fp_svpwm(&m_obj->cur.svpwm,&m_obj->cur.dqtr,&m_obj->cur.adc.vdc,&ud,&uq);

    //set duty
    m_obj->cur.drv.func.fp_drv_pwm_set_duty(&m_obj->cur.drv,\
                                            &m_obj->cur.svpwm.ta,\
                                            &m_obj->cur.svpwm.tb,\
                                            &m_obj->cur.svpwm.tc,\
                                            m_obj->cur.param.axis_num);

}

/*------------------------[MOTOR CURRENT CLOSE LOOP CONTROL]---------------------------*/
void servo_app_ccld_task_init(servo_task_t *m_task , servo_object_t *m_obj,servo_state_machine_t *m_state)
{
	(void)m_task;
	(void)m_state;
	//m_task->id_ref = 0;
	//m_task->iq_ref = 0;
    m_obj->cur.func.fp_curctrl_object_reset(&m_obj->cur);
    m_obj->vel.func.fp_velctrl_object_reset(&m_obj->vel);

	//open the voltage compensate
	//m_obj->cur.param.maskflag.bit.DVCP = 0;
	//m_obj->cur.dcop.param.mask_flag.bit.EQU_SEL = 0;
	//m_obj->cur.dcop.param.mask_flag.bit.CUR_SEL = 1;	//command
	
}

void servo_app_ccld_task_isr0(servo_task_t *m_task , servo_object_t *m_obj,servo_state_machine_t *m_state)
{
	(void)m_state;
    int16_t iqr;
    int32_t ltmp;

    //get the command
    ltmp = (m_obj->seq.param.cmd_dir == APP_CMD_POS_DIR) ? m_task->iq_ref : (-m_task->iq_ref);

    if(0 == m_task->param.maskflag.bit.SPDLIM)
    {
        
        if(ltmp >= 0)
        {
            ltmp = ltmp - m_task->iq_com;
        }
        else 
        {
            ltmp = ltmp + m_task->iq_com;
        }

        iqr  = QSATLMT(ltmp,15000,-15000);
    }
    else
    {
        iqr = ltmp;
    }

    m_obj->cur.func.fp_curctrl_object(&m_obj->cur,&m_task->id_ref,&iqr);

}

void servo_app_ccld_task_isr1(servo_task_t *m_task , servo_object_t *m_obj,servo_state_machine_t *m_state)
{
	(void)m_state;

    int32_t ltmp;
    int32_t trqp;
    int32_t iqr_tmp;

    trqp = 0;

    //speed limited
    if(0 == m_task->param.maskflag.bit.SPDLIM)
    {
        if(m_obj->cur.rsv.mot_spd >= 0)
        {
            ltmp = m_task->param.ccld_spd_ulim;
        }
        else
        {
            ltmp = m_task->param.ccld_spd_llim;
        }
		
		//motor speed too fast
		if(QABS(ltmp) < QABS(m_obj->cur.rsv.mot_spd))
		{
	        m_obj->vel.ctrl.func.fp_vel_close_loop(&m_obj->vel.ctrl,&ltmp,&m_obj->cur.rsv.mot_spd,\
	                                                &trqp,&iqr_tmp);
		}
		else 
		{
			iqr_tmp = 0;
		}
        
        iqr_tmp = (int64_t)(((int64_t)iqr_tmp * (int64_t)15000) >> 24);

        m_task->iq_com = QABS(QSATLMT(iqr_tmp,15000,-15000));

    }
    else
    {
        m_task->iq_com = 0;
    }
    
}

/*------------------------[MOTOR VELOCITY CLOSE LOOP CONTROL]--------------------------*/
void servo_app_vcld_task_init(servo_task_t *m_task , servo_object_t *m_obj,servo_state_machine_t *m_state)
{
	(void)m_state;

    m_obj->cur.func.fp_curctrl_object_reset(&m_obj->cur);
    m_obj->vel.func.fp_velctrl_object_reset(&m_obj->vel);
    
    //speed ramp
    m_obj->vel.vfil.param.maskflag.bit.RAMP = 0;

	//open the voltage compensate
	//m_obj->cur.param.maskflag.bit.DVCP = 1;
	//m_obj->cur.dcop.param.mask_flag.bit.EQU_SEL = 1;
	//m_obj->cur.dcop.param.mask_flag.bit.CUR_SEL = 1;	//command
	
	m_task->spd_ref = 0;
    m_task->iq_ref  = 0;

}


void servo_app_vcld_task_isr0(servo_task_t *m_task , servo_object_t *m_obj,servo_state_machine_t *m_state)
{
	(void)m_state;
	//current loop
    m_obj->cur.func.fp_curctrl_object(&m_obj->cur,&m_task->id_ref,&m_task->iq_ref);

}


void servo_app_vcld_task_isr1(servo_task_t *m_task , servo_object_t *m_obj,servo_state_machine_t *m_state)
{
	
	(void)m_state;

    int32_t trqp;
    int32_t iq_ref,iq_fo;
    int32_t spd_fil , spd_fb;
    int32_t trq_cmp;
    trqp = 0;

    //m_task->spd_ref = (m_obj->seq.param.cmd_dir == APP_CMD_POS_DIR) ? m_task->spd_ref : (-m_task->spd_ref);

	//Just ramp
    m_obj->vel.vfil.func.fp_velref_filter(&m_obj->vel.vfil,&m_task->spd_ref,&spd_fil);

    spd_fil = (m_obj->seq.param.cmd_dir == APP_CMD_POS_DIR) ? spd_fil : (-spd_fil);

	//Get motor speed
    m_obj->cur.rsv.func.fp_enc_mechspd_feedback(&m_obj->cur.rsv,&spd_fb);

	//mode switch
	m_obj->vel.sw.func.fp_mode_switch(&m_obj->vel.sw,&m_obj->vel.ctrl.tqr,NULL,NULL,NULL);
	m_obj->vel.ctrl.sw_flag = m_obj->vel.sw.flag;

    //DONE:vel observer
    m_obj->vel.vob.func.fp_vob_calculate(&m_obj->vel.vob,&m_obj->cur.rsv.dif_spd,&m_task->trq_acc);
    if(0 == m_obj->cur.param.maskflag.bit.VOBS)
    {
        spd_fb = m_obj->vel.vob.spd_obs;
    }
    else 
    {
        spd_fb = spd_fb;
    }
    
    //TODO:vibration observer
    m_obj->vel.avob.func.fp_avib_calculate(&m_obj->vel.avob,&spd_fb,&m_task->trq_acc);
    if(0 == m_obj->cur.param.maskflag.bit.AVIB)
    {
        spd_fb = spd_fb - m_obj->vel.avob.spd_cmp;
    }
    else 
    {
        spd_fb = spd_fb;
    }

	//speed close
    m_obj->vel.ctrl.func.fp_vel_close_loop(&m_obj->vel.ctrl,&spd_fil,&spd_fb,&trqp,&iq_ref);

	//DONE:dis observer
    m_obj->vel.dob.func.fp_dob_calculate(&m_obj->vel.dob,&spd_fb,&iq_ref);
    if(0 == m_obj->cur.param.maskflag.bit.DOBS)
    {
        trq_cmp = m_obj->vel.dob.dtrq_cmp;
    }
    else 
    {
        trq_cmp = 0;
    }

    //disturbe compensation
    iq_ref = iq_ref - trq_cmp;
    m_task->trq_acc = iq_ref;

	//calculate torque
    iq_ref = (int32_t)(((int64_t)iq_ref * (int64_t)15000) >> 24);
   

	//torque reference filter
    m_obj->vel.tfil.func.fp_trqref_filter(&m_obj->vel.tfil,&iq_ref,&iq_fo);

    m_task->iq_ref = QSATLMT(iq_fo,15000,-15000);
	m_task->id_ref = 0;

}

/*------------------------[MOTOR POSITION CLOSE LOOP CONTROL]--------------------------*/
void servo_app_pcld_task_init(servo_task_t *m_task , servo_object_t *m_obj,servo_state_machine_t *m_state)
{
	(void)m_state;

	m_obj->cur.func.fp_curctrl_object_reset(&m_obj->cur);
    m_obj->vel.func.fp_velctrl_object_reset(&m_obj->vel);
	m_obj->pos.func.fp_posctrl_object_reset(&m_obj->pos,m_obj);

	m_obj->pos.traj.param.mode = TRAJ_MODE_DOUBLES;		//double s
	m_obj->pos.traj.param.unit = 0x00;					//cmmand pulse
	m_task->param.maskflag.bit.FFSRC = 0;				//source from calculate
	m_obj->vel.vfil.param.maskflag.bit.RAMP = 1;		//close ramp
	m_obj->vel.vfil.param.maskflag.bit.FILTER = 0;		//open filter

	m_task->pos_ref_last = 0;
	m_task->pos_ref_acc  = 0;

}


void servo_app_pcld_task_isr0(servo_task_t *m_task , servo_object_t *m_obj,servo_state_machine_t *m_state)
{
	(void)m_state;

    //run into current close loop
    m_obj->cur.func.fp_curctrl_object(&m_obj->cur,&m_task->id_ref,&m_task->iq_ref);

}



void servo_app_pcld_task_isr1(servo_task_t *m_task , servo_object_t *m_obj,servo_state_machine_t *m_state)
{
	(void)m_state;

 //   int32_t pos_ref = 0;
	//int32_t pos_fil = 0;
	//int32_t pos_maf = 0;
	//int32_t pos_x   = 0;
	//int32_t pos_ffd = 0;
	int32_t pos_fb  = 0;
	//int32_t spd_ref = 0;
	//int32_t spd_fil = 0;
	//int32_t spd_refx= 0;
	int32_t spd_fb  = 0;
	int32_t iq_ref  = 0;
	//int32_t iq_fo   = 0;
 //   int32_t trq_cmp = 0;
    int32_t cmd_pos = 0, cmd_vel = 0; 



	//Position reciprocating motion
	if(m_task->param.maskflag.bit.RPC == 0)
	{
		if((m_obj->pos.traj.var.finish == true) && (m_task->pos_update == SERVO_FALSE))
		{
			m_task->rpc_cnt++;
			if(m_task->rpc_cnt >= m_task->param.rpc_interval)
			{
				//DONE:set new point
				m_task->rpc_cnt = 0;
				m_task->pos_update = true;
				m_task->rpc_flag   = true;
			}
		}
		else 
		{
			m_task->rpc_cnt = 0;
			m_task->rpc_flag = false;
		}
	}

    //get the servo driver control
	if(m_task->pos_update)
	{
		//int32_t ---> float
		double pos_stop_ref = 0;
		if(m_task->rpc_flag)
		{
			pos_stop_ref	= m_obj->pos.traj.var.pos_start;
			m_task->rpc_flag = false;
		}
		else 
		{
			pos_stop_ref	= (double)((double)m_task->pos_stop_ref * 1.0f);
		}
        
        //cmd rev

					
		double vel_stop_ref	= (double)((double)m_task->vel_stop_ref * 1.0f);
		double vmax_ref		= (double)((double)m_task->vmax_ref     * 1.0f);
		double acc_ref		= (double)((double)m_task->acc_ref      * 1.0f);
		double dec_ref		= (double)((double)m_task->dec_ref      * 1.0f);

		m_obj->pos.traj.var.pos_start = (double)m_task->pos_ref_acc * 1.0f;//m_obj->pos.traj.var.pos_curr;
		m_obj->pos.traj.var.vel_start = (double)m_obj->seq.var.spd_act * 1.0f;//m_obj->pos.traj.var.vel_curr;
		//planning
		m_obj->pos.traj.func.var_reset(&m_obj->pos.traj);
		m_obj->pos.traj.func.plan(&m_obj->pos.traj,&m_obj->pos.traj.var.pos_start,&pos_stop_ref,\
													&m_obj->pos.traj.var.vel_start,&vel_stop_ref,\
													&vmax_ref,&acc_ref,&dec_ref);
		m_task->pos_update = SERVO_FALSE;
	}



	m_obj->pos.ctrl.func.fp_pos_delta_feedback(&m_obj->pos.ctrl, m_obj, &pos_fb);

	if(m_obj->pos.traj.var.finish == SERVO_FALSE) 
	{
		m_obj->pos.traj.func.calculate(&m_obj->pos.traj, &m_task->pos_ref_acc, &m_task->vel_ff_traj, &m_task->trq_ff_traj);
	}

	m_task->pos_ref      = m_task->pos_ref_acc - m_task->pos_ref_last;
	m_task->pos_ref_last = m_task->pos_ref_acc;

    m_task->pos_ref = (m_obj->seq.param.cmd_dir == APP_CMD_POS_DIR) ? m_task->pos_ref : (-m_task->pos_ref);

	m_obj->pos.egear_ex.func.fp_pcmd_egear(&m_obj->pos.egear_ex, &m_task->pos_ref, &cmd_pos);
	m_obj->pos.filter.func.fp_posref_filter(&m_obj->pos.filter, &cmd_pos, &cmd_pos);
	m_obj->pos.filter.func.fp_posref_smooth(&m_obj->pos.filter, &cmd_pos, &cmd_pos);


	if(0 == m_obj->pos.param.mask.bit.MFC) 
	{
		m_obj->pos.mfc.func.fp_model_control(&m_obj->pos.mfc, &m_obj->pos, cmd_pos);
		cmd_pos = m_obj->pos.mfc.Pffcmd;

		m_task->vel_ff = m_obj->pos.mfc.Vffcmd;
		m_task->trq_ff = m_obj->pos.mfc.Tffcmd;
	} 
	else 
	{

		m_obj->pos.ffd.param.mask.bit.VCMD = 0;
		m_obj->pos.ffd.func.fp_ffd_ctrl(&m_obj->pos.ffd, &cmd_pos, NULL, &m_task->vel_ff_cal, &m_task->trq_ff_cal);
		m_task->vel_ff = m_task->vel_ff_cal;
		m_task->trq_ff = m_task->trq_ff_cal;
	}


	if(1 == m_task->param.maskflag.bit.FFSRC) 
	{
		m_task->vel_ff = m_task->vel_ff_traj;
		m_task->trq_ff = m_task->trq_ff_traj;
	}


	m_obj->pos.ctrl.func.fp_pos_close_loop(&m_obj->pos.ctrl, &cmd_pos, &pos_fb, &m_task->vel_ff, &cmd_vel);


	//cmd_vel += m_task->vel_ff;

	if(0 == m_obj->pos.param.mask.bit.FULL_CLOSE) 
	{
		m_obj->pos.egear_in.func.fp_vcmd_egear(&m_obj->pos.egear_in, &cmd_vel, &cmd_vel);
	}

	m_obj->vel.vfil.func.fp_velref_filter(&m_obj->vel.vfil, &cmd_vel, &cmd_vel);


	m_obj->cur.rsv.func.fp_enc_mechspd_feedback(&m_obj->cur.rsv, &spd_fb);

	m_obj->vel.sw.func.fp_mode_switch(&m_obj->vel.sw, &m_obj->vel.ctrl.tqr, &cmd_vel, &cmd_pos, NULL);
	m_obj->vel.ctrl.sw_flag = m_obj->vel.sw.flag;

	m_obj->vel.vob.func.fp_vob_calculate(&m_obj->vel.vob, &m_obj->cur.rsv.dif_spd, &m_task->trq_acc);
	if(0 == m_obj->cur.param.maskflag.bit.VOBS) 
	{
		spd_fb = m_obj->vel.vob.spd_obs;
	}

	m_obj->vel.avob.func.fp_avib_calculate(&m_obj->vel.avob, &spd_fb, &m_task->trq_acc);
	if(0 == m_obj->cur.param.maskflag.bit.AVIB) 
	{
		spd_fb -= m_obj->vel.avob.spd_cmp;
	}

	m_obj->vel.ctrl.func.fp_vel_close_loop(&m_obj->vel.ctrl, &cmd_vel, &spd_fb, &m_task->trq_ff, &iq_ref);

	m_obj->vel.dob.func.fp_dob_calculate(&m_obj->vel.dob, &spd_fb, &iq_ref);
	if(0 == m_obj->cur.param.maskflag.bit.DOBS) 
	{
		iq_ref -= m_obj->vel.dob.dtrq_cmp;
	}

	m_task->trq_acc = iq_ref;


	iq_ref = (int32_t)(((int64_t)iq_ref * 15000LL) >> 24);
	m_obj->vel.tfil.func.fp_trqref_filter(&m_obj->vel.tfil, &iq_ref, &iq_ref);

	m_task->iq_ref = QSATLMT(iq_ref, 15000, -15000);
	m_task->id_ref = 0;

}





/*---------------------------[SERVO QUICK STOP MODE TASK]------------------------------*/

void servo_app_stop_task_init(servo_task_t *m_task , servo_object_t *m_obj,servo_state_machine_t *m_state)
{
	(void)m_state;

	m_obj->vel.vfil.ramp_out = m_obj->cur.rsv.mot_spd;	//Set initial condition
	m_obj->vel.vfil.param.maskflag.bit.RAMP   = 1;		//close ramp
	m_obj->vel.vfil.param.maskflag.bit.FILTER = 0;		//open filter

	//sequence quick stop Set initial condition
	m_obj->seq.param.v_slope.out = std_mulgain30(m_obj->cur.rsv.mot_spd,m_obj->seq.param.kpu_to_vcmd);
	m_obj->seq.param.i_slope.out = m_obj->seq.var.cur_act;
	
	//current reference
	m_task->id_ref = 0;
	m_task->iq_ref = 0;
}


void servo_app_stop_task_isr0(servo_task_t *m_task , servo_object_t *m_obj,servo_state_machine_t *m_state)
{
	(void)m_state;


    switch (m_task->task_id_lst) 
    {

        //quick stop for debug mode
        case SERVO_APP_USER:
        case SERVO_APP_VCLD:
        case SERVO_APP_PCLD:
        case SERVO_APP_CCLD:
        case SERVO_APP_IF:
            m_obj->cur.func.fp_curctrl_object(&m_obj->cur,&m_task->id_ref,&m_task->iq_ref);
        default:
        break;
    }

}


void servo_app_stop_task_isr1(servo_task_t *m_task , servo_object_t *m_obj,servo_state_machine_t *m_state)
{
	//(void)m_state;

	int32_t vel_cmd = 0;
	int32_t pos_ffd = 0;
	int32_t spd_fb  = 0;
	int32_t spd_fil = 0;
	int32_t iq_ref  = 0;
	int32_t iq_fo   = 0;
	//switch last task id
	if(m_task->task_id_lst == SERVO_APP_USER)
	{
		//quick stop for user mode
		m_obj->seq.func.fp_seqstop_isr(&m_obj->seq,m_obj,m_task,m_state);

		//task control
		switch (m_obj->seq.param.ctrl_mode) 
		{
			case SERVO_CTRL_POS:
			case SERVO_CTRL_SPD:
				
				vel_cmd = (m_obj->seq.param.cmd_dir == APP_CMD_POS_DIR) ? m_obj->seq.var.spd_cmd : (-m_obj->seq.var.spd_cmd);
				
				m_obj->vel.vfil.func.fp_velref_filter(&m_obj->vel.vfil,&vel_cmd,&spd_fil);

				//vcmd from vref
				m_obj->pos.ffd.param.mask.bit.VCMD = 1;
				m_obj->pos.ffd.func.fp_ffd_ctrl(&m_obj->pos.ffd,&pos_ffd,&spd_fil,\
												&m_task->vel_ff_cal,&m_task->trq_ff_cal);
	
				//switch ffd souce
				m_task->vel_ff = m_task->vel_ff_cal;
				m_task->trq_ff = m_task->trq_ff_cal;

				//Get motor speed feedback
			    m_obj->cur.rsv.func.fp_enc_mechspd_feedback(&m_obj->cur.rsv,&spd_fb);

				//mode switch for speed close control ki switch
				m_obj->vel.sw.param.mode_sel = MODE_SW_TRQREF;
				m_obj->vel.sw.func.fp_mode_switch(&m_obj->vel.sw,&m_obj->vel.ctrl.tqr,&spd_fil,NULL,NULL);
				m_obj->vel.ctrl.sw_flag = m_obj->vel.sw.flag;
	
				//speed close
			    m_obj->vel.ctrl.func.fp_vel_close_loop(&m_obj->vel.ctrl,&spd_fil,&spd_fb,&m_task->trq_ff,&iq_ref);
	
				//calculate torque to current
			    iq_ref = (int32_t)(((int64_t)iq_ref * (int64_t)15000) >> 24);
	
				//current reference filter
			    m_obj->vel.tfil.func.fp_trqref_filter(&m_obj->vel.tfil,&iq_ref,&iq_fo);
	
				//current limitation 
			    m_task->iq_ref = QSATLMT(iq_fo,15000,-15000);
				m_task->id_ref = 0;	

			break;

			case SERVO_CTRL_TRQ:
				
				//get command from seq quick stop
                m_task->iq_ref = (m_obj->seq.param.cmd_dir == APP_CMD_POS_DIR) ? m_obj->seq.var.iq_cmd : (-m_obj->seq.var.iq_cmd);
				//m_task->iq_ref = m_obj->seq.var.iq_cmd;
				m_task->id_ref = 0;
			break;

			default:
				m_task->iq_ref = 0;
				m_task->id_ref = 0;

			break;
		
		}
	}
	else 
	{
		switch (m_task->task_id_lst) 
		{

			//quick stop for debug mode
			case SERVO_APP_VCLD:
			case SERVO_APP_PCLD:

				vel_cmd = 0;
				//vcmd from vref
				m_obj->pos.ffd.param.mask.bit.VCMD = 1;

				//velocity filter
				m_obj->vel.vfil.param.maskflag.bit.RAMP   = 0;		//open ramp
				m_obj->vel.vfil.func.fp_velref_filter(&m_obj->vel.vfil,&vel_cmd,&spd_fil);

				m_obj->pos.ffd.func.fp_ffd_ctrl(&m_obj->pos.ffd,&pos_ffd,&spd_fil,\
												&m_task->vel_ff_cal,&m_task->trq_ff_cal);
	
				//switch ffd souce
				m_task->vel_ff = m_task->vel_ff_cal;
				m_task->trq_ff = m_task->trq_ff_cal;

				//Get motor speed feedback
			    m_obj->cur.rsv.func.fp_enc_mechspd_feedback(&m_obj->cur.rsv,&spd_fb);

				//mode switch for speed close control ki switch
				m_obj->vel.sw.param.mode_sel = MODE_SW_TRQREF;
				m_obj->vel.sw.func.fp_mode_switch(&m_obj->vel.sw,&m_obj->vel.ctrl.tqr,&spd_fil,NULL,NULL);
				m_obj->vel.ctrl.sw_flag = m_obj->vel.sw.flag;
	
				//speed close
			    m_obj->vel.ctrl.func.fp_vel_close_loop(&m_obj->vel.ctrl,&spd_fil,&spd_fb,&m_task->trq_ff,&iq_ref);
	
				//calculate torque to current
			    iq_ref = (int32_t)(((int64_t)iq_ref * (int64_t)15000) >> 24);
	
				//current reference filter
			    m_obj->vel.tfil.func.fp_trqref_filter(&m_obj->vel.tfil,&iq_ref,&iq_fo);
	
				//current limitation 
			    m_task->iq_ref = QSATLMT(iq_fo,15000,-15000);
				m_task->id_ref = 0;
		

			break;
			
			case SERVO_APP_CCLD:
				m_task->id_ref = 0;
				m_task->iq_ref = 0;
			break;

            case SERVO_APP_IF:
                m_obj->ift.ramp_tar = 0;
                m_obj->ift.func.fp_if_control(&m_obj->ift);
            break;

			default:
			break;
		}

		//Speed stop judgment
		if(QABS(m_obj->cur.rsv.mot_spd) <= m_task->param.spd_stop_lim)
		{

			m_task->stop_flag = SERVO_TRUE;

		}
	
	}


}




/*------------------------[SERVO IF CONTROL MODE TASK]-------------------------*/
void servo_app_if_task_init(servo_task_t *m_task , servo_object_t *m_obj,servo_state_machine_t *m_state)
{

	(void)m_state;
    m_obj->cur.func.fp_curctrl_object_reset(&m_obj->cur);
    m_obj->ift.func.fp_if_control_reset(&m_obj->ift);

	//open the voltage compensate
	m_obj->cur.param.maskflag.bit.DVCP = 1;
	m_obj->cur.dcop.param.mask_flag.bit.EQU_SEL = 0;
	m_obj->cur.dcop.param.mask_flag.bit.CUR_SEL = 1;	//command

    m_task->iq_ref    = 0;
}


void servo_app_if_task_isr0(servo_task_t *m_task , servo_object_t *m_obj,servo_state_machine_t *m_state)
{
	(void)m_state;

	//current control
    m_obj->cur.rsv.elec_pos = m_obj->ift.ele_pos;
    m_obj->cur.func.fp_curctrl_object(&m_obj->cur,&m_task->id_ref,&m_task->iq_ref);

}

void servo_app_if_task_isr1(servo_task_t *m_task , servo_object_t *m_obj,servo_state_machine_t *m_state)
{

	(void)m_task;
	//(void)m_obj;
	(void)m_state;
    m_obj->ift.func.fp_if_control(&m_obj->ift);
    m_task->id_ref = m_obj->ift.id_out;
    m_task->iq_ref = m_obj->ift.iq_out;

}


/*------------------------[JART OFFLINE ESTIMATE MODE TASK]--------------------------*/

void servo_app_jrat_task_init(servo_task_t *m_task , servo_object_t *m_obj,servo_state_machine_t *m_state)
{
	(void)m_state;

    m_obj->cur.func.fp_curctrl_object_reset(&m_obj->cur);
    m_obj->vel.func.fp_velctrl_object_reset(&m_obj->vel);
	m_obj->jrat.func.fp_jrate_var_reset(&m_obj->jrat);

	//open the voltage compensate
	//m_obj->cur.param.maskflag.bit.DVCP = 0;
	//m_obj->cur.dcop.param.mask_flag.bit.EQU_SEL = 0;
	//m_obj->cur.dcop.param.mask_flag.bit.CUR_SEL = 1;	//command
	
	//jrate
	m_obj->jrat.jrate_start = JRATE_INITIAL;

	m_task->jrate_ref = 0;
    m_task->iq_ref    = 0;


}

void servo_app_jrat_task_isr0(servo_task_t *m_task , servo_object_t *m_obj,servo_state_machine_t *m_state)
{
	(void)m_state;

	//current control
    m_obj->cur.func.fp_curctrl_object(&m_obj->cur,&m_task->id_ref,&m_task->iq_ref);

}

void servo_app_jrat_task_isr1(servo_task_t *m_task , servo_object_t *m_obj,servo_state_machine_t *m_state)
{
	(void)m_state;

    int32_t iq_ref;

	//jrate offline
	m_obj->jrat.func.fp_jrate_offline_cal(&m_obj->jrat,m_task,m_obj,&iq_ref);

	//calculate torque
    iq_ref = (int32_t)(((int64_t)iq_ref * (int64_t)15000) >> 24);

	//no filter torque reference filter
    m_task->iq_ref = QSATLMT(iq_ref,15000,-15000);
	m_task->id_ref = 0;

}


void servo_app_prec_task_init(servo_task_t *m_task , servo_object_t *m_obj ,servo_state_machine_t *m_state)
{
    (void)m_state;
    m_obj->cur.func.fp_curctrl_object_reset(&m_obj->cur);
    m_obj->vel.func.fp_velctrl_object_reset(&m_obj->vel);
    m_obj->pre.func.fp_pre_loop_var_reset(&m_obj->pre);
    m_obj->pos.func.fp_posctrl_object_reset(&m_obj->pos,m_obj);

	m_obj->pos.traj.param.mode = TRAJ_MODE_DOUBLES;		//double s
	m_obj->pos.traj.param.unit = 0x00;					//cmmand pulse
	m_task->param.maskflag.bit.FFSRC = 0;				//source from calculate
	m_obj->vel.vfil.param.maskflag.bit.RAMP = 1;		//close ramp
	m_obj->vel.vfil.param.maskflag.bit.FILTER = 0;		//open filter

	m_task->pos_ref_last = 0;
	m_task->pos_ref_acc  = 0;

    m_task->pre_ref = 0;
}

void servo_app_prec_task_isr0(servo_task_t *m_task , servo_object_t *m_obj ,servo_state_machine_t *m_state)
{

    (void)m_state;

	//current control
    m_obj->cur.func.fp_curctrl_object(&m_obj->cur,&m_task->id_ref,&m_task->iq_ref);

}
void servo_app_prec_task_isr1(servo_task_t *m_task , servo_object_t *m_obj ,servo_state_machine_t *m_state)
{

	(void)m_state;

    int32_t iq_ref,iq_fo;
    int32_t spd_ref = 0;
    int32_t spd_fil = 0;
    int32_t spd_fb  = 0;
    int32_t spd_refx= 0;
    int32_t vel_cmd = 0;
    int32_t spd_add = 0;
    int32_t pre_fb  = 0;
    int32_t trq_cmp = 0;
    int32_t pos_ffd = 0;
	//int32_t pos_cmd = 0;
	int32_t pos_fil = 0;
	int32_t pos_maf = 0;
	int32_t pos_x   = 0;
	int32_t pos_fb  = 0;
    int32_t pos_ref = 0;

    //POS
    //get delta position reference
	if(m_task->param.maskflag.bit.RPC == 0)
	{
		if((m_obj->pos.traj.var.finish == true) && (m_task->pos_update == SERVO_FALSE))
		{
			m_task->rpc_cnt++;
			if(m_task->rpc_cnt >= m_task->param.rpc_interval)
			{
				//DONE:set new point
				m_task->rpc_cnt = 0;
				m_task->pos_update = true;
				m_task->rpc_flag   = true;
			}
		}
		else 
		{
			m_task->rpc_cnt = 0;
			m_task->rpc_flag = false;
		}
	}

    //get the servo driver control
	if(m_task->pos_update)
	{
		//int32_t ---> float
		double pos_stop_ref = 0;
		if(m_task->rpc_flag)
		{
			pos_stop_ref	= m_obj->pos.traj.var.pos_start;
			m_task->rpc_flag = false;
		}
		else 
		{
			pos_stop_ref	= (double)((double)m_task->pos_stop_ref * 1.0f);
		}
					
		double vel_stop_ref	= (double)((double)m_task->vel_stop_ref * 1.0f);
		double vmax_ref		= (double)((double)m_task->vmax_ref     * 1.0f);
		double acc_ref		= (double)((double)m_task->acc_ref      * 1.0f);
		double dec_ref		= (double)((double)m_task->dec_ref      * 1.0f);

		m_obj->pos.traj.var.pos_start = (double)m_task->pos_ref_acc * 1.0f;//m_obj->pos.traj.var.pos_curr;
		m_obj->pos.traj.var.vel_start = (double)m_obj->seq.var.spd_act * 1.0f;//m_obj->pos.traj.var.vel_curr;
		//planning
		m_obj->pos.traj.func.var_reset(&m_obj->pos.traj);
		m_obj->pos.traj.func.plan(&m_obj->pos.traj,&m_obj->pos.traj.var.pos_start,&pos_stop_ref,\
													&m_obj->pos.traj.var.vel_start,&vel_stop_ref,\
													&vmax_ref,&acc_ref,&dec_ref);
		m_task->pos_update = SERVO_FALSE;
	}

    //get position delta feedback 
    m_obj->pos.ctrl.func.fp_pos_delta_feedback(&m_obj->pos.ctrl,m_obj,&pos_fb);

	//planning 
	if(m_obj->pos.traj.var.finish == SERVO_FALSE) 
	{
		m_obj->pos.traj.func.calculate(&m_obj->pos.traj,&m_task->pos_ref_acc,&m_task->vel_ff_traj,&m_task->trq_ff_traj);
	}

	//get delta position reference
	m_task->pos_ref      = m_task->pos_ref_acc - m_task->pos_ref_last;
	m_task->pos_ref_last = m_task->pos_ref_acc;

	//position reference egear for external conmmand 
	m_obj->pos.egear_ex.func.fp_pcmd_egear(&m_obj->pos.egear_ex,&m_task->pos_ref,&pos_x);

    //the command polarity
    pos_x = (m_obj->seq.param.cmd_dir == APP_CMD_POS_DIR) ? pos_x : (-pos_x);
    
    //position reference filter
    m_obj->pos.filter.func.fp_posref_filter(&m_obj->pos.filter,&pos_x,&pos_fil);

    //position reference smooth
    m_obj->pos.filter.func.fp_posref_smooth(&m_obj->pos.filter,&pos_fil,&pos_maf);

    //TODO:mfc
    if(0 == m_obj->pos.param.mask.bit.MFC)
    {
        m_obj->pos.mfc.func.fp_model_control(&m_obj->pos.mfc,&m_obj->pos,pos_maf);
        pos_ref = m_obj->pos.mfc.Pffcmd;
    }
    else 
    {
        pos_ref = pos_maf;
    }

    //pos close loop control
    m_obj->pos.ctrl.func.fp_pos_close_loop(&m_obj->pos.ctrl,&pos_ref,&pos_fb,NULL,&spd_add);

    //special handle
    if(m_obj->pos.ctrl.param.kp == 0)
    {
        m_obj->pos.ctrl.pos_ref_acc = m_obj->pos.ctrl.pos_fb_acc;
        m_obj->pos.ctrl.pos_err     = 0;
    }

    //PRE
    //get pre feedback
    m_obj->cur.adc.func.fp_preadc_feedback(&m_obj->cur.adc,&pre_fb);

    //pre
    m_obj->pre.func.fp_pre_close_loop(&m_obj->pre,&m_task->pre_ref,&pre_fb,&spd_ref);

    //egear
    m_obj->pos.egear_ex.func.fp_vcmd_egear(&m_obj->pos.egear_ex,&spd_ref,&vel_cmd);

    spd_add = spd_add + vel_cmd;
    
    //full close loop egear internal handle
    if(0 == m_obj->pos.param.mask.bit.FULL_CLOSE)
    {
        //pos control output speed reference -->egear
        m_obj->pos.egear_in.func.fp_vcmd_egear(&m_obj->pos.egear_in,&spd_add,&spd_refx);

        //feedforward control pos egear
        m_obj->pos.egear_in.func.fp_pcmd_egear(&m_obj->pos.egear_in,&pos_ref,&pos_ffd);
    }
    else 
    {
        spd_refx = spd_add;
        pos_ffd  = pos_ref;
    }

    //feedforward velocity and torque
    m_obj->pos.ffd.param.mask.bit.VCMD = 0;//vcmd from ffd 
    m_obj->pos.ffd.func.fp_ffd_ctrl(&m_obj->pos.ffd,&pos_ffd,NULL,&m_task->vel_ff_cal,&m_task->trq_ff_cal);

	//switch ffd souce
	m_task->param.maskflag.bit.FFSRC = 0;
	if(m_task->param.maskflag.bit.FFSRC)
	{
		m_task->vel_ff = m_task->vel_ff_traj;
		m_task->trq_ff = m_task->trq_ff_traj;
	}
	else 
	{
        if(1 == m_obj->pos.param.mask.bit.MFC)
        {
    		m_task->vel_ff = m_task->vel_ff_cal;
    		m_task->trq_ff = m_task->trq_ff_cal;
        }
        else
        {
            m_task->vel_ff = m_obj->pos.mfc.Vffcmd;
    		m_task->trq_ff = m_obj->pos.mfc.Tffcmd;
        }
	}

    //spd_ref = posctrl output + ffd
    spd_refx += m_task->vel_ff;

    //the command polarity
    spd_refx = (m_obj->seq.param.cmd_dir == APP_CMD_POS_DIR) ? spd_refx : (-spd_refx);

    //velocity filter
    m_obj->vel.vfil.func.fp_velref_filter(&m_obj->vel.vfil,&spd_refx,&spd_fil);

	//Get motor speed
    m_obj->cur.rsv.func.fp_enc_mechspd_feedback(&m_obj->cur.rsv,&spd_fb);

	//mode switch
	m_obj->vel.sw.func.fp_mode_switch(&m_obj->vel.sw,&m_obj->vel.ctrl.tqr,NULL,NULL,NULL);
	m_obj->vel.ctrl.sw_flag = m_obj->vel.sw.flag;

    //DONE:vel observer
    m_obj->vel.vob.func.fp_vob_calculate(&m_obj->vel.vob,&m_obj->cur.rsv.dif_spd,&m_task->trq_acc);
    if(0 == m_obj->cur.param.maskflag.bit.VOBS)
    {
        spd_fb = m_obj->vel.vob.spd_obs;
    }
    else 
    {
        spd_fb = spd_fb;
    }
    
    //DONE:vibration observer
    m_obj->vel.avob.func.fp_avib_calculate(&m_obj->vel.avob,&spd_fb,&m_task->trq_acc);
    if(0 == m_obj->cur.param.maskflag.bit.AVIB)
    {
        spd_fb = spd_fb - m_obj->vel.avob.spd_cmp;
    }
    else 
    {
        spd_fb = spd_fb;
    }

	//speed close
    m_obj->vel.ctrl.func.fp_vel_close_loop(&m_obj->vel.ctrl,&spd_fil,&spd_fb,&m_task->trq_ff,&iq_ref);

	//DONE:dis observer
    m_obj->vel.dob.func.fp_dob_calculate(&m_obj->vel.dob,&spd_fb,&iq_ref);
    if(0 == m_obj->cur.param.maskflag.bit.DOBS)
    {
        trq_cmp = m_obj->vel.dob.dtrq_cmp;
    }
    else 
    {
        trq_cmp = 0;
    }

    //disturbe compensation
    iq_ref = iq_ref - trq_cmp;
    m_task->trq_acc = iq_ref;

	//calculate torque
    iq_ref = (int32_t)(((int64_t)iq_ref * (int64_t)15000) >> 24);
   

	//torque reference filter
    m_obj->vel.tfil.func.fp_trqref_filter(&m_obj->vel.tfil,&iq_ref,&iq_fo);

    m_task->iq_ref = QSATLMT(iq_fo,15000,-15000);
	m_task->id_ref = 0;

}




/*------------------------[MOTOR USER CONTROL MODE TASK]--------------------------*/
void servo_app_user_task_init(servo_task_t *m_task , servo_object_t *m_obj,servo_state_machine_t *m_state)
{
	(void)m_state;

	m_obj->cur.func.fp_curctrl_object_reset(&m_obj->cur);
    m_obj->vel.func.fp_velctrl_object_reset(&m_obj->vel);
	m_obj->pos.func.fp_posctrl_object_reset(&m_obj->pos,m_obj);
	m_obj->seq.func.fp_seqctrl_var_init(&m_obj->seq,m_obj);


	m_task->param.maskflag.bit.FFSRC = 0;				//source from calculate
	m_obj->vel.vfil.param.maskflag.bit.RAMP = 1;		//close ramp
	m_obj->pos.traj.param.mode = TRAJ_MODE_DOUBLES;		//double s
	m_obj->pos.traj.param.unit = 0x00;

}
void servo_app_user_task_isr0(servo_task_t *m_task , servo_object_t *m_obj,servo_state_machine_t *m_state)
{
	(void)m_state;

    int16_t iqr;
    int32_t ltmp;

	switch (m_obj->seq.param.ctrl_mode) 
	{
		case SERVO_CTRL_POS:
			//DONE:add code for current loop of position control mode 
			iqr = m_task->iq_ref;
			m_task->id_ref = 0;
		break;

		case SERVO_CTRL_SPD:
			//DONE:add code for current loop of velocity control mode 
			iqr = m_task->iq_ref;
			m_task->id_ref = 0;
		break;

		case SERVO_CTRL_TRQ:

		    //DONE:get the command iq
            ltmp = (m_obj->seq.param.cmd_dir == APP_CMD_POS_DIR) ? m_obj->seq.var.dtcmd : (-m_obj->seq.var.dtcmd);
			//ltmp = m_obj->seq.var.dtcmd;

			//speed limitation
		    if(0 == m_task->param.maskflag.bit.SPDLIM)
		    {
                if(ltmp >= 0)
                {
                    ltmp = ltmp - m_task->iq_com;
                }
                else 
                {
                    ltmp = ltmp + m_task->iq_com;
                }
		        
		        iqr  = QSATLMT(ltmp,15000,-15000);
		    }
		    else
		    {
                m_task->iq_ref = QSATLMT(ltmp,15000,-15000);
		        iqr = m_task->iq_ref;
		    }

			m_task->id_ref = 0;

		break;
        case SERVO_CTRL_PRE:
			//DONE:add code for current loop of pressure control mode 
			iqr = m_task->iq_ref;
			m_task->id_ref = 0;
		break;
		
		default:
			m_task->id_ref = 0;
			iqr            = 0;

		break;
	}

    //run control loop function
    switch (m_obj->seq.param.ctrl_mode) 
    {
        case SERVO_CTRL_POS:
        case SERVO_CTRL_SPD:
        case SERVO_CTRL_TRQ:
        case SERVO_CTRL_PRE:

            //run into current close loop
            m_obj->cur.func.fp_curctrl_object(&m_obj->cur,&m_task->id_ref,&iqr);

        break;
        case SERVO_CTRL_AOA:
            servo_app_aoa_task_isr0(m_task , m_obj,m_state);
        break;

        case SERVO_CTRL_MIPA:
            m_obj->fpj.func.fp_flux_pos_adjust(&m_obj->fpj,&m_task->pos_adj_ref,m_obj);
        break;

        default:

        break;
    
    }
}

void servo_app_user_task_isr1(servo_task_t *m_task , servo_object_t *m_obj,servo_state_machine_t *m_state)
{
	//(void)m_state;

	//pos ctrl mode

	int32_t pos_cmd = 0;
	int32_t pos_fil = 0;
	int32_t pos_maf = 0;
	int32_t pos_x   = 0;
	int32_t pos_ffd = 0;
	int32_t pos_fb  = 0;
	int32_t spd_ref = 0;
	int32_t spd_fil = 0;
	int32_t spd_refx= 0;
	int32_t spd_fb  = 0;
	int32_t iq_ref  = 0;
	int32_t iq_fo   = 0;
	int32_t vel_cmd = 0;
    int32_t spd_add = 0;
    int32_t pre_cmd = 0;
    int32_t pre_fb  = 0;
    int32_t pos_ref = 0;

    int32_t ltmp;
    int32_t trqp = 0;
    int32_t iqr_tmp = 0;
    int32_t trq_cmp = 0;

    int32_t cmd_pos = 0; // Target position (Load coordinate system)
    int32_t cmd_vel = 0; // Target velocity in RPM (Flows from load to motor)
    int32_t pos_cmd_raw = 0;

	
	//run into user sequence control loop
	m_obj->seq.func.fp_seqctrl_isr(&m_obj->seq,m_obj,m_task,m_state);
	
	//internal control
	switch (m_obj->seq.param.ctrl_mode) 
	{
		case SERVO_CTRL_POS:

            pos_cmd_raw = (m_obj->seq.param.cmd_dir == APP_CMD_POS_DIR) ? m_obj->seq.var.dpcmd : (-m_obj->seq.var.dpcmd);

            m_obj->pos.ctrl.func.fp_pos_delta_feedback(&m_obj->pos.ctrl, m_obj, &pos_fb);

            m_obj->pos.egear_ex.func.fp_pcmd_egear(&m_obj->pos.egear_ex, &pos_cmd_raw, &cmd_pos);
    
            
    
            m_obj->pos.filter.func.fp_posref_filter(&m_obj->pos.filter, &cmd_pos, &cmd_pos);
            m_obj->pos.filter.func.fp_posref_smooth(&m_obj->pos.filter, &cmd_pos, &cmd_pos);


            m_obj->pos.ffd.param.mask.bit.VCMD = 0; 
    
            m_obj->pos.ffd.func.fp_ffd_ctrl(&m_obj->pos.ffd, &cmd_pos, NULL, &m_task->vel_ff_cal, &m_task->trq_ff_cal);

            m_task->vel_ff = m_task->vel_ff_cal;
            m_task->trq_ff = m_task->trq_ff_cal;

            m_obj->pos.ctrl.func.fp_pos_close_loop(&m_obj->pos.ctrl, &cmd_pos, &pos_fb, &m_task->vel_ff, &cmd_vel);


            if(0 == m_obj->pos.param.mask.bit.FULL_CLOSE)
            {
                m_obj->pos.egear_in.func.fp_vcmd_egear(&m_obj->pos.egear_in, &cmd_vel, &cmd_vel);
            }

            // Add external velocity compensation
            cmd_vel += m_obj->seq.var.vcmd_com;

            // Final velocity reference filter (In-place update)
            m_obj->vel.vfil.func.fp_velref_filter(&m_obj->vel.vfil, &cmd_vel, &cmd_vel);


            m_obj->cur.rsv.func.fp_enc_mechspd_feedback(&m_obj->cur.rsv, &spd_fb);

            m_obj->vel.sw.func.fp_mode_switch(&m_obj->vel.sw, &m_obj->vel.ctrl.tqr, &cmd_vel, &cmd_pos, NULL);
            m_obj->vel.ctrl.sw_flag = m_obj->vel.sw.flag;

            m_obj->vel.vob.func.fp_vob_calculate(&m_obj->vel.vob, &m_obj->cur.rsv.dif_spd, &m_task->trq_acc);
            if(0 == m_obj->cur.param.maskflag.bit.VOBS) 
            {
                spd_fb = m_obj->vel.vob.spd_obs;
            }

            m_obj->vel.avob.func.fp_avib_calculate(&m_obj->vel.avob, &spd_fb, &m_task->trq_acc);
            if(0 == m_obj->cur.param.maskflag.bit.AVIB) 
            {
                spd_fb -= m_obj->vel.avob.spd_cmp;
            }

            m_obj->vel.ctrl.func.fp_vel_close_loop(&m_obj->vel.ctrl, &cmd_vel, &spd_fb, &m_task->trq_ff, &iq_ref);

            m_obj->vel.dob.func.fp_dob_calculate(&m_obj->vel.dob, &spd_fb, &iq_ref);
            if(0 == m_obj->cur.param.maskflag.bit.DOBS) 
            {
                iq_ref -= m_obj->vel.dob.dtrq_cmp;
            }
            m_task->trq_acc = iq_ref;

            iq_ref = (int32_t)(((int64_t)iq_ref * 15000LL) >> 24);

            // Add external torque compensation
            iq_ref += m_obj->seq.var.tcmd_com;

            m_obj->vel.tfil.func.fp_trqref_filter(&m_obj->vel.tfil, &iq_ref, &iq_ref);
            m_task->iq_ref = QSATLMT(iq_ref, 15000, -15000);
            m_task->id_ref = 0;

		break;

		case SERVO_CTRL_SPD:

			//get velocity reference //the command polarity
			spd_ref = (m_obj->seq.param.cmd_dir == APP_CMD_POS_DIR) ? m_obj->seq.var.dvcmd : (-m_obj->seq.var.dvcmd);

			//egear
			m_obj->pos.egear_ex.func.fp_vcmd_egear(&m_obj->pos.egear_ex,&spd_ref,&vel_cmd);

			//vel_cmd = m_obj->seq.var.spd_cmd;
			//vel control output speed reference -->egear
			m_obj->pos.egear_in.func.fp_vcmd_egear(&m_obj->pos.egear_in,&vel_cmd,&spd_refx);


			//vcmd from vref
			m_obj->pos.ffd.param.mask.bit.VCMD = 1;

			//velocity filter
			m_obj->vel.vfil.func.fp_velref_filter(&m_obj->vel.vfil,&spd_refx,&spd_fil);

			m_obj->pos.ffd.func.fp_ffd_ctrl(&m_obj->pos.ffd,&pos_ffd,&spd_fil,\
											&m_task->vel_ff_cal,&m_task->trq_ff_cal);
	
			//switch ffd souce
			m_task->vel_ff = m_task->vel_ff_cal;
			m_task->trq_ff = m_task->trq_ff_cal;

			//Get motor speed feedback
		    m_obj->cur.rsv.func.fp_enc_mechspd_feedback(&m_obj->cur.rsv,&spd_fb);

			//mode switch for speed close control ki switch
			m_obj->vel.sw.func.fp_mode_switch(&m_obj->vel.sw,&m_obj->vel.ctrl.tqr,&spd_fil,&pos_maf,NULL);
			m_obj->vel.ctrl.sw_flag = m_obj->vel.sw.flag;

            //DONE:vel observer
            m_obj->vel.vob.func.fp_vob_calculate(&m_obj->vel.vob,&m_obj->cur.rsv.dif_spd,&m_task->trq_acc);
            if(0 == m_obj->cur.param.maskflag.bit.VOBS)
            {
                spd_fb = m_obj->vel.vob.spd_obs;
            }
            else 
            {
                spd_fb = spd_fb;
            }

            //DONE:a type vib observer
            m_obj->vel.avob.func.fp_avib_calculate(&m_obj->vel.avob,&spd_fb,&m_task->trq_acc);
            if(0 == m_obj->cur.param.maskflag.bit.AVIB)
            {
                spd_fb = spd_fb - m_obj->vel.avob.spd_cmp;
            }
            else 
            {
                spd_fb = spd_fb;
            }

			//speed close
		    m_obj->vel.ctrl.func.fp_vel_close_loop(&m_obj->vel.ctrl,&spd_fil,&spd_fb,&m_task->trq_ff,&iq_ref);

            //DONE:disturbe observer
            m_obj->vel.dob.func.fp_dob_calculate(&m_obj->vel.dob,&spd_fb,&iq_ref);
            if(0 == m_obj->cur.param.maskflag.bit.DOBS)
            {
                trq_cmp = m_obj->vel.dob.dtrq_cmp;
            }
            else 
            {
                trq_cmp = 0;
            }

            //disturbe compensation
            iq_ref = iq_ref - trq_cmp;
            m_task->trq_acc = iq_ref;

			//calculate torque to current
		    iq_ref = (int32_t)(((int64_t)iq_ref * (int64_t)15000) >> 24);
	
			//DONE:add torque compensatoin
			iq_ref += m_obj->seq.var.tcmd_com;

			//current reference filter
		    m_obj->vel.tfil.func.fp_trqref_filter(&m_obj->vel.tfil,&iq_ref,&iq_fo);
	
			//current limitation 
		    m_task->iq_ref = QSATLMT(iq_fo,15000,-15000);
			m_task->id_ref = 0;

		break;

		case SERVO_CTRL_TRQ:

		    //speed limited
		    if(0 == m_task->param.maskflag.bit.SPDLIM)
		    {

				ltmp = (m_obj->cur.rsv.mot_spd >= 0) ? m_task->param.ccld_spd_ulim : m_task->param.ccld_spd_llim;
		
				//motor speed too fast
				if(QABS(ltmp) < QABS(m_obj->cur.rsv.mot_spd))
				{
			        m_obj->vel.ctrl.func.fp_vel_close_loop(&m_obj->vel.ctrl,&ltmp,&m_obj->cur.rsv.mot_spd,\
			                                                &trqp,&iqr_tmp);
				}
				else 
				{
					iqr_tmp = 0;
				}
        
		        iqr_tmp = (int64_t)(((int64_t)iqr_tmp * (int64_t)15000) >> 24);

		        m_task->iq_com = QABS(QSATLMT(iqr_tmp,15000,-15000));

		    }
		    else
		    {
		        m_task->iq_com = 0;
		    }
    

		break;

        case SERVO_CTRL_PRE://FIXME:
			//get delta position reference
			pos_cmd = m_obj->seq.var.dpcmd;
            //get pressure reference
            pre_cmd = m_obj->seq.var.dprecmd;

			//get position delta feedback 
			m_obj->pos.ctrl.func.fp_pos_delta_feedback(&m_obj->pos.ctrl,m_obj,&pos_fb);

			//position reference egear for external conmmand 
			m_obj->pos.egear_ex.func.fp_pcmd_egear(&m_obj->pos.egear_ex,&pos_cmd,&pos_x);
			
			//the command polarity
			pos_x = (m_obj->seq.param.cmd_dir == APP_CMD_POS_DIR) ? pos_x : (-pos_x);
			
			//position reference filter
			m_obj->pos.filter.func.fp_posref_filter(&m_obj->pos.filter,&pos_x,&pos_fil);

			//position reference smooth
			m_obj->pos.filter.func.fp_posref_smooth(&m_obj->pos.filter,&pos_fil,&pos_maf);

            //TODO:mfc
            if(0 == m_obj->pos.param.mask.bit.MFC)
            {
                m_obj->pos.mfc.func.fp_model_control(&m_obj->pos.mfc,&m_obj->pos,pos_maf);
                pos_ref = m_obj->pos.mfc.Pffcmd;
            }
            else 
            {
                pos_ref = pos_maf;
            }

			//pos close loop control
			m_obj->pos.ctrl.func.fp_pos_close_loop(&m_obj->pos.ctrl,&pos_ref,&pos_fb,NULL,&spd_add);


            //special handle
            if(m_obj->pos.ctrl.param.kp == 0)
            {
                m_obj->pos.ctrl.pos_ref_acc = m_obj->pos.ctrl.pos_fb_acc;
                m_obj->pos.ctrl.pos_err     = 0;
            }

            //PRE
            //get pre feedback
            m_obj->cur.adc.func.fp_preadc_feedback(&m_obj->cur.adc,&pre_fb);

            //pre
            m_obj->pre.func.fp_pre_close_loop(&m_obj->pre,&pre_cmd,&pre_fb,&spd_ref);

            //egear
            m_obj->pos.egear_ex.func.fp_vcmd_egear(&m_obj->pos.egear_ex,&spd_ref,&vel_cmd);

            spd_add = spd_add + vel_cmd;

            //full close loop egear internal handle
            if(0 == m_obj->pos.param.mask.bit.FULL_CLOSE)
            {
                //pos control output speed reference -->egear
                m_obj->pos.egear_in.func.fp_vcmd_egear(&m_obj->pos.egear_in,&spd_add,&spd_refx);

                //feedforward control pos egear
                m_obj->pos.egear_in.func.fp_pcmd_egear(&m_obj->pos.egear_in,&pos_ref,&pos_ffd);
            }
            else 
            {
                spd_refx = spd_add;
                pos_ffd  = pos_ref;
            }

			//feedforward velocity and torque
			m_obj->pos.ffd.param.mask.bit.VCMD = 0;//vcmd from ffd 
			m_obj->pos.ffd.func.fp_ffd_ctrl(&m_obj->pos.ffd,&pos_ffd,NULL,&m_task->vel_ff_cal,&m_task->trq_ff_cal);
	
			//switch ffd souce
			m_task->vel_ff = m_task->vel_ff_cal;
			m_task->trq_ff = m_task->trq_ff_cal;

			//spd_ref = posctrl output + ffd
			spd_refx += m_task->vel_ff;

			//DONE:add velocity compensatoin
			spd_refx += m_obj->seq.var.vcmd_com;

			//velocity filter
			m_obj->vel.vfil.func.fp_velref_filter(&m_obj->vel.vfil,&spd_refx,&spd_fil);

			//Get motor speed feedback
		    m_obj->cur.rsv.func.fp_enc_mechspd_feedback(&m_obj->cur.rsv,&spd_fb);

			//mode switch for speed close control ki switch
			m_obj->vel.sw.func.fp_mode_switch(&m_obj->vel.sw,&m_obj->vel.ctrl.tqr,&spd_fil,&pos_ref,NULL);
			m_obj->vel.ctrl.sw_flag = m_obj->vel.sw.flag;

            //DONE:vel observer
            m_obj->vel.vob.func.fp_vob_calculate(&m_obj->vel.vob,&m_obj->cur.rsv.dif_spd,&m_task->trq_acc);
            if(0 == m_obj->cur.param.maskflag.bit.VOBS)
            {
                spd_fb = m_obj->vel.vob.spd_obs;
            }
            else 
            {
                spd_fb = spd_fb;
            }

            //DONE:a type vib observer
            m_obj->vel.avob.func.fp_avib_calculate(&m_obj->vel.avob,&spd_fb,&m_task->trq_acc);
            if(0 == m_obj->cur.param.maskflag.bit.AVIB)
            {
                spd_fb = spd_fb - m_obj->vel.avob.spd_cmp;
            }
            else 
            {
                spd_fb = spd_fb;
            }

			//DONE:speed close
		    m_obj->vel.ctrl.func.fp_vel_close_loop(&m_obj->vel.ctrl,&spd_fil,&spd_fb,&m_task->trq_ff,&iq_ref);

            //disturbance observer
            m_obj->vel.dob.func.fp_dob_calculate(&m_obj->vel.dob,&spd_fb,&iq_ref);
            if(0 == m_obj->cur.param.maskflag.bit.DOBS)
            {
                trq_cmp = m_obj->vel.dob.dtrq_cmp;
            }
            else 
            {
                trq_cmp = 0;
            }

            //disturbe compensation
            iq_ref = iq_ref - trq_cmp;
            m_task->trq_acc = iq_ref;

			//calculate torque to current
		    iq_ref = (int32_t)(((int64_t)iq_ref * (int64_t)15000) >> 24);

			//DONE:add torque compensatoin
			iq_ref += m_obj->seq.var.tcmd_com;
	
			//current reference filter
		    m_obj->vel.tfil.func.fp_trqref_filter(&m_obj->vel.tfil,&iq_ref,&iq_fo);

			//current limitation 
		    m_task->iq_ref = QSATLMT(iq_fo,15000,-15000);
			m_task->id_ref = 0;


        break;
        case SERVO_CTRL_AOA:

        break;

        case SERVO_CTRL_MIPA:

        break;
		default:

		break;
	}

}



