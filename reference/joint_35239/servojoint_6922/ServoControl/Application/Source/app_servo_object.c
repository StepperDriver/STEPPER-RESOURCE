#include "app_servo_object.h"
#include "inter_memory_list.h"
#include "sev_fram_operate.h"

/*----------------------[CURRENT CLOSE LOOP CONTROL SECTION]---------------------------*/
extern hardware_check_t   ghardware_check;

int16_t curctrl_object_init(struct curctrl_object *m_obj,int16_t m_axis)
{

//variables declare----------------------------------------------------------------------
    
//parameters-----------------------------------------------------------------------------
    if(SERVO_ENABLE == SERVO_PARAMS_EX_MEM_EN)
    {
        //TODO:get parameters from external memory
		sev_param_read32(OBJ_MEM_200C_01_ADDR, (uint32_t *)&m_obj->param.maskflag.all, m_axis);
    }
    else
    {
        m_obj->param.maskflag.bit.DTCP = 0;	//open the deadth time
        m_obj->param.maskflag.bit.DVCP = 0;	//open the voltage 
		m_obj->param.maskflag.bit.FWK  = 0; //open the field weaking 
        m_obj->param.maskflag.bit.IQLM = 0; //open the iq limitation 
        m_obj->param.maskflag.bit.IOBS = 0; //open the current observer
        m_obj->param.maskflag.bit.DOBS = 1; //close the disturbe observer
        m_obj->param.maskflag.bit.VOBS = 1; //close the velocity observer
        m_obj->param.maskflag.bit.AVIB = 1; //close the a type vibration observer
    }

    //initial axis serial number
    m_obj->param.axis_num = m_axis;

//variables------------------------------------------------------------------------------
    m_obj->ud = 0;
    m_obj->uq = 0;

//initial sub object---------------------------------------------------------------------
    motor_params_init(&m_obj->mot,m_axis);

    //DONE:hardware config
    hardware_config_init(&m_obj->hc, m_axis);
    //DONE:hardware initalization
    adc_measure_module_init(&m_obj->adc,&ghardware_check,&m_obj->mot,m_axis);
    enc_module_init(&m_obj->rsv,&m_obj->mot,m_axis);
    drv_init(&m_obj->drv,m_axis);

	alarm_module_init(&m_obj->alm,&m_obj->mot,m_axis);
	power_manage_init(&m_obj->pwr,&m_obj->mot,m_axis);
	dynamic_brake_init(&m_obj->db,&m_obj->mot,m_axis);

    //current control kernel module initalization
    dq_trans_module_init(&m_obj->dqtr,m_axis);
    svpwm_module_init(&m_obj->svpwm,&m_obj->mot,&m_obj->drv,m_axis);
    decoup_voltage_comp_init(&m_obj->dcop,m_axis);
    dead_zone_module_init(&m_obj->dtcp,&m_obj->svpwm,m_axis);
    curctl_module_init(&m_obj->ctrl,&m_obj->mot,(void*)m_obj,m_axis);
    dqr_filter_module_init(&m_obj->lpf,&m_obj->mot,m_axis);
    fw_cmp_module_init(&m_obj->fwk,&m_obj->mot,m_axis);
    cur_obs_module_init(&m_obj->cobs, &m_obj->ctrl,&m_obj->mot,m_axis);


//function-------------------------------------------------------------------------------
    m_obj->func.fp_curctrl_object_init  = curctrl_object_init;
    m_obj->func.fp_curctrl_object_reset = curctrl_object_reset;
    m_obj->func.fp_curctrl_object       = curctrl_object;

    return SERVO_OK;
}

int16_t curctrl_object_reset(struct curctrl_object *m_obj)
{

//submodule reset------------------------------------------------------------------------
	//m_obj->rsv.func.fp_enc_var_init(&m_obj->rsv);
    m_obj->ctrl.func.fp_curctl_vars_init(&m_obj->ctrl);
    m_obj->lpf.func.fp_dqr_filter_var_init(&m_obj->lpf);
    m_obj->dcop.func.fp_decoup_voltage_var_init(&m_obj->dcop);
    m_obj->svpwm.func.fp_svpwm_var_init(&m_obj->svpwm);
	m_obj->fwk.func.fp_fw_cmp_var_reset(&m_obj->fwk);
    m_obj->cobs.func.fp_cur_obs_var_reset(&m_obj->cobs);

//variables reset------------------------------------------------------------------------
    m_obj->ud = 0;
    m_obj->uq = 0;

    return SERVO_OK;
}

int16_t curctrl_object(struct curctrl_object *m_obj,\
                                    int16_t *m_idr,int16_t *m_iqr)
{
    int16_t idr_in,iqr_in;
	int16_t idc,iqc;
    int16_t id_ref,iq_ref;
    int16_t ia,ib,ic;
    int16_t id_fb,iq_fb;
    int16_t udc,uqc;
    int16_t ud,uq;
    uint16_t elec_pos;
    uint32_t da,db,dc;

	if(0 == m_obj->param.maskflag.bit.FWK)
	{

        //DONE:field weaking
		m_obj->fwk.func.fp_fw_cmp_control(&m_obj->fwk,&m_obj->rsv.mot_spd,&m_obj->alm.vdc_out,&m_obj->ud,&m_obj->uq,&idc,&iqc);

		//DONE:iq limitation
        if((0 == m_obj->param.maskflag.bit.IQLM) && 
           (((m_obj->uq > 0)&&(*m_iqr > 0)) || ((m_obj->uq < 0)&&(*m_iqr < 0))))
        {
            iqr_in = QSATLMT(*m_iqr,iqc,-iqc);
        }
        else 
        {
            iqr_in = *m_iqr;
        }
		//set reference
	    idr_in = idc + *m_idr;
	}
	else 
	{
	    //set reference
	    iqr_in = *m_iqr;
	    idr_in = *m_idr;
	}

    //lpf
    m_obj->lpf.func.fp_dqr_filter(&m_obj->lpf,&idr_in,&iqr_in,&id_ref,&iq_ref);

    //get feedback
    m_obj->adc.func.fp_curadc_feedback(&m_obj->adc,&ia,&ib,&ic);
    m_obj->rsv.func.fp_enc_elecpos_feedback(&m_obj->rsv,&elec_pos);

    //dq transform
    m_obj->dqtr.func.fp_uvw_trans_dq(&m_obj->dqtr,&elec_pos,\
                                        &ia,&ib,&ic,&id_fb,&iq_fb);
    
    //current observer
    if(0 == m_obj->param.maskflag.bit.IOBS)
    {
        m_obj->cobs.func.fp_cur_observer(&m_obj->cobs,&m_obj->ud,&m_obj->uq,&id_fb,&iq_fb);
    }

    //voltage compensation
	if(0 == m_obj->param.maskflag.bit.DVCP)
    {
        m_obj->dcop.func.fp_decoup_voltage_comp(&m_obj->dcop,&m_obj->mot,\
                                                &m_obj->ctrl,&m_obj->rsv,&udc,&uqc);
    }
	else 
	{
		udc = 0;
		uqc = 0;
	}

    //current pi control
    m_obj->ctrl.func.fp_curctl_close_loop(&m_obj->ctrl,&id_fb,&iq_fb,\
                                            &id_ref,&iq_ref,&udc,&uqc,&ud,&uq);

    //variable set
    m_obj->id_fil = id_ref;
    m_obj->iq_fil = iq_ref;
    m_obj->ud     = ud;
    m_obj->uq     = uq;
    
    //svpwm
    m_obj->svpwm.func.fp_svpwm(&m_obj->svpwm,&m_obj->dqtr,&m_obj->adc.vdc,&ud,&uq);

    //dead time compensation
    if(0 == m_obj->param.maskflag.bit.DTCP)
    {
        m_obj->dtcp.func.fp_dead_zone_comp(&m_obj->dtcp,&m_obj->dqtr,\
                                            &m_obj->svpwm,&m_obj->ctrl,\
                                            &m_obj->adc,&da,&db,&dc);

        m_obj->drv.func.fp_drv_pwm_set_duty(&m_obj->drv,&da,&db,&dc,m_obj->param.axis_num);
    }
    else
    {
        m_obj->drv.func.fp_drv_pwm_set_duty(&m_obj->drv,&m_obj->svpwm.ta,\
                                            &m_obj->svpwm.tb,&m_obj->svpwm.tc,\
                                            m_obj->param.axis_num);
    }


    return SERVO_OK;
}




/*-----------------------[VELOCITY CLOSE LOOP CONTROL SECTION]-------------------------*/
int16_t velctrl_object_init(struct velctrl_object *m_obj,\
                                        void *m_sev,int16_t m_axis)
{

    servo_object_t *p_sev =(servo_object_t *)m_sev;
//initial sub object---------------------------------------------------------------------

    vel_loop_module_init(&m_obj->ctrl,&p_sev->cur.mot,m_axis);
    mode_switch_module_init(&m_obj->sw,m_axis);
	velref_filter_module_init(&m_obj->vfil,&m_obj->ctrl,m_axis);
    trqref_filter_module_init(&m_obj->tfil,&m_obj->ctrl,m_axis);
    aux_dob_init(&m_obj->dob, &m_obj->ctrl, &p_sev->cur,m_axis);
    aux_vob_init(&m_obj->vob, m_obj, &p_sev->cur,m_axis);
    aux_avib_init(&m_obj->avob, m_obj, &p_sev->cur,m_axis);
    
//function-------------------------------------------------------------------------------
    m_obj->func.fp_velctrl_object_init  = velctrl_object_init;
    m_obj->func.fp_velctrl_object_reset = velctrl_object_reset;


    return SERVO_OK;
}


int16_t velctrl_object_reset(struct velctrl_object *m_obj)
{
//submodule reset------------------------------------------------------------------------
    m_obj->ctrl.func.fp_vel_loop_var_init(&m_obj->ctrl);
    m_obj->vfil.func.fp_velref_filter_var_init(&m_obj->vfil);
    m_obj->sw.func.fp_mode_switch_var_init(&m_obj->sw);
    m_obj->tfil.func.fp_trqref_filter_var_init(&m_obj->tfil);
    m_obj->dob.func.fp_dob_reset(&m_obj->dob);
    m_obj->vob.func.fp_vob_reset(&m_obj->vob);
    m_obj->avob.func.fp_avib_reset(&m_obj->avob);

    return SERVO_OK;
}



/*-----------------------[POSITION CLOSE LOOP CONTROL SECTION]-------------------------*/
int16_t posctrl_object_init(struct posctrl_object *m_obj,\
                                            void *m_sev,int16_t m_axis)
{
//tmp------------------------------------------------------------------------------------
    servo_object_t *p_sev =(servo_object_t *)m_sev;

//parameters-----------------------------------------------------------------------------
    if(SERVO_ENABLE == SERVO_PARAMS_EX_MEM_EN)
    {
		
		sev_param_read16(OBJ_MEM_2012_01_ADDR, (uint16_t *)&m_obj->param.mask.all, m_axis);

		//egear_in
		sev_param_read16(OBJ_MEM_2016_01_ADDR, (uint16_t *)&m_obj->egear_in.param.anu_sel, m_axis);
		sev_param_read32(OBJ_MEM_2016_02_ADDR, (uint32_t *)&m_obj->egear_in.param.anu[0], m_axis);
		sev_param_read32(OBJ_MEM_2016_03_ADDR, (uint32_t *)&m_obj->egear_in.param.anu[1], m_axis);
		sev_param_read32(OBJ_MEM_2016_04_ADDR, (uint32_t *)&m_obj->egear_in.param.anu[2], m_axis);
		sev_param_read32(OBJ_MEM_2016_05_ADDR, (uint32_t *)&m_obj->egear_in.param.A, m_axis);
		sev_param_read32(OBJ_MEM_2016_06_ADDR, (uint32_t *)&m_obj->egear_in.param.B, m_axis);
		sev_param_read32(OBJ_MEM_2016_07_ADDR, (uint32_t *)&m_obj->egear_in.param.k1, m_axis);
		sev_param_read32(OBJ_MEM_2016_08_ADDR, (uint32_t *)&m_obj->egear_in.param.k2, m_axis);
		sev_param_read32(OBJ_MEM_2016_09_ADDR, (uint32_t *)&m_obj->egear_in.param.g1, m_axis);
		sev_param_read32(OBJ_MEM_2016_0A_ADDR, (uint32_t *)&m_obj->egear_in.param.g2, m_axis);
		
		//egear_ex
		sev_param_read16(OBJ_MEM_2017_01_ADDR, (uint16_t *)&m_obj->egear_ex.param.anu_sel, m_axis);
		sev_param_read32(OBJ_MEM_2017_02_ADDR, (uint32_t *)&m_obj->egear_ex.param.anu[0], m_axis);
		sev_param_read32(OBJ_MEM_2017_03_ADDR, (uint32_t *)&m_obj->egear_ex.param.anu[1], m_axis);
		sev_param_read32(OBJ_MEM_2017_04_ADDR, (uint32_t *)&m_obj->egear_ex.param.anu[2], m_axis);
		sev_param_read32(OBJ_MEM_2017_05_ADDR, (uint32_t *)&m_obj->egear_ex.param.A, m_axis);
		sev_param_read32(OBJ_MEM_2017_06_ADDR, (uint32_t *)&m_obj->egear_ex.param.B, m_axis);
		sev_param_read32(OBJ_MEM_2017_07_ADDR, (uint32_t *)&m_obj->egear_ex.param.k1, m_axis);
		sev_param_read32(OBJ_MEM_2017_08_ADDR, (uint32_t *)&m_obj->egear_ex.param.k2, m_axis);
		sev_param_read32(OBJ_MEM_2017_09_ADDR, (uint32_t *)&m_obj->egear_ex.param.g1, m_axis);
		sev_param_read32(OBJ_MEM_2017_0A_ADDR, (uint32_t *)&m_obj->egear_ex.param.g2, m_axis);
		
    }
    else
    {	
        //open full close loop
		m_obj->param.mask.bit.FULL_CLOSE = 0;
        m_obj->param.mask.bit.MFC        = 1;

		//egear_ex default value
		m_obj->egear_ex.param.anu_sel = ELE_EGEAR_RSVD;
		//position control encoder res
		m_obj->egear_ex.param.B = p_sev->cur.rsv.param.line_num;
		m_obj->egear_ex.param.A = p_sev->cur.rsv.param.line_num;

		//egear_in default value
		m_obj->egear_in.param.anu_sel = ELE_EGEAR_RSVD;
		//FIXME:the ratio of joint
		m_obj->egear_in.param.B = 101;//p_sev->cur.rsv.param.line_num * 101;
		m_obj->egear_in.param.A = 1;//p_sev->cur.rsv.param.line_num_pctl;
    }
	
//sub module-----------------------------------------------------------------------------

    
    pos_loop_module_init(&m_obj->ctrl,(void*)&p_sev->cur,m_axis);
	posref_filter_module_init(&m_obj->filter,&m_obj->ctrl,m_axis);
    pos_ffd_module_init(&m_obj->ffd,&m_obj->ctrl,(void*)&p_sev->cur,m_axis);
	pos_egear_init(&m_obj->egear_ex,&p_sev->cur,m_axis);
	pos_egear_init(&m_obj->egear_in,&p_sev->cur,m_axis);
	traj_module_init(&m_obj->traj,m_sev,m_axis);

    model_control_init(&m_obj->mfc,m_obj,&p_sev->vel,&p_sev->cur);



//function-------------------------------------------------------------------------------
    m_obj->func.fp_posctrl_object_init  = posctrl_object_init;
    m_obj->func.fp_posctrl_object_reset = posctrl_object_reset;

    return SERVO_OK;
}


int16_t posctrl_object_reset(struct posctrl_object *m_obj,void *m_sev)
{
//tmp------------------------------------------------------------------------------------
    servo_object_t *p_sev =(servo_object_t *)m_sev;
//submodule------------------------------------------------------------------------------
    
    m_obj->ffd.func.fp_ffd_var_init(&m_obj->ffd);
    m_obj->filter.func.fp_posref_filter_var_init(&m_obj->filter);
    m_obj->ctrl.func.fp_pos_loop_var_init(&m_obj->ctrl,(void*)&p_sev->cur);
	m_obj->traj.func.var_reset(&m_obj->traj);
	m_obj->egear_ex.func.fp_egear_var_init(&m_obj->egear_ex);
	m_obj->egear_in.func.fp_egear_var_init(&m_obj->egear_in);

    m_obj->mfc.func.fp_model_control_reset(&m_obj->mfc);

    return SERVO_OK;
}



/*------------------------------[SERVO CONTROL SECTION]--------------------------------*/
int16_t servo_object_module_init(struct servo_object *m_obj,int16_t m_axis)
{
//submodule------------------------------------------------------------------------------
    curctrl_object_init(&m_obj->cur,m_axis);
    velctrl_object_init(&m_obj->vel,m_obj,m_axis);
    posctrl_object_init(&m_obj->pos,m_obj,m_axis);
    flux_pos_adjust_init(&m_obj->fpj,m_obj,m_axis);
	jrate_module_init(&m_obj->jrat,m_obj,m_axis);
    aux_if_control_init(&m_obj->ift,m_obj,m_axis);
	app_seqctrl_module_init(&m_obj->seq, m_obj, m_axis);
	app_io_module_init(&m_obj->io, m_axis);
    pre_loop_module_init(&m_obj->pre, m_axis);
    //std_fft_init(&m_obj->fft);


//function-------------------------------------------------------------------------------
    m_obj->func.fp_servo_object_module_init = servo_object_module_init;
    m_obj->func.fp_servo_object_var_reset   = servo_object_var_reset;
	

	return SERVO_OK;
}


int16_t servo_object_var_reset(struct servo_object *m_obj)
{

    m_obj->cur.func.fp_curctrl_object_reset(&m_obj->cur);
    m_obj->vel.func.fp_velctrl_object_reset(&m_obj->vel);
    m_obj->pos.func.fp_posctrl_object_reset(&m_obj->pos,m_obj);
    m_obj->fpj.func.fp_flux_pos_adjust_var_init(&m_obj->fpj,m_obj);
	m_obj->jrat.func.fp_jrate_var_reset(&m_obj->jrat);
	m_obj->seq.func.fp_seqctrl_var_init(&m_obj->seq,m_obj);
	m_obj->io.func.fp_var_reset(&m_obj->io);
    m_obj->ift.func.fp_if_control_reset(&m_obj->ift);
    m_obj->pre.func.fp_pre_loop_var_reset(&m_obj->pre);

    return SERVO_OK;
}
