#include "app_servo_user.h"
#include "misc_config.h"
#include "app_servo_schedule.h"
#include "app_servo_object.h"
#include "app_servo_fsm.h"
#include "inter_memory_list.h"
#include "sev_fram_operate.h"

int16_t app_seqctrl_module_init(struct app_user_seq *m_seq,void *m_obj,int16_t m_axis)
{
	int32_t kx,sx,ky,sy;
	int32_t ltmp;
	servo_object_t *p_obj  = (servo_object_t *)m_obj;
	
	(void)m_axis;
//parameters-----------------------------------------------------------------------------
	if(SERVO_PARAMS_EX_MEM_EN == SERVO_ENABLE)
    {
        //DONE:get parameters form spi flash
		sev_param_read8(OBJ_MEM_201B_01_ADDR, (uint8_t *)&m_seq->param.user_mode_tmp, m_axis);
		sev_param_read16(OBJ_MEM_201B_02_ADDR, (uint16_t *)&m_seq->param.cmd_src,  m_axis);
		sev_param_read32(OBJ_MEM_201B_03_ADDR, (uint32_t *)&m_seq->param.pos_window, m_axis);
		sev_param_read16(OBJ_MEM_201B_04_ADDR, (uint16_t *)&m_seq->param.pos_win_time,  m_axis);
		sev_param_read32(OBJ_MEM_201B_05_ADDR, (uint32_t *)&m_seq->param.max_pv, m_axis);
		sev_param_read32(OBJ_MEM_201B_06_ADDR, (uint32_t *)&m_seq->param.max_acc, m_axis);
		sev_param_read32(OBJ_MEM_201B_07_ADDR, (uint32_t *)&m_seq->param.max_dec, m_axis);
		sev_param_read16(OBJ_MEM_201B_08_ADDR, (uint16_t *)&m_seq->param.vel_window,  m_axis);
		sev_param_read16(OBJ_MEM_201B_09_ADDR, (uint16_t *)&m_seq->param.vel_win_time,  m_axis);
		sev_param_read16(OBJ_MEM_201B_0A_ADDR, (uint16_t *)&m_seq->param.vel_threshold,  m_axis);
		sev_param_read16(OBJ_MEM_201B_0B_ADDR, (uint16_t *)&m_seq->param.vel_thd_time,  m_axis);
		sev_param_read32(OBJ_MEM_201B_0C_ADDR, (uint32_t *)&m_seq->param.kvcmd_to_pu, m_axis);
		sev_param_read32(OBJ_MEM_201B_0D_ADDR, (uint32_t *)&m_seq->param.kpu_to_vcmd, m_axis);
		sev_param_read32(OBJ_MEM_201B_0E_ADDR, (uint32_t *)&m_seq->param.v_slope.shlx, m_axis);
		sev_param_read32(OBJ_MEM_201B_0F_ADDR, (uint32_t *)&m_seq->param.trq_slope, m_axis);
		sev_param_read32(OBJ_MEM_201B_10_ADDR, (uint32_t *)&m_seq->param.kicmd_to_pu, m_axis);
		sev_param_read32(OBJ_MEM_201B_11_ADDR, (uint32_t *)&m_seq->param.kpu_to_icmd, m_axis);
		sev_param_read32(OBJ_MEM_201B_12_ADDR, (uint32_t *)&m_seq->param.i_slope.shlx, m_axis);
		sev_param_read32(OBJ_MEM_201B_15_ADDR, (uint32_t *)&m_seq->param.qs_spd_lim, m_axis);
		sev_param_read32(OBJ_MEM_201B_16_ADDR, (uint32_t *)&m_seq->param.stop_spd_lim, m_axis);
		sev_param_read16(OBJ_MEM_201B_17_ADDR, (uint16_t *)&m_seq->param.qs_mode,  m_axis);
		sev_param_read8(OBJ_MEM_201B_18_ADDR, (uint8_t *)&m_seq->param.hm_mode, m_axis);
		sev_param_read32(OBJ_MEM_201B_19_ADDR, (uint32_t *)&m_seq->param.hm_enc_mul, m_axis);
		sev_param_read32(OBJ_MEM_201B_1A_ADDR, (uint32_t *)&m_seq->param.hm_enc_sig, m_axis);
		sev_param_read16(OBJ_MEM_201B_1B_ADDR, (uint16_t *)&m_seq->param.trq_max,  m_axis);
		sev_param_read16(OBJ_MEM_201B_1C_ADDR, (uint16_t *)&m_seq->param.cur_max,  m_axis);
		sev_param_read32(OBJ_MEM_201B_1D_ADDR, (uint32_t *)&m_seq->param.cur_rate, m_axis);
		sev_param_read32(OBJ_MEM_201B_1E_ADDR, (uint32_t *)&m_seq->param.trq_rate, m_axis);
		sev_param_read32(OBJ_MEM_201B_1F_ADDR, (uint32_t *)&m_seq->param.pos_max_range, m_axis);
		sev_param_read32(OBJ_MEM_201B_20_ADDR, (uint32_t *)&m_seq->param.pos_min_range, m_axis);
		sev_param_read32(OBJ_MEM_201B_21_ADDR, (uint32_t *)&m_seq->param.pos_home_offset, m_axis);
		sev_param_read32(OBJ_MEM_201B_22_ADDR, (uint32_t *)&m_seq->param.pos_soft_max, m_axis);
		sev_param_read32(OBJ_MEM_201B_23_ADDR, (uint32_t *)&m_seq->param.pos_soft_min, m_axis);
		sev_param_read8(OBJ_MEM_201B_24_ADDR, (uint8_t *)&m_seq->param.cmd_dir, m_axis);
		sev_param_read32(OBJ_MEM_201B_25_ADDR, (uint32_t *)&m_seq->param.mask_flag.all, m_axis);
		sev_param_read32(OBJ_MEM_201B_26_ADDR, (uint32_t *)&m_seq->param.max_mv, m_axis);
		sev_param_read16(OBJ_MEM_201B_27_ADDR, (uint16_t *)&m_seq->param.motion_mode,  m_axis);
		//sev_param_read8(OBJ_MEM_201B_28_ADDR, (uint8_t *)&m_seq->param.can_id, m_axis);
		sev_param_read32(OBJ_MEM_201B_29_ADDR, (uint32_t *)&m_seq->param.sup_mode.all, m_axis);

    }
	else
    {
//control mode---------------------------------------------------------------------------
		m_seq->param.ctrl_mode     = SERVO_CTRL_SPD;

        m_seq->param.user_mode     = APP_USER_CTRL_MODE_VS;
		m_seq->param.user_mode_tmp = APP_USER_CTRL_MODE_VS;

		m_seq->param.cmd_src       = APP_USER_CMD_SRC_EC;
		m_seq->param.cmd_dir       = APP_CMD_POS_DIR;

//position acc and dec for internal

		m_seq->param.pos_delta       = 500;
		m_seq->param.vel_delta       = 1677;
		m_seq->param.trq_delta       = 15;
		
//set default parameters-----------------------------------------------------------------
		m_seq->param.max_pv       = 259548;		//pusle/s
		m_seq->param.max_acc      = 0xFFFFFFFF;
		m_seq->param.max_dec      = 0xFFFFFFFF;
		
		//FIXME:not used
		m_seq->param.pos_max_range = 0x7FFFFFFF;
		m_seq->param.pos_min_range = 0x80000000;
		m_seq->param.pos_soft_max  = 0x7FFFFFFF;
		m_seq->param.pos_soft_min  = 0x80000000;
		m_seq->param.pos_home_offset = 0;


		m_seq->param.stop_spd_lim = 16384;
		m_seq->param.trq_slope    = 64;		//0.1%Irate/s
//quick stop-----------------------------------------------------------------------------
		m_seq->param.qs_mode      = -1;			//default quick stop operation mode
		m_seq->param.qs_spd_lim   = 16384;
//home-----------------------------------------------------------------------------------
		m_seq->param.hm_mode      = 35;
        m_seq->param.mask_flag.bits.HMOFT = 1;
        m_seq->param.mask_flag.bits.IOLIMMOD = 0;

//pv-------------------------------------------------------------------------------------

		m_seq->param.vel_window		= 16384;	//pulse/s
		m_seq->param.vel_win_time	= 160;	//10ms
		m_seq->param.vel_threshold	= 16384;	//pulse/s
		m_seq->param.vel_thd_time	= 160;	//10ms

//motion mode set------------------------------------------------------------------------
		m_seq->param.motion_mode    = 1;
//canid set------------------------------------------------------------------------------
		//m_seq->param.can_id         = 0x01;
        //
        m_seq->param.hm_enc_sig = 0;
    }
	//FIXME:first time run into velocity stop mode
	//m_seq->param.user_mode_tmp = APP_USER_CTRL_MODE_HM;
	//m_seq->param.user_mode     = APP_USER_CTRL_MODE_VS;

	m_seq->param.sup_mode.all     = 0xFFFFFFFF;
	m_seq->param.sup_mode.bits.VL = 0;
	m_seq->param.sup_mode.bits.IP = 0;
	m_seq->param.sup_mode.bits.RV1 = 0;
	m_seq->param.sup_mode.bits.RV2 = 0;
	

//calculate------------------------------------------------------------------------------
	
//---------------------------------------------------------------------------------------
//					    NOS	     line_num					        60       16777216 		
//		kpu_to_vcmd = ------- * ----------          kvcmd_to_pu = ------ * ----------
//					    60       16777216						   line_num    NOS
//---------------------------------------------------------------------------------------
	//PU               = 16777216/NOS
	//pulse/s * K      = PU
	//PU      * 1/K    = pulse/s
	sx = -24;
	kx = 60;
	sy = 0;
	ky = std_pcalkxmulx(1,p_obj->cur.rsv.param.line_num_pctl, p_obj->cur.mot.Nos,&sy);
	m_seq->param.kvcmd_to_pu = std_pcalkxdivx(kx,sx,ky,sy,24);
	m_seq->param.kpu_to_vcmd = std_pcalkxdivx(ky,sy,kx,sx,24);


//calculate max motor speed convert to Reducer output------------------------------------
	//FIXME:wether use the external egear
	ltmp = std_mulgain32(Q24(1), m_seq->param.kpu_to_vcmd);
	p_obj->pos.egear_in.func.fp_egear_rvscnv(&p_obj->pos.egear_in,&ltmp,(int32_t*)&m_seq->param.max_mv);
	p_obj->pos.egear_in.func.fp_egear_var_init(&p_obj->pos.egear_in);

//---------------------------------------------------------------------------------------
//					    Imax	1000					       Irate     15000 		
//		kpu_to_icmd = ------- * -------          kicmd_to_pu =------ * ----------
//					   15000    Irate						   1000       Imax
//---------------------------------------------------------------------------------------
	//PU                   = 15000/Imax
	//[0.1% * Irate] * K   = PU
	//PU             * 1/K = [0.1% * Irate]
	sx = 0;
	m_seq->param.kicmd_to_pu = std_pcalkxgain(15,p_obj->cur.mot.Irat,p_obj->cur.mot.Imax, &sx,24);
	
	sx = 0;
	kx = (int32_t)15 * (int32_t)p_obj->cur.mot.Irat;
	m_seq->param.kpu_to_icmd = std_pcalkxgain(p_obj->cur.mot.Imax, 1, kx, &sx,24);
	
	//get parameters from motor modules
	m_seq->param.trq_max = (p_obj->cur.mot.Imax * 1000) / p_obj->cur.mot.Irat; //0.1% *Irate
	m_seq->param.cur_max = (p_obj->cur.mot.Imax * 1000) / p_obj->cur.mot.Irat; //0.1% *Irate

	m_seq->param.cur_rate = p_obj->cur.mot.Irat * 100;//mA
	m_seq->param.trq_rate = QMPY(p_obj->cur.mot.Irat *100 , p_obj->cur.mot.Kti, 10);//0.0001Nm

//slope module init----------------------------------------------------------------------

	m_seq->param.fre  = 10000000 / p_obj->vel.ctrl.param.TS;

	std_slope_init(&m_seq->param.v_slope);
	//std_slope_update(m_seq->param.spd_acc, m_seq->param.fre,&m_seq->param.v_slope);

	std_slope_init(&m_seq->param.i_slope);
	//std_slope_update(m_seq->param.trq_slope, m_seq->param.fre,&m_seq->param.i_slope);

    std_slope_init(&m_seq->param.p_slope);

//variables------------------------------------------------------------------------------
    m_seq->var.user_mode_ex = m_seq->param.user_mode_tmp;
    m_seq->var.user_mode_in = APP_USER_CTRL_MODE_RSVD;

	m_seq->var.spd_cmd      = 0;
	m_seq->var.iq_cmd       = 0;
	m_seq->var.pcmd_delta   = 0;
	m_seq->var.dpcmd        = 0;
	m_seq->var.dvcmd        = 0;
	m_seq->var.dtcmd        = 0;
	m_seq->var.vcmd_com     = 0;
	m_seq->var.tcmd_com     = 0;
    m_seq->var.pre_cmd      = 0;
    m_seq->var.pre_ref      = 0;
    m_seq->var.pre_out      = 0;
    m_seq->var.dprecmd      = 0;
	

	m_seq->var.pos_stop_ref = 0;
	m_seq->var.vel_stop_ref = 0;
	m_seq->var.vmax_ref     = 0;
	m_seq->var.acc_ref      = 0;
	m_seq->var.dec_ref      = 0;
	m_seq->var.pos_update   = SERVO_FALSE;

	m_seq->var.pos_ref_acc  = 0;
	m_seq->var.pos_ref_last = 0;
	m_seq->var.trq_ff_traj  = 0;
	m_seq->var.vel_ff_traj  = 0;
	m_seq->var.pcmd_acc     = 0;
	m_seq->var.pos_err      = 0;
	m_seq->var.pos_act      = 0;			//tail position actual value
	m_seq->var.pos_act_inl  = 0;
	m_seq->var.pos_demand   = 0;
	m_seq->var.pos_acc_offset  = 0;		

	m_seq->var.spd_ref      = 0;
	m_seq->var.spd_acc	    = 0;	//pulse/s
	m_seq->var.spd_dec	    = 0;	//pulse/s
	m_seq->var.spd_out      = 0;
	
	m_seq->var.trq_out      = 0;
	m_seq->var.trq_ref      = 0;

	m_seq->var.stop_flag    = 0;
	m_seq->var.abs_spd      = 0;

	m_seq->var.qs_flag          = 0;
	m_seq->var.qs_dec_can_tmp   = 0;
	m_seq->var.trq_slope_qs     = 0;	//0.1%Irate/s	
	m_seq->var.spd_dec_qs       = 0;	//pulse/ss

	m_seq->var.pos_reach_flag		= SERVO_FALSE;
	m_seq->var.pos_reach_cnt		= 0;
	m_seq->var.pos_stop_ref_can_tmp = 0;
	m_seq->var.vmax_ref_can_tmp     = 0;
	m_seq->var.vel_stop_ref_can_tmp = 0;
	m_seq->var.acc_ref_can_tmp      = 0;
	m_seq->var.dec_ref_can_tmp      = 0;
	m_seq->var.pos_offset_can_tmp   = 0;

	m_seq->var.spd_reach_flag  = SERVO_FALSE;
	m_seq->var.spd_reach_cnt   = 0;
	m_seq->var.spd_stop_flag   = SERVO_TRUE;
	m_seq->var.spd_stop_cnt    = 0;
	m_seq->var.spd_ref_can_tmp = 0;	
	m_seq->var.spd_act         = 0;		
	m_seq->var.spd_offset_can_tmp = 0;


	m_seq->var.trq_ref_can_tmp = 0;
	m_seq->var.trq_acc_can_tmp = 0;
	m_seq->var.trq_offset_can_tmp = 0;
	m_seq->var.trq_act         = 0;			
	m_seq->var.cur_act         = 0;			


	m_seq->var.hm_start        = 0;
    m_seq->var.hm_flag         = 0;
	m_seq->var.hm_spd_search_sw_can_tmp  = 50000;
    m_seq->var.hm_spd_search_inx_can_tmp = 5000;
	m_seq->var.hm_acc_can_tmp            = 600000;
	m_seq->var.hm_acc          = 0;
	m_seq->var.hm_spd_search_sw          = 0;
	m_seq->var.vbus            = 0;

//sub object-----------------------------------------------------------------------------
    app_servo_home_init(&m_seq->home,m_obj,m_axis);
    app_pdtask_module_init(&m_seq->pd_task,m_obj,m_axis);
//function-------------------------------------------------------------------------------
	m_seq->func.fp_seqctrl_module_init = app_seqctrl_module_init;
	m_seq->func.fp_seqctrl_var_init    = app_seqctrl_var_init;
	m_seq->func.fp_seqctrl_isr         = app_seqctrl_isr;
	m_seq->func.fp_seqstop_isr         = app_seqstop_isr;
	m_seq->func.fp_seqctrl_cvt         = app_seqctrl_cvt;

	return SERVO_OK;
}


int16_t app_seqctrl_var_init(struct app_user_seq *m_seq,void *m_obj)
{
	(void)m_obj;

//sub object-----------------------------------------------------------------------------
    m_seq->home.func.fp_servo_home_reset(&m_seq->home);
    m_seq->pd_task.func.fp_pdtask_var_init(&m_seq->pd_task,m_obj);

//variables------------------------------------------------------------------------------
    //m_seq->var.user_mode_ex = m_seq->param.user_mode_tmp;
    m_seq->var.user_mode_in = APP_USER_CTRL_MODE_RSVD;

	std_slope_init(&m_seq->param.v_slope);
	std_slope_init(&m_seq->param.i_slope);
    std_slope_init(&m_seq->param.p_slope);
	


	m_seq->var.spd_cmd      = 0;
	m_seq->var.iq_cmd       = 0;
	m_seq->var.pcmd_delta   = 0;
	m_seq->var.dpcmd        = 0;
	m_seq->var.dtcmd        = 0;
	m_seq->var.vcmd_com     = 0;
	m_seq->var.tcmd_com     = 0;

    m_seq->var.pre_cmd      = 0;
    m_seq->var.pre_ref      = 0;
    m_seq->var.pre_out      = 0;
    m_seq->var.dprecmd      = 0;

	m_seq->var.pos_stop_ref = 0;
	m_seq->var.vel_stop_ref = 0;
	m_seq->var.vmax_ref     = 0;
	m_seq->var.acc_ref      = 0;
	m_seq->var.dec_ref      = 0;
	m_seq->var.pos_update   = SERVO_FALSE;

	m_seq->var.pos_ref_acc  = 0;
	m_seq->var.pos_ref_last = 0;
	m_seq->var.trq_ff_traj  = 0;
	m_seq->var.vel_ff_traj  = 0;
	m_seq->var.pcmd_acc     = 0;
	m_seq->var.pos_err      = 0;
	m_seq->var.pos_demand   = 0;


	m_seq->var.spd_ref      = 0;
	m_seq->var.spd_acc	    = 0;	//pulse/s
	m_seq->var.spd_dec	    = 0;	//pulse/s
	m_seq->var.spd_out      = 0;
	
	m_seq->var.trq_out      = 0;
	m_seq->var.trq_ref      = 0;

	m_seq->var.stop_flag    = 0;
	m_seq->var.abs_spd      = 0;

	m_seq->var.qs_flag      = 0;
	m_seq->var.qs_dec_can_tmp   = 0;

	m_seq->var.pos_reach_flag		= SERVO_FALSE;
	m_seq->var.pos_reach_cnt		= 0;
	//m_seq->var.pos_stop_ref_can_tmp = 0;
	//m_seq->var.vmax_ref_can_tmp     = 0;
	//m_seq->var.vel_stop_ref_can_tmp = 0;
	//m_seq->var.acc_ref_can_tmp      = 0;
	//m_seq->var.dec_ref_can_tmp      = 0;

	m_seq->var.spd_reach_flag  = SERVO_FALSE;
	m_seq->var.spd_reach_cnt   = 0;
	m_seq->var.spd_stop_flag   = SERVO_TRUE;
	m_seq->var.spd_stop_cnt    = 0;
	//m_seq->var.spd_ref_can_tmp = 0;	
	m_seq->var.spd_act         = 0;				

	//m_seq->var.trq_ref_can_tmp = 0;
	//m_seq->var.trq_acc_can_tmp = 0;
	m_seq->var.trq_act         = 0;			
	m_seq->var.cur_act         = 0;			


	m_seq->var.hm_start        = 0;
    m_seq->var.hm_flag         = 0;
	//m_seq->var.hm_spd_can_tmp  = 0;
	//m_seq->var.hm_acc_can_tmp  = 0;
	m_seq->var.hm_acc          = 0;
	m_seq->var.hm_spd_search_sw          = 0;


	//set the pulse that motor has moved before
	//FIXME:Read the encoder position directly regardless of whether it returns to zero
	m_seq->var.pcmd_acc = m_seq->var.pos_act;
	
	//FIXME:set last position reference
	m_seq->var.pos_ref_acc  = m_seq->var.pcmd_acc;
	m_seq->var.pos_ref_last = m_seq->var.pcmd_acc;
	m_seq->var.pos_stop_ref_can_tmp = m_seq->var.pcmd_acc;
    m_seq->var.pos_stop_ref = m_seq->var.pcmd_acc;
	//m_seq->var.pos_ref_acc  = m_seq->var.pos_stop_ref_can_tmp;
	//m_seq->var.pos_ref_last = m_seq->var.pos_stop_ref_can_tmp;


	return SERVO_OK;
}

int16_t app_seqctrl_isr(struct app_user_seq *m_seq,void *m_obj,void *m_task,void *m_state)
{
	int16_t rtn = SERVO_NG;
	int64_t lltmp;
	int64_t lltmp2;
	int32_t ltmp;

	servo_object_t        *p_obj   = (servo_object_t *)m_obj;
	servo_task_t          *p_task  = (servo_task_t   *)m_task;
	servo_state_machine_t *p_state = (servo_state_machine_t *)m_state;
	
	//ANNO:get the control word
	m_seq->var.cw.all = p_state->control_word_temp.all;

    //ANNO:get the user control mode
    m_seq->pd_task.func.fp_pdtask_isr(&m_seq->pd_task,m_obj,m_task,m_state);

	switch (m_seq->param.user_mode) 
	{
		case APP_USER_CTRL_MODE_VS:
			m_seq->param.ctrl_mode = SERVO_CTRL_SPD;
			
			//TODO:Call quick stop function

			//set speed command
			m_seq->var.spd_cmd        = 0;

			//open the ramp
			p_obj->vel.vfil.param.maskflag.bit.RAMP = 0;

			//check the motor speed
			m_seq->var.abs_spd = QABS(p_obj->cur.rsv.mot_spd);
			if(m_seq->var.abs_spd <= m_seq->param.stop_spd_lim)
			{
				m_seq->var.stop_flag = SERVO_TRUE;
			}
			else 
			{
				m_seq->var.stop_flag = SERVO_FALSE;
			}
			
			//mode switch
			if((m_seq->param.user_mode != m_seq->param.user_mode_tmp) &&\
				(SERVO_TRUE == m_seq->var.stop_flag))
			{
				//ANNO:DS402
				USER_SW_CLR_BIT10(p_state->status_word.all);
				USER_SW_CLR_BIT12(p_state->status_word.all);
				USER_SW_CLR_BIT13(p_state->status_word.all);

				switch (m_seq->param.user_mode_tmp) 
				{
					case APP_USER_CTRL_MODE_PP:

						//object reset
						p_obj->pos.func.fp_posctrl_object_reset(&p_obj->pos,m_obj);

						//zero var
						m_seq->func.fp_seqctrl_var_init(m_seq,m_obj);

						//FIXME:set the actual as plan ouput
						p_obj->pos.traj.var.pos_curr = m_seq->var.pos_act * 1.0f;
						
						//close ramp open filter
						p_obj->vel.vfil.param.maskflag.bit.RAMP   = 1;
						p_obj->vel.vfil.param.maskflag.bit.FILTER = 0;
							
						m_seq->param.user_mode = APP_USER_CTRL_MODE_PP;

					break;

					case APP_USER_CTRL_MODE_PV:

						//object reset
						p_obj->pos.func.fp_posctrl_object_reset(&p_obj->pos,m_obj);
						p_obj->vel.func.fp_velctrl_object_reset(&p_obj->vel);

						//zero var
						m_seq->func.fp_seqctrl_var_init(m_seq,m_obj);
						p_task->func.fp_servo_task_var_init(m_task);

						//close ramp open filter
						p_obj->vel.vfil.param.maskflag.bit.RAMP   = 1;
						p_obj->vel.vfil.param.maskflag.bit.FILTER = 0;


							
						m_seq->param.user_mode = APP_USER_CTRL_MODE_PV;

					break;
					
					case APP_USER_CTRL_MODE_TQ:
						//object reset
						p_obj->vel.func.fp_velctrl_object_reset(&p_obj->vel);
						p_obj->cur.func.fp_curctrl_object_reset(&p_obj->cur);

						//zero var
						m_seq->func.fp_seqctrl_var_init(m_seq,m_obj);
						p_task->func.fp_servo_task_var_init(m_task);

						m_seq->param.user_mode = APP_USER_CTRL_MODE_TQ;
					break;	
					case APP_USER_CTRL_MODE_HM:

						//object reset
						p_obj->pos.func.fp_posctrl_object_reset(&p_obj->pos,m_obj);
						p_obj->vel.func.fp_velctrl_object_reset(&p_obj->vel);

						//zero var
						m_seq->func.fp_seqctrl_var_init(m_seq,m_obj);
						
						//close ramp open filter
						p_obj->vel.vfil.param.maskflag.bit.RAMP   = 1;
						p_obj->vel.vfil.param.maskflag.bit.FILTER = 0;
							
						m_seq->param.user_mode = APP_USER_CTRL_MODE_HM;
					break;
					case APP_USER_CTRL_MODE_CSP:

						//object reset
						p_obj->pos.func.fp_posctrl_object_reset(&p_obj->pos,m_obj);
						p_obj->vel.func.fp_velctrl_object_reset(&p_obj->vel);

						//zero var
						m_seq->func.fp_seqctrl_var_init(m_seq,m_obj);
						
						//close ramp open filter
						p_obj->vel.vfil.param.maskflag.bit.RAMP   = 1;
						p_obj->vel.vfil.param.maskflag.bit.FILTER = 0;
						
						m_seq->param.user_mode = APP_USER_CTRL_MODE_CSP;
					break;
					case APP_USER_CTRL_MODE_CSV:
						//object reset
						p_obj->pos.func.fp_posctrl_object_reset(&p_obj->pos,m_obj);
						p_obj->vel.func.fp_velctrl_object_reset(&p_obj->vel);

						//zero var
						m_seq->func.fp_seqctrl_var_init(m_seq,m_obj);
						p_task->func.fp_servo_task_var_init(m_task);

						//close ramp open filter
						p_obj->vel.vfil.param.maskflag.bit.RAMP   = 1;
						p_obj->vel.vfil.param.maskflag.bit.FILTER = 0;


							
						m_seq->param.user_mode = APP_USER_CTRL_MODE_CSV;
					break;

					case APP_USER_CTRL_MODE_CST:
						//object reset
						p_obj->vel.func.fp_velctrl_object_reset(&p_obj->vel);
						p_obj->cur.func.fp_curctrl_object_reset(&p_obj->cur);

						//zero var
						m_seq->func.fp_seqctrl_var_init(m_seq,m_obj);
						p_task->func.fp_servo_task_var_init(m_task);

						m_seq->param.user_mode = APP_USER_CTRL_MODE_CST;
					break;

                    case APP_USER_CTRL_MODE_CSPR:
						//object reset
                        p_obj->pre.func.fp_pre_loop_var_reset(&p_obj->pre);
						p_obj->vel.func.fp_velctrl_object_reset(&p_obj->vel);
						p_obj->cur.func.fp_curctrl_object_reset(&p_obj->cur);
                        p_obj->pos.func.fp_posctrl_object_reset(&p_obj->pos,m_obj);

						//close ramp open filter
						p_obj->vel.vfil.param.maskflag.bit.RAMP   = 1;
						p_obj->vel.vfil.param.maskflag.bit.FILTER = 0;

						//zero var
						m_seq->func.fp_seqctrl_var_init(m_seq,m_obj);
						p_task->func.fp_servo_task_var_init(m_task);

						m_seq->param.user_mode = APP_USER_CTRL_MODE_CSPR;

                    break;
					//TODO:add other control mode
					
					default:

					break;
				}
				
			}


		break;
		case APP_USER_CTRL_MODE_PP:
			
			//set task mode in position control mode
			m_seq->param.ctrl_mode = SERVO_CTRL_POS;

			//pos command source
			switch (m_seq->param.cmd_src) 
			{
				case APP_USER_CMD_SRC_PC:

					//get parameters
					m_seq->var.pos_stop_ref = p_task->pos_stop_ref;
					m_seq->var.vel_stop_ref = p_task->vel_stop_ref;
					m_seq->var.vmax_ref     = p_task->vmax_ref;
					m_seq->var.acc_ref      = p_task->acc_ref;
					m_seq->var.dec_ref      = p_task->dec_ref;
					m_seq->var.pos_update   = p_task->pos_update;

				break;
				case APP_USER_CMD_SRC_EC:
				//FIXME:Can and Ethercat use the same variables
				//break;
				case APP_USER_CMD_SRC_CN:

					//get canopen motion parameters
					m_seq->var.pos_stop_ref = m_seq->var.pos_stop_ref_can_tmp;
					m_seq->var.vel_stop_ref = m_seq->var.vel_stop_ref_can_tmp;
					m_seq->var.vmax_ref     = m_seq->var.vmax_ref_can_tmp;
					m_seq->var.acc_ref      = m_seq->var.acc_ref_can_tmp;
					m_seq->var.dec_ref      = m_seq->var.dec_ref_can_tmp;			

				break;
				case APP_USER_CMD_SRC_MD:

				break;
				
				case APP_USER_CMD_SRC_AN:
				default:
					m_seq->param.cmd_src = APP_USER_CMD_SRC_PC;
				break;
			
			}
			
			
			//ANNO:DS402
			//get the max position command、max profile velocity and limite the velocity
			if(m_seq->param.mask_flag.bits.PLIM == SERVO_FALSE)
			{
				lltmp  = (int64_t)m_seq->param.pos_max_range - (int64_t)m_seq->param.pos_home_offset;
				lltmp2 = (int64_t)m_seq->param.pos_min_range - (int64_t)m_seq->param.pos_home_offset;
				m_seq->var.pos_stop_ref = QSATLMT(m_seq->var.pos_stop_ref,lltmp,lltmp2);
				lltmp  = (int64_t)m_seq->param.pos_soft_max - (int64_t)m_seq->param.pos_home_offset;
				lltmp2 = (int64_t)m_seq->param.pos_soft_min - (int64_t)m_seq->param.pos_home_offset;
				m_seq->var.pos_stop_ref = QSATLMT(m_seq->var.pos_stop_ref,lltmp,lltmp2);
			}
			
			if(m_seq->param.mask_flag.bits.VLIM == SERVO_FALSE)
			{
				lltmp = QMIN(m_seq->param.max_pv,m_seq->param.max_mv);
				m_seq->var.vel_stop_ref = QSATLMT(m_seq->var.vel_stop_ref,lltmp,-lltmp);
				m_seq->var.vmax_ref = QSATLMT(m_seq->var.vmax_ref,lltmp,-lltmp);
			}

			if(m_seq->param.mask_flag.bits.ALIM == SERVO_FALSE)
			{
				lltmp = m_seq->param.max_acc;
				m_seq->var.acc_ref  = QSATLMT(m_seq->var.acc_ref,lltmp,-lltmp);
				lltmp = m_seq->param.max_dec;
				m_seq->var.dec_ref  = QSATLMT(m_seq->var.dec_ref,lltmp,-lltmp);
			}
			
			//check the new point
			if((USER_CW_OMS_GET_BIT0(m_seq->var.cw_last.bits.oms)) == 0 &&\
			   (USER_CW_OMS_GET_BIT0(m_seq->var.cw.bits.oms) == 1))
			{
				//set point acknowledge
				USER_SW_SET_BIT12(p_state->status_word.all);
				m_seq->var.pos_update   = SERVO_TRUE;
			}

			//set status word
			if((USER_CW_OMS_GET_BIT0(m_seq->var.cw.bits.oms) == 0) &&\
			   (m_seq->var.pos_update  == SERVO_FALSE))
			{
				//clear point acknowledge
				USER_SW_CLR_BIT12(p_state->status_word.all);
			}

			//ANNO:DS402
			//planning parameters calculate
			if((m_seq->var.pos_update && (USER_CW_OMS_GET_BIT1(m_seq->var.cw.bits.oms) == 1)) ||\
			   (m_seq->var.pos_update && p_obj->pos.traj.var.finish))
			{

				//int64_t ---> double
				double pos_stop_ref	= (double)((double)m_seq->var.pos_stop_ref *1.0f);		
				double vel_stop_ref	= (double)((double)m_seq->var.vel_stop_ref *1.0f);
				double vmax_ref		= (double)((double)m_seq->var.vmax_ref     *1.0f);
				double acc_ref		= (double)((double)m_seq->var.acc_ref      *1.0f);
				double dec_ref		= (double)((double)m_seq->var.dec_ref      *1.0f);
				

				//ANNO:DS402
				if(USER_CW_OMS_GET_BIT2(m_seq->var.cw.bits.oms) == 1)
				{
					p_obj->pos.traj.var.pos_start = 0.0f;
				}
				else 
				{
					//FIXME: maybe need use the feedback position
					p_obj->pos.traj.var.pos_start = (double)m_seq->var.pcmd_acc *1.0f;//;p_obj->pos.traj.var.pos_curr;
				
				}

				//set current
				p_obj->pos.traj.var.vel_start = (double)m_seq->var.spd_act * 1.0f;
				//reset var and planning
				p_obj->pos.traj.func.var_reset(&p_obj->pos.traj);
				p_obj->pos.traj.param.mode = m_seq->param.motion_mode;
				rtn = p_obj->pos.traj.func.plan(&p_obj->pos.traj,&p_obj->pos.traj.var.pos_start,&pos_stop_ref,\
															&p_obj->pos.traj.var.vel_start,&vel_stop_ref,\
															&vmax_ref,&acc_ref,&dec_ref);
				
				m_seq->var.pos_update			= SERVO_FALSE;
				p_task->pos_update				= SERVO_FALSE;
		
				//update the pos command if the planning success
				if(rtn == SERVO_OK)
				{
					m_seq->var.pos_ref_last = (int64_t)p_obj->pos.traj.var.pos_start;
				}
				
			}

			//position planning
			if(p_obj->pos.traj.var.finish == SERVO_FALSE)  
			{
				p_obj->pos.traj.func.calculate(&p_obj->pos.traj,&m_seq->var.pos_ref_acc,\
																&m_seq->var.vel_ff_traj,\
																&m_seq->var.trq_ff_traj);
			}
			//get delta position reference
			m_seq->var.pcmd_delta   = m_seq->var.pos_ref_acc - m_seq->var.pos_ref_last;
			m_seq->var.pos_ref_last = m_seq->var.pos_ref_acc;

			//DONE:add the I/O limit
#if 0
			if(m_seq->param.mask_flag.bits.IOLIM == SERVO_FALSE)
			{
				
				if(p_obj->io.var.plim_flag == SERVO_TRUE)//positive 
				{
					if(m_seq->var.pcmd_delta > 0)
					{
						//DONE:add slope
						m_seq->var.dpcmd = std_ramp_filter(0,m_seq->var.dpcmd,m_seq->param.pos_delta);
					}
					else 
					{
						m_seq->var.dpcmd = m_seq->var.pcmd_delta;
					}
				}
				else if(p_obj->io.var.nlim_flag == SERVO_TRUE)//negative
				{
					if(m_seq->var.pcmd_delta < 0)
					{
						//DONE:add slope
						m_seq->var.dpcmd = std_ramp_filter(0,m_seq->var.dpcmd,m_seq->param.pos_delta);
					}
					else 
					{
						m_seq->var.dpcmd = m_seq->var.pcmd_delta;
					}
				}
				else 
				{
					m_seq->var.dpcmd = m_seq->var.pcmd_delta;
				}
			}
			else 
			{
				m_seq->var.dpcmd = m_seq->var.pcmd_delta;
			}
#endif
			if(m_seq->param.mask_flag.bits.IOLIM == SERVO_FALSE)
			{
                
                if(m_seq->param.mask_flag.bits.IOLIMMOD == SERVO_FALSE)
                {
                    //mode 0
    				if(p_obj->io.var.plim_flag == SERVO_TRUE)//positive 
    				{
    					if(m_seq->var.pcmd_delta > 0)
    					{
    						//DONE: slope
    						m_seq->var.dpcmd = std_ramp_filter(0,m_seq->var.dpcmd,m_seq->param.pos_delta);
    					}
    					else 
    					{
    						if(m_seq->var.pos_ref_acc < m_seq->var.pcmd_acc)
    						{
    							m_seq->var.dpcmd = m_seq->var.pos_ref_acc - m_seq->var.pcmd_acc;
    						}
    						else 
    						{
    							m_seq->var.dpcmd = 0;
    						}
    					}
    				}
    				else if(p_obj->io.var.nlim_flag == SERVO_TRUE)//negative
    				{
    					if(m_seq->var.pcmd_delta < 0)
    					{
    						//DONE: slope
    						m_seq->var.dpcmd = std_ramp_filter(0,m_seq->var.dpcmd,m_seq->param.pos_delta);
    					}
    					else 
    					{
    						if(m_seq->var.pos_ref_acc > m_seq->var.pcmd_acc)
    						{
    							m_seq->var.dpcmd = m_seq->var.pos_ref_acc - m_seq->var.pcmd_acc;
    						}
    						else 
    						{
    							m_seq->var.dpcmd = 0;
    						}
    					}
    				}
    				else 
    				{
    					m_seq->var.dpcmd = m_seq->var.pcmd_delta;
    				}
                }
                else //mode 1
                {
                    if(p_obj->io.var.plim_flag == SERVO_TRUE)//positive 
    				{
    					if(m_seq->var.pcmd_delta > 0)
    					{
    						//DONE: slope
    						m_seq->var.dpcmd = std_ramp_filter(0,m_seq->var.dpcmd,m_seq->param.pos_delta);
    					}
    					else 
    					{
                            m_seq->var.dpcmd = m_seq->var.pcmd_delta;
    					}
    				}
                    else if(p_obj->io.var.nlim_flag == SERVO_TRUE)//negative
                    {
                        if(m_seq->var.pcmd_delta < 0)
                        {
                            //DONE: slope
                            m_seq->var.dpcmd = std_ramp_filter(0,m_seq->var.dpcmd,m_seq->param.pos_delta);
                        }
                        else 
                        {
     
                            m_seq->var.dpcmd = m_seq->var.pcmd_delta;
                      
                        }
                    }
                    else 
                    {
                        m_seq->var.dpcmd = m_seq->var.pcmd_delta;
                    }
                }
			}
			else 
			{
				m_seq->var.dpcmd = m_seq->var.pcmd_delta;
			}

			//Position command accumulation
			m_seq->var.pcmd_acc     = m_seq->var.pcmd_acc + m_seq->var.dpcmd;

			//judge the position command is completed
			if(m_seq->var.pcmd_delta != 0)
			{
				m_seq->var.pos_reach_flag = SERVO_FALSE;
				m_seq->var.pos_reach_cnt  = 0;
			}
			else if(m_seq->var.pos_reach_flag == SERVO_FALSE)
			{
				//FIXME:add Placement error and speed ilmitation
				lltmp = QABS(p_obj->pos.ctrl.perro);
				if(lltmp <= m_seq->param.pos_window)
				{
					m_seq->var.pos_reach_cnt++;
					if(m_seq->var.pos_reach_cnt >= m_seq->param.pos_win_time)
					{
						m_seq->var.pos_reach_flag = SERVO_TRUE;
						m_seq->var.pos_reach_cnt  = 0;
					}
				}
			}
			else 
			{
				;
			}
			
			//ANNO:DS402
			//Set status word
			if(m_seq->var.pos_reach_flag == SERVO_TRUE)
			{
				USER_SW_SET_BIT10(p_state->status_word.all);
			}
			else 
			{
				USER_SW_CLR_BIT10(p_state->status_word.all);
			}
			
			//user mode switch
			if(m_seq->param.user_mode != m_seq->param.user_mode_tmp)
			{
				//ANNO:DS402
				USER_SW_CLR_BIT10(p_state->status_word.all);
				USER_SW_CLR_BIT12(p_state->status_word.all);
				USER_SW_CLR_BIT13(p_state->status_word.all);

				//get into speed stop mode
				for (int16_t i = 0; i < SERVO_VCMD_FILTER_LEVELS; i++) 
				{
					p_obj->vel.vfil.var[i].in = p_obj->cur.rsv.mot_spd;
					p_obj->vel.vfil.var[i].out = p_obj->cur.rsv.mot_spd;
				}
				p_obj->vel.vfil.ramp_out = p_obj->cur.rsv.mot_spd;
				
				m_seq->var.stop_flag = SERVO_FALSE;
				m_seq->param.user_mode = APP_USER_CTRL_MODE_VS;

			}

		break;

		case APP_USER_CTRL_MODE_PV:
			//DONE:add code for profile velocity control

			//set task mode in position control mode
			m_seq->param.ctrl_mode = SERVO_CTRL_SPD;

			//pos command source
			switch (m_seq->param.cmd_src) 
			{
				case APP_USER_CMD_SRC_PC:

					//get command
					m_seq->var.spd_ref = std_mulgain30(p_task->spd_ref,m_seq->param.kpu_to_vcmd);

				break;
				//FIXME:Can and Ethercat use the same variables
				case APP_USER_CMD_SRC_EC:
				case APP_USER_CMD_SRC_CN:

					m_seq->var.spd_ref = m_seq->var.spd_ref_can_tmp + m_seq->var.spd_offset_can_tmp;
					m_seq->var.spd_acc = m_seq->var.acc_ref_can_tmp;
					m_seq->var.spd_dec = m_seq->var.dec_ref_can_tmp;

				break;
				case APP_USER_CMD_SRC_MD:
					//TODO:add code
				break;
				
				case APP_USER_CMD_SRC_AN:
				default:
					m_seq->param.cmd_src = APP_USER_CMD_SRC_PC;
				break;
			
			}

			//ANNO:DS402 limitation for parameters
			//get the max profile velocity and limite the velocity
			if(m_seq->param.mask_flag.bits.VLIM == SERVO_FALSE)
			{
				lltmp = QMIN(m_seq->param.max_pv,m_seq->param.max_mv);
				m_seq->var.spd_ref = QSATLMT(m_seq->var.spd_ref,lltmp,-lltmp);
			}

			if(m_seq->param.mask_flag.bits.ALIM == SERVO_FALSE)
			{
				lltmp = m_seq->param.max_acc;
				m_seq->var.spd_acc  = QSATLMT(m_seq->var.spd_acc,lltmp,-lltmp);
				lltmp = m_seq->param.max_dec;
				m_seq->var.spd_dec  = QSATLMT(m_seq->var.spd_dec,lltmp,-lltmp);
			}

			//speed acceleration and deceleration slope
			//FIXME :QABS and Determines whether symbol bits are the same
			if(QABS(m_seq->var.spd_ref) > QABS(m_seq->var.spd_out) &&\
				(((m_seq->var.spd_ref & (0x80000000))^(m_seq->var.spd_out & 0x80000000)) == 0))
			{
				//acc
				//m_seq->var.spd_cmd = std_ramp_filter(m_seq->var.spd_ref,m_seq->var.spd_cmd,m_seq->var.spd_acc);
				std_slope_update(m_seq->var.spd_acc,m_seq->param.fre,&m_seq->param.v_slope);
			}
			else 
			{
				//dec
				//m_seq->var.spd_cmd = std_ramp_filter(m_seq->var.spd_ref,m_seq->var.spd_cmd,m_seq->var.spd_dec);
				std_slope_update(m_seq->var.spd_dec,m_seq->param.fre,&m_seq->param.v_slope);
			}

			m_seq->var.spd_out = std_slope_filter(m_seq->var.spd_ref,&m_seq->param.v_slope);

			m_seq->var.spd_cmd = std_mulgain30(m_seq->var.spd_out,m_seq->param.kvcmd_to_pu);

			//DONE:add the I/O limit
			if(m_seq->param.mask_flag.bits.IOLIM == SERVO_FALSE)
			{
				
				if(p_obj->io.var.plim_flag == SERVO_TRUE)//positive 
				{
					if(m_seq->var.spd_cmd > 0)
					{
						//DONE:add slope
						m_seq->var.dvcmd = std_ramp_filter(0,m_seq->var.dvcmd,m_seq->param.vel_delta);
					}
					else 
					{
						m_seq->var.dvcmd = m_seq->var.spd_cmd;
					}
				}
				else if(p_obj->io.var.nlim_flag == SERVO_TRUE)//negative
				{
					if(m_seq->var.spd_cmd < 0)
					{
						//DONE:add slope
						m_seq->var.dvcmd = std_ramp_filter(0,m_seq->var.dvcmd,m_seq->param.vel_delta);
					}
					else 
					{
						m_seq->var.dvcmd = m_seq->var.spd_cmd;
					}
				}
				else 
				{
					m_seq->var.dvcmd = m_seq->var.spd_cmd;
				}
			}
			else 
			{
				m_seq->var.dvcmd = m_seq->var.spd_cmd;
			}
			
			//ANNO:DS402
			//judge the velocity command is completed
			ltmp = m_seq->var.spd_out - m_seq->var.spd_ref;
			if(ltmp != 0)
			{
				m_seq->var.spd_reach_flag = SERVO_FALSE;
				m_seq->var.spd_reach_cnt  = 0;
			}
			else if(m_seq->var.spd_reach_flag == SERVO_FALSE)
			{
				//FIXME:add peed error
				ltmp = QABS(p_obj->vel.ctrl.spd_err);
				p_obj->pos.egear_in.func.fp_vfb_rvscnv(&p_obj->pos.egear_in,&ltmp,&ltmp);
				p_obj->pos.egear_ex.func.fp_vfb_rvscnv(&p_obj->pos.egear_ex,&ltmp,&ltmp);
				ltmp = std_mulgain30(ltmp, m_seq->param.kpu_to_vcmd);
				if(ltmp <= m_seq->param.vel_window)
				{
					m_seq->var.spd_reach_cnt++;
					if(m_seq->var.spd_reach_cnt >= m_seq->param.vel_win_time)
					{
						m_seq->var.spd_reach_flag = SERVO_TRUE;
						m_seq->var.spd_reach_cnt  = 0;
					}
				}
			}
			else 
			{
				;
			}
			
			//ANNO:DS402
			//speed threshold Used to determine whether the motor is stopped
			ltmp = m_seq->var.spd_act;

			if((ltmp > m_seq->param.vel_threshold) && (m_seq->var.spd_stop_flag == SERVO_TRUE))
			{
				m_seq->var.spd_stop_cnt++;
				if(m_seq->var.spd_stop_cnt >= m_seq->param.vel_thd_time)
				{
					m_seq->var.spd_stop_flag = SERVO_FALSE;
					m_seq->var.spd_stop_cnt = 0;
				}
			}
			else if ((ltmp < m_seq->param.vel_threshold) && (m_seq->var.spd_stop_flag == SERVO_FALSE))
			{
				m_seq->var.spd_stop_cnt++;
				if(m_seq->var.spd_stop_cnt >= m_seq->param.vel_thd_time)
				{
					m_seq->var.spd_stop_flag = SERVO_TRUE;
					m_seq->var.spd_stop_cnt = 0;
				}
			}
			else 
			{
				m_seq->var.spd_stop_cnt = 0;
			}

			//ANNO:DS402
			//Set status word
			if(m_seq->var.spd_reach_flag == SERVO_TRUE)
			{
				USER_SW_SET_BIT10(p_state->status_word.all);
			}
			else 
			{
				USER_SW_CLR_BIT10(p_state->status_word.all);
			}

			//set status word
			if(m_seq->var.spd_stop_flag == SERVO_TRUE)
			{
				USER_SW_SET_BIT12(p_state->status_word.all);
			}
			else 
			{
				USER_SW_CLR_BIT12(p_state->status_word.all);
			}

			//user mode switch
			if(m_seq->param.user_mode != m_seq->param.user_mode_tmp)
			{
				//ANNO:DS402
				USER_SW_CLR_BIT10(p_state->status_word.all);
				USER_SW_CLR_BIT12(p_state->status_word.all);
				USER_SW_CLR_BIT13(p_state->status_word.all);

				//get into speed stop mode
				m_seq->var.stop_flag = SERVO_FALSE;
				m_seq->param.user_mode = APP_USER_CTRL_MODE_VS;
			}


		break;

		case APP_USER_CTRL_MODE_TQ:
			//DONE:add code for profile torque control

			//set task mode in position control mode
			m_seq->param.ctrl_mode = SERVO_CTRL_TRQ;

			//pos command source
			switch (m_seq->param.cmd_src) 
			{
				case APP_USER_CMD_SRC_PC:

					//get command
					m_seq->var.trq_ref = std_mulgain30(p_task->iq_ref, m_seq->param.kpu_to_icmd);

				break;

				//FIXME:Canopen and Ethercat use the same variables
				case APP_USER_CMD_SRC_EC:
				case APP_USER_CMD_SRC_CN:

					m_seq->var.trq_ref = m_seq->var.trq_ref_can_tmp + m_seq->var.trq_offset_can_tmp;
					m_seq->param.trq_slope = m_seq->var.trq_acc_can_tmp;

				break;
				case APP_USER_CMD_SRC_MD:

				break;
				
				case APP_USER_CMD_SRC_AN:
				default:
					m_seq->param.cmd_src = APP_USER_CMD_SRC_PC;
				break;
			
			}

			//limitation
			if(m_seq->param.mask_flag.bits.ALIM == SERVO_FALSE)
			{
				lltmp = m_seq->param.trq_max;
				m_seq->var.trq_ref =  QSATLMT(m_seq->var.trq_ref,lltmp,-lltmp);
			}

			//torque slope		
			std_slope_update(m_seq->param.trq_slope, m_seq->param.fre, &m_seq->param.i_slope);
			m_seq->var.trq_out = std_slope_filter(m_seq->var.trq_ref, &m_seq->param.i_slope);

			m_seq->var.iq_cmd  = std_mulgain30(m_seq->var.trq_out, m_seq->param.kicmd_to_pu);


			//DONE:add the I/O limit
			if(m_seq->param.mask_flag.bits.IOLIM == SERVO_FALSE)
			{
				
				if(p_obj->io.var.plim_flag == SERVO_TRUE)//positive 
				{
					if(m_seq->var.iq_cmd > 0)
					{
						//DONE:add slope
						m_seq->var.dtcmd = std_ramp_filter(0,m_seq->var.dtcmd,m_seq->param.trq_delta);
					}
					else 
					{
						m_seq->var.dtcmd = m_seq->var.iq_cmd;
					}
				}
				else if(p_obj->io.var.nlim_flag == SERVO_TRUE)//negative
				{
					if(m_seq->var.iq_cmd < 0)
					{
						//DONE:add slope
						m_seq->var.iq_cmd = std_ramp_filter(0,m_seq->var.iq_cmd,m_seq->param.trq_delta);
					}
					else 
					{
						m_seq->var.dtcmd = m_seq->var.iq_cmd;
					}
				}
				else 
				{
					m_seq->var.dtcmd = m_seq->var.iq_cmd;;
				}
			}
			else 
			{
				m_seq->var.dtcmd = m_seq->var.iq_cmd;
			}



			m_seq->var.dtcmd = QSATLMT(m_seq->var.dtcmd,32767,-32767);


			//judge the torque command is completed
			lltmp = QABS(m_seq->var.trq_out - m_seq->var.trq_ref);
			if(lltmp <= 1)
			{
				USER_SW_SET_BIT10(p_state->status_word.all);
			}
			else
			{
				USER_SW_CLR_BIT10(p_state->status_word.all);
			}
			
			//user mode switch
			if(m_seq->param.user_mode != m_seq->param.user_mode_tmp)
			{
				//ANNO:DS402
				USER_SW_CLR_BIT10(p_state->status_word.all);
				USER_SW_CLR_BIT12(p_state->status_word.all);
				USER_SW_CLR_BIT13(p_state->status_word.all);

				//get into speed stop mode
				m_seq->var.stop_flag = SERVO_FALSE;
				m_seq->param.user_mode = APP_USER_CTRL_MODE_VS;
				p_obj->vel.func.fp_velctrl_object_reset(&p_obj->vel);
				
				//velocity loop integral variable relocation
				//-->set the torque command as velocity loop integral output 
				lltmp = ((int64_t)m_seq->var.dtcmd << 25)/(int64_t)15000;
				p_obj->vel.ctrl.iu[1] = QSATLMT(lltmp,0x2000000,-0x2000000);
								
			}

		break;

		case APP_USER_CTRL_MODE_HM:
			//set task mode in position control mode
			m_seq->param.ctrl_mode = SERVO_CTRL_POS;

			//pos command source
			switch (m_seq->param.cmd_src) 
			{
				case APP_USER_CMD_SRC_PC:

					//get parameters

				break;
				case APP_USER_CMD_SRC_EC:
				case APP_USER_CMD_SRC_CN:

					//TODO:Get canopen motion parameters
					m_seq->var.hm_spd_search_sw  = m_seq->var.hm_spd_search_sw_can_tmp;
                    m_seq->var.hm_spd_search_inx = m_seq->var.hm_spd_search_inx_can_tmp;
					m_seq->var.hm_acc            = m_seq->var.hm_acc_can_tmp;		

				break;
				case APP_USER_CMD_SRC_MD:

				break;
				
				case APP_USER_CMD_SRC_AN:
				default:
					m_seq->param.cmd_src = APP_USER_CMD_SRC_PC;
				break;
			
			}
			
			//ANNO:DS402
			//check home start flag
  			if((USER_CW_OMS_GET_BIT0(m_seq->var.cw_last.bits.oms)) == 0 &&\
			   (USER_CW_OMS_GET_BIT0(m_seq->var.cw.bits.oms) == 1))
			{
				m_seq->var.hm_start = SERVO_TRUE;
                m_seq->var.hm_flag  = SERVO_FALSE;
                
                //reset module
                m_seq->home.func.fp_servo_home_reset(&m_seq->home);

			}

            if(m_seq->var.hm_start == SERVO_TRUE)
			{
                //TODO:ADD servo home method

                m_seq->home.func.fp_servo_search_home(&m_seq->home,m_obj,&m_seq->var.dpcmd);
                

                if(m_seq->home.var.home_finish  == SERVO_TRUE)
                {
                    m_seq->var.dpcmd    = 0;

                    m_seq->var.hm_start = SERVO_FALSE;
                    m_seq->var.hm_flag  = SERVO_TRUE;

                    m_seq->param.hm_enc_mul = m_seq->home.var.hm_enc_mul;
                    m_seq->param.hm_enc_sig = m_seq->home.var.hm_enc_sig;

                    m_seq->var.pos_acc_offset = m_seq->home.var.home_acc_offset;
                    m_seq->var.pos_act = p_obj->cur.rsv.acc_enc_fb2 - m_seq->var.pos_acc_offset + m_seq->param.pos_home_offset;
                    
                    //store home pos
                    sev_param_write32(OBJ_MEM_201B_19_ADDR, (uint32_t *)&p_obj->seq.param.hm_enc_mul, p_obj->cur.param.axis_num);
                    sev_param_write32(OBJ_MEM_201B_1A_ADDR, (uint32_t *)&p_obj->seq.param.hm_enc_sig, p_obj->cur.param.axis_num);

                    //ANNO:DS402
                    USER_SW_SET_BIT10(p_state->status_word.all);
                    USER_SW_SET_BIT12(p_state->status_word.all);
                }
			}
            else 
            {
                //DONE:set pos command
                m_seq->var.dpcmd = 0;
            }

            m_seq->var.pos_ref_acc += m_seq->var.dpcmd;



			//user mode switch
			if(m_seq->param.user_mode != m_seq->param.user_mode_tmp)
			{
				//ANNO:DS402
				USER_SW_CLR_BIT10(p_state->status_word.all);
				USER_SW_CLR_BIT12(p_state->status_word.all);
				USER_SW_CLR_BIT13(p_state->status_word.all);

				//get into speed stop mode
				for (int16_t i = 0; i < SERVO_VCMD_FILTER_LEVELS; i++) 
				{
					p_obj->vel.vfil.var[i].in = p_obj->cur.rsv.mot_spd;
					p_obj->vel.vfil.var[i].out = p_obj->cur.rsv.mot_spd;
				}
				p_obj->vel.vfil.ramp_out = p_obj->cur.rsv.mot_spd;
				
				m_seq->var.stop_flag = SERVO_FALSE;
				m_seq->param.user_mode = APP_USER_CTRL_MODE_VS;
			}

		break;

		case APP_USER_CTRL_MODE_CSP:
			//set task mode in position control mode
			m_seq->param.ctrl_mode = SERVO_CTRL_POS;

			//pos command source
			switch (m_seq->param.cmd_src) 
			{
				//FIXME:Can and Ethercat use the same variables
				case APP_USER_CMD_SRC_EC:
				case APP_USER_CMD_SRC_CN:

					//get canopen motion parameters
					m_seq->var.pos_stop_ref = m_seq->var.pos_stop_ref_can_tmp + m_seq->var.pos_offset_can_tmp;	

				break;
                case APP_USER_CMD_SRC_PL:
                    
                    //get pulse input from driver
                    //hal_pulin_get_delta_pulse(gdev_group.p_pulin1,&ltmp);
                    ltmp = 0;
                    m_seq->var.pos_stop_ref += ltmp;

                break;
				case APP_USER_CMD_SRC_MD:
				case APP_USER_CMD_SRC_AN:
				case APP_USER_CMD_SRC_PC:
				default:
					m_seq->param.cmd_src = APP_USER_CMD_SRC_PC;
				break;
			}

			//limitation
			if(m_seq->param.mask_flag.bits.PLIM == SERVO_FALSE)
			{
				lltmp  = (int64_t)m_seq->param.pos_max_range - (int64_t)m_seq->param.pos_home_offset;
				lltmp2 = (int64_t)m_seq->param.pos_min_range - (int64_t)m_seq->param.pos_home_offset;
				m_seq->var.pos_stop_ref = QSATLMT(m_seq->var.pos_stop_ref,lltmp,lltmp2);
				lltmp  = (int64_t)m_seq->param.pos_soft_max - (int64_t)m_seq->param.pos_home_offset;
				lltmp2 = (int64_t)m_seq->param.pos_soft_min - (int64_t)m_seq->param.pos_home_offset;
				m_seq->var.pos_stop_ref = QSATLMT(m_seq->var.pos_stop_ref,lltmp,lltmp2);
			}

			//DONE:command reference
			m_seq->var.pos_ref_acc  = (int64_t)m_seq->var.pos_stop_ref;
            
			//get delta position reference
			m_seq->var.pcmd_delta   = m_seq->var.pos_ref_acc - m_seq->var.pos_ref_last;
			m_seq->var.pos_ref_last = m_seq->var.pos_ref_acc;

			//DONE:add the I/O limit
			if(m_seq->param.mask_flag.bits.IOLIM == SERVO_FALSE)
			{
                
                if(m_seq->param.mask_flag.bits.IOLIMMOD == SERVO_FALSE)
                {
                    //mode 0
    				if(p_obj->io.var.plim_flag == SERVO_TRUE)//positive 
    				{
    					if(m_seq->var.pcmd_delta > 0)
    					{
    						//DONE: slope
    						m_seq->var.dpcmd = std_ramp_filter(0,m_seq->var.dpcmd,m_seq->param.pos_delta);
    					}
    					else 
    					{
    						if(m_seq->var.pos_ref_acc < m_seq->var.pcmd_acc)
    						{
    							m_seq->var.dpcmd = m_seq->var.pos_ref_acc - m_seq->var.pcmd_acc;
    						}
    						else 
    						{
    							m_seq->var.dpcmd = 0;
    						}
    					}
    				}
    				else if(p_obj->io.var.nlim_flag == SERVO_TRUE)//negative
    				{
    					if(m_seq->var.pcmd_delta < 0)
    					{
    						//DONE: slope
    						m_seq->var.dpcmd = std_ramp_filter(0,m_seq->var.dpcmd,m_seq->param.pos_delta);
    					}
    					else 
    					{
    						if(m_seq->var.pos_ref_acc > m_seq->var.pcmd_acc)
    						{
    							m_seq->var.dpcmd = m_seq->var.pos_ref_acc - m_seq->var.pcmd_acc;
    						}
    						else 
    						{
    							m_seq->var.dpcmd = 0;
    						}
    					}
    				}
    				else 
    				{
    					m_seq->var.dpcmd = m_seq->var.pcmd_delta;
    				}
                }
                else //mode 1
                {
                    if(p_obj->io.var.plim_flag == SERVO_TRUE)//positive 
    				{
    					if(m_seq->var.pcmd_delta > 0)
    					{
    						//DONE: slope
    						m_seq->var.dpcmd = std_ramp_filter(0,m_seq->var.dpcmd,m_seq->param.pos_delta);
    					}
    					else 
    					{
                            m_seq->var.dpcmd = m_seq->var.pcmd_delta;
    					}
    				}
                    else if(p_obj->io.var.nlim_flag == SERVO_TRUE)//negative
                    {
                        if(m_seq->var.pcmd_delta < 0)
                        {
                            //DONE: slope
                            m_seq->var.dpcmd = std_ramp_filter(0,m_seq->var.dpcmd,m_seq->param.pos_delta);
                        }
                        else 
                        {
     
                            m_seq->var.dpcmd = m_seq->var.pcmd_delta;
                      
                        }
                    }
                    else 
                    {
                        m_seq->var.dpcmd = m_seq->var.pcmd_delta;
                    }
                }
			}
			else 
			{
				m_seq->var.dpcmd = m_seq->var.pcmd_delta;
			}

			m_seq->var.pcmd_acc     = m_seq->var.pcmd_acc + m_seq->var.dpcmd;

			//user mode switch
			if(m_seq->param.user_mode != m_seq->param.user_mode_tmp)
			{
				//ANNO:DS402
				USER_SW_CLR_BIT10(p_state->status_word.all);
				USER_SW_CLR_BIT12(p_state->status_word.all);
				USER_SW_CLR_BIT13(p_state->status_word.all);

				//get into speed stop mode
				for (int16_t i = 0; i < SERVO_VCMD_FILTER_LEVELS; i++) 
				{
					p_obj->vel.vfil.var[i].in = p_obj->cur.rsv.mot_spd;
					p_obj->vel.vfil.var[i].out = p_obj->cur.rsv.mot_spd;
				}
				p_obj->vel.vfil.ramp_out = p_obj->cur.rsv.mot_spd;
				
				//get into speed stop mode
				m_seq->var.stop_flag = SERVO_FALSE;
				m_seq->param.user_mode = APP_USER_CTRL_MODE_VS;
			}

		break;

		case APP_USER_CTRL_MODE_CSV:
			//set task mode in speed control mode
			m_seq->param.ctrl_mode = SERVO_CTRL_SPD;

			//pos command source
			switch (m_seq->param.cmd_src) 
			{
				//FIXME:Canopen and Ethercat use the same variables
				case APP_USER_CMD_SRC_EC:
				case APP_USER_CMD_SRC_CN:
					m_seq->var.spd_ref = m_seq->var.spd_ref_can_tmp + m_seq->var.spd_offset_can_tmp;

				break;
				case APP_USER_CMD_SRC_AN:
					//TODO:add analog handle
				break;
				case APP_USER_CMD_SRC_MD:
				case APP_USER_CMD_SRC_PC:
				default:
					m_seq->param.cmd_src = APP_USER_CMD_SRC_PC;
				break;
			
			}

			
			//TODO:add code for command handle
			//limite the velocity
			if(m_seq->param.mask_flag.bits.VLIM == SERVO_FALSE)
			{
				lltmp = m_seq->param.max_mv;
				m_seq->var.spd_ref = QSATLMT(m_seq->var.spd_ref,lltmp,-lltmp);
			}

			m_seq->var.spd_out = m_seq->var.spd_ref;
			m_seq->var.spd_cmd = std_mulgain30(m_seq->var.spd_out,m_seq->param.kvcmd_to_pu);

			//DONE:add the I/O limit
			if(m_seq->param.mask_flag.bits.IOLIM == SERVO_FALSE)
			{
				
				if(p_obj->io.var.plim_flag == SERVO_TRUE)//positive 
				{
					if(m_seq->var.spd_cmd > 0)
					{
						//DONE:add slope
						m_seq->var.dvcmd = std_ramp_filter(0,m_seq->var.dvcmd,m_seq->param.vel_delta);
					}
					else 
					{
						m_seq->var.dvcmd = m_seq->var.spd_cmd;
					}
				}
				else if(p_obj->io.var.nlim_flag == SERVO_TRUE)//negative
				{
					if(m_seq->var.spd_cmd > 0)
					{
						//DONE:add slope
						m_seq->var.dvcmd = std_ramp_filter(0,m_seq->var.dvcmd,m_seq->param.vel_delta);
					}
					else 
					{
						m_seq->var.dvcmd = m_seq->var.spd_cmd;
					}
				}
				else 
				{
					m_seq->var.dvcmd = m_seq->var.spd_cmd;
				}
			}
			else 
			{
				m_seq->var.dvcmd = m_seq->var.spd_cmd;
			}

			//user mode switch
			if(m_seq->param.user_mode != m_seq->param.user_mode_tmp)
			{
				//ANNO:DS402
				USER_SW_CLR_BIT10(p_state->status_word.all);
				USER_SW_CLR_BIT12(p_state->status_word.all);
				USER_SW_CLR_BIT13(p_state->status_word.all);

				//get into speed stop mode
				m_seq->var.stop_flag = SERVO_FALSE;
				m_seq->param.user_mode = APP_USER_CTRL_MODE_VS;
			}
		break;
		case APP_USER_CTRL_MODE_CST:
			//set task mode in current control mode
			m_seq->param.ctrl_mode = SERVO_CTRL_TRQ;

			//pos command source
			switch (m_seq->param.cmd_src) 
			{
				
				//FIXME:Canopen and Ethercat use the same variables
				case APP_USER_CMD_SRC_EC:
				case APP_USER_CMD_SRC_CN:

					m_seq->var.trq_ref = m_seq->var.trq_ref_can_tmp + m_seq->var.trq_offset_can_tmp;

				break;
				case APP_USER_CMD_SRC_AN:
					//TODO:add analog
				break;
				case APP_USER_CMD_SRC_MD:
				case APP_USER_CMD_SRC_PC:
				default:
					m_seq->param.cmd_src = APP_USER_CMD_SRC_PC;
				break;
			
			}


			//TODO:add code for command handle
			//limitation
			if(m_seq->param.mask_flag.bits.ALIM == SERVO_FALSE)
			{
				lltmp = m_seq->param.trq_max;
				m_seq->var.trq_ref =  QSATLMT(m_seq->var.trq_ref,lltmp,-lltmp);
			}
			
			//set the torque command
			m_seq->var.trq_out = m_seq->var.trq_ref;
			m_seq->var.iq_cmd  = std_mulgain30(m_seq->var.trq_out, m_seq->param.kicmd_to_pu);

			//DONE:add the I/O limit
			if(m_seq->param.mask_flag.bits.IOLIM == SERVO_FALSE)
			{
				
				if(p_obj->io.var.plim_flag == SERVO_TRUE)//positive 
				{
					if(m_seq->var.iq_cmd > 0)
					{
						//DONE:add slope
						m_seq->var.dtcmd = std_ramp_filter(0,m_seq->var.dtcmd,m_seq->param.trq_delta);
					}
					else 
					{
						m_seq->var.dtcmd = m_seq->var.iq_cmd;
					}
				}
				else if(p_obj->io.var.nlim_flag == SERVO_TRUE)//negative
				{
					if(m_seq->var.iq_cmd < 0)
					{
						//DONE:add slope
						m_seq->var.dtcmd = std_ramp_filter(0,m_seq->var.dtcmd,m_seq->param.trq_delta);
					}
					else 
					{
						m_seq->var.dtcmd = m_seq->var.iq_cmd;
					}
				}
				else 
				{
					m_seq->var.dtcmd = m_seq->var.iq_cmd;
				}
			}
			else 
			{
				m_seq->var.dtcmd = m_seq->var.iq_cmd;
			}

			m_seq->var.dtcmd = QSATLMT(m_seq->var.dtcmd,32767,-32767);


			//user mode switch
			if(m_seq->param.user_mode != m_seq->param.user_mode_tmp)
			{
				//ANNO:DS402
				USER_SW_CLR_BIT10(p_state->status_word.all);
				USER_SW_CLR_BIT12(p_state->status_word.all);
				USER_SW_CLR_BIT13(p_state->status_word.all);

				//get into speed stop mode
				m_seq->var.stop_flag = SERVO_FALSE;
				m_seq->param.user_mode = APP_USER_CTRL_MODE_VS;
				p_obj->vel.func.fp_velctrl_object_reset(&p_obj->vel);
				
				//velocity loop integral variable relocation
				//-->set the torque command as velocity loop integral output 
				lltmp = ((int64_t)m_seq->var.dtcmd << 25)/(int64_t)15000;
				p_obj->vel.ctrl.iu[1] = QSATLMT(lltmp,0x2000000,-0x2000000);
								
			}
		break;
        
        case APP_USER_CTRL_MODE_CSPR:
            //set task mode in pressure control mode
			m_seq->param.ctrl_mode = SERVO_CTRL_PRE;

			//pos command source & pre command source
			switch (m_seq->param.cmd_src) 
			{
				//FIXME:Can and Ethercat use the same variables
				case APP_USER_CMD_SRC_EC:
				case APP_USER_CMD_SRC_CN:

					//get canopen motion parameters
                    m_seq->var.pre_ref = m_seq->var.trq_ref_can_tmp + m_seq->var.trq_offset_can_tmp;

				break;

                case APP_USER_CMD_SRC_PL:
				case APP_USER_CMD_SRC_MD:
				case APP_USER_CMD_SRC_AN:
				case APP_USER_CMD_SRC_PC:
				default:
					m_seq->param.cmd_src = APP_USER_CMD_SRC_PC;
				break;
			}

            //get pressure command 
            m_seq->var.pre_out      = QSATLMT(m_seq->var.pre_ref, 1000, -1000);
            m_seq->var.pre_cmd      = ((int64_t)m_seq->var.pre_out * (int64_t)Q24(1)) / 1000; 

			//DONE:add the I/O limit
			if(m_seq->param.mask_flag.bits.IOLIM == SERVO_FALSE)
			{
                //pre
                if(p_obj->io.var.plim_flag == SERVO_TRUE)//positive 
				{
					if(m_seq->var.pre_cmd > 0)
					{
						//DONE:add slope
						m_seq->var.dprecmd = std_ramp_filter(0,m_seq->var.dprecmd,m_seq->param.vel_delta);
					}
					else 
					{
						m_seq->var.dprecmd = m_seq->var.pre_cmd;
					}
				}
                else if(p_obj->io.var.nlim_flag == SERVO_TRUE)//negative
				{
					if(m_seq->var.pre_cmd < 0)
					{
						//DONE:add slope
						m_seq->var.dprecmd = std_ramp_filter(0,m_seq->var.dprecmd,m_seq->param.vel_delta);
					}
					else 
					{
						m_seq->var.dprecmd = m_seq->var.pre_cmd;
					}
				}
                else 
				{
					m_seq->var.dprecmd = m_seq->var.pre_cmd;
				}
			}
			else 
			{
                m_seq->var.dprecmd = m_seq->var.pre_cmd;
			}

            m_seq->var.dprecmd      = QSATLMT(m_seq->var.dprecmd,Q24(1),-Q24(1));


            //user mode switch
			if(m_seq->param.user_mode != m_seq->param.user_mode_tmp)
			{
				//ANNO:DS402
				USER_SW_CLR_BIT10(p_state->status_word.all);
				USER_SW_CLR_BIT12(p_state->status_word.all);
				USER_SW_CLR_BIT13(p_state->status_word.all);

				//get into speed stop mode
				for (int16_t i = 0; i < SERVO_VCMD_FILTER_LEVELS; i++) 
				{
					p_obj->vel.vfil.var[i].in = p_obj->cur.rsv.mot_spd;
					p_obj->vel.vfil.var[i].out = p_obj->cur.rsv.mot_spd;
				}
				p_obj->vel.vfil.ramp_out = p_obj->cur.rsv.mot_spd;
				
				//get into speed stop mode
				m_seq->var.stop_flag = SERVO_FALSE;
				m_seq->param.user_mode = APP_USER_CTRL_MODE_VS;
			}

        break;
        case APP_USER_CTRL_MODE_AOA:
            m_seq->param.ctrl_mode = SERVO_CTRL_AOA;

            if(m_seq->param.user_mode != m_seq->param.user_mode_tmp)
            {
                if((int8_t)m_seq->param.user_mode_tmp > 0)
                {
                    m_seq->param.user_mode = APP_USER_CTRL_MODE_VS;
                }
                else 
                {
                    m_seq->param.user_mode = m_seq->param.user_mode_tmp;
                    
                    if (m_seq->param.user_mode_tmp == APP_USER_CTRL_MODE_MIPA) 
                    {
                        p_obj->fpj.func.fp_flux_pos_adjust_var_init(&p_obj->fpj,p_obj);
                        //current object
                        p_obj->cur.func.fp_curctrl_object_reset(&p_obj->cur);
                    }
                    else 
                    {
                    
                    }
                }
            }

        break;

        case APP_USER_CTRL_MODE_MIPA:
            m_seq->param.ctrl_mode = SERVO_CTRL_MIPA;

            if(m_seq->param.user_mode != m_seq->param.user_mode_tmp)
            {
                if((int8_t)m_seq->param.user_mode_tmp > 0)
                {
                    m_seq->param.user_mode = APP_USER_CTRL_MODE_VS;
                }
                else 
                {
                    m_seq->param.user_mode = m_seq->param.user_mode_tmp;
                    if(m_seq->param.user_mode_tmp == APP_USER_CTRL_MODE_AOA)
                    {
                        p_obj->cur.adc.func.fp_adc_measure_var_init(&p_obj->cur.adc);
                    }
                    else 
                    {
                    
                    }
                }
            }

        break;

		default:
            m_seq->param.ctrl_mode = SERVO_CTRL_RSVD;

            if(m_seq->param.user_mode != m_seq->param.user_mode_tmp)
            {
                if((int8_t)m_seq->param.user_mode_tmp > 0)
                {
                    m_seq->param.user_mode = APP_USER_CTRL_MODE_VS;
                }
                else 
                {
                    m_seq->param.user_mode = m_seq->param.user_mode_tmp;

                    if(m_seq->param.user_mode_tmp == APP_USER_CTRL_MODE_AOA)
                    {
                        p_obj->cur.adc.func.fp_adc_measure_var_init(&p_obj->cur.adc);
                    }
                    else if (m_seq->param.user_mode_tmp == APP_USER_CTRL_MODE_MIPA) 
                    {
                        p_obj->fpj.func.fp_flux_pos_adjust_var_init(&p_obj->fpj,p_obj);
                        //current object
                        p_obj->cur.func.fp_curctrl_object_reset(&p_obj->cur);
                    }
                    else 
                    {
                    
                    }
                }

            }
		break;
	
	}

	//ANNO:DS402


	//store control word
	m_seq->var.cw_last.all = m_seq->var.cw.all;
	
	//set motor speed for quick stop NOS-->pulse/s
	//if(m_seq->param.user_mode != APP_USER_CTRL_MODE_PV)
	//{
	//	m_seq->param.v_slope.out = std_mulgain30(p_obj->cur.rsv.mot_spd, m_seq->param.kpu_to_vcmd);
	//}

	return SERVO_OK;

}


int16_t app_seqstop_isr(struct app_user_seq *m_seq,void *m_obj,void *m_task,void *m_state)
{
	int32_t ltmp = 0;
	//uint32_t tmp = 0;
	int64_t lltmp = 0;
	servo_object_t *p_obj   = (servo_object_t *)m_obj;
	servo_state_machine_t *p_state = (servo_state_machine_t *)m_state;
	(void)m_task;

	switch (m_seq->param.user_mode) 
	{
		case APP_USER_CTRL_MODE_PP:
		case APP_USER_CTRL_MODE_VL:
		case APP_USER_CTRL_MODE_PV:
		case APP_USER_CTRL_MODE_CSP:
		case APP_USER_CTRL_MODE_CSV:
		case APP_USER_CTRL_MODE_HM:
        case APP_USER_CTRL_MODE_CSPR:
			
			//DONE: add quick stop handle function
			m_seq->var.spd_ref = 0;
			
			//get the dec due to quick option code
			switch (m_seq->param.qs_mode) 
			{
				case 1:
				case 5:
					if(m_seq->param.user_mode == APP_USER_CTRL_MODE_HM)
					{
						m_seq->var.spd_dec_qs = m_seq->var.hm_acc_can_tmp;
					}
					else 
					{
						m_seq->var.spd_dec_qs = m_seq->var.dec_ref_can_tmp;
					}	
				break;

				case 2:
				case 6:
					m_seq->var.spd_dec_qs = m_seq->var.qs_dec_can_tmp;
				break;

				case 3:
				case 7:
					m_seq->var.spd_dec_qs = m_seq->param.max_dec;
				break;

				default:
					m_seq->var.spd_dec_qs = QUICK_STOP_DEFAULT_SPD_DEC_VALUE;
				break;
			
			}
			//limation of dec
			lltmp = m_seq->param.max_dec;
			
			m_seq->var.qs_dec = QSATLMT(m_seq->var.spd_dec_qs, lltmp, -lltmp);

			std_slope_update(m_seq->var.qs_dec,m_seq->param.fre,&m_seq->param.v_slope);
			m_seq->var.spd_out = std_slope_filter(m_seq->var.spd_ref,&m_seq->param.v_slope);
			
			//run into task
			m_seq->var.spd_cmd = std_mulgain30(m_seq->var.spd_out,m_seq->param.kvcmd_to_pu);
			

		break;

		case APP_USER_CTRL_MODE_TQ:
		case APP_USER_CTRL_MODE_CST:

			//DONE: add quick stop handle function
			m_seq->var.trq_ref = 0;

			//get the dec due to quick option code
			switch (m_seq->param.qs_mode) 
			{
				case 1:
				case 2:
				case 5:
				case 6:
					m_seq->var.trq_slope_qs = (m_seq->var.trq_acc_can_tmp == 0) ? QUICK_STOP_DEFAULT_TRQ_DEC_VALUE : m_seq->var.trq_acc_can_tmp;
				break;
				default:
					m_seq->var.trq_slope_qs = QUICK_STOP_DEFAULT_TRQ_DEC_VALUE;
				break;
			}

			std_slope_update(m_seq->var.trq_slope_qs,m_seq->param.fre,&m_seq->param.i_slope);
			m_seq->var.trq_out = std_slope_filter(m_seq->var.trq_ref,&m_seq->param.i_slope);
			
			//run into task
			m_seq->var.iq_cmd = std_mulgain30(m_seq->var.trq_out,m_seq->param.kicmd_to_pu);
			m_seq->var.iq_cmd = QSATLMT(m_seq->var.iq_cmd,32767,-32767);

			
		break;

		default:
		break;
	}

	//ANNO:DS402 
	//check the motor speed
	ltmp = QABS(p_obj->cur.rsv.mot_spd);
	if(ltmp <= m_seq->param.qs_spd_lim)
	{
		m_seq->var.qs_flag = SERVO_TRUE;
	}
	else 
	{
		m_seq->var.qs_flag = SERVO_FALSE;
	}

	//Set status word
	if(m_seq->var.qs_flag == SERVO_TRUE)
	{
		USER_SW_SET_BIT10(p_state->status_word.all);
	}
	else 
	{
		USER_SW_CLR_BIT10(p_state->status_word.all);
	}

	return SERVO_OK;

}


int16_t app_seqctrl_cvt(struct app_user_seq *m_seq,void *m_obj,void *m_task,void *m_state)
{
	(void)m_task;
	int32_t ltmp,ltmp1;
	//int64_t lltemp;
	int16_t ia,ib,ic;
    int16_t id_fb,iq_fb;
	uint16_t elec_pos;

	servo_object_t *p_obj   = (servo_object_t *)m_obj;
	servo_state_machine_t *p_state = (servo_state_machine_t *)m_state;

#if 0
	//FIXME:home position handle
	//if(0 == m_seq->param.mask_flag.bits.ROUT)
	//{
	//	lltemp = p_obj->seq.param.hm_enc_mul * p_obj->cur.rsv.param.line_num_pctl + p_obj->seq.param.hm_enc_sig;
	//	m_seq->var.pos_act = p_obj->cur.rsv.acc_enc_fb2 - lltemp;;
	//}
	//else
	//{
	//	//TODO:There have a bug
	//	ltmp1 = p_obj->cur.rsv.pos2_mul - p_obj->seq.param.hm_enc_mul;
	//	ltmp  = p_obj->cur.rsv.param.multi_num_pctl >> 1;

	//	ltmp = (ltmp1 > ltmp) ? (ltmp1-p_obj->cur.rsv.param.multi_num_pctl) :\
	//		  ((ltmp1 < -ltmp)?(ltmp1 + p_obj->cur.rsv.param.multi_num_pctl):(ltmp1)); 

	//	lltemp = p_obj->cur.rsv.param.line_num_pctl * ltmp;
	
	//	//single-
	//	ltmp1 = p_obj->cur.rsv.pos2 - p_obj->seq.param.hm_enc_sig;
	//	ltmp  = p_obj->cur.rsv.param.line_num_pctl >> 1;

	//	ltmp = (ltmp1 > ltmp) ? (ltmp1-p_obj->cur.rsv.param.line_num_pctl) :\
	//			((ltmp1 < -ltmp)?(ltmp1 + p_obj->cur.rsv.param.line_num_pctl):(ltmp1)); 

	//	lltemp = lltemp + ltmp;

	//	m_seq->var.pos_act =  lltemp;
	//}
#endif

    if(1 == p_obj->cur.rsv.param.maskflag.bit.MUL)
    {
        ltmp = p_obj->cur.rsv.acc_enc_fb2 - m_seq->var.pos_acc_offset + m_seq->param.pos_home_offset;

        uint32_t mask = p_obj->cur.rsv.param.line_num_pctl - 1;
        uint32_t half = p_obj->cur.rsv.param.line_num_pctl >> 1;
        ltmp          = (ltmp & mask);

        m_seq->var.pos_act = (int32_t)(ltmp ^ half) - (int32_t)half;
    }
    else 
    {
        m_seq->var.pos_act = p_obj->cur.rsv.acc_enc_fb2 - m_seq->var.pos_acc_offset + m_seq->param.pos_home_offset;
    }
	
	m_seq->var.pos_act_inl = p_obj->cur.rsv.acc_enc_fb2;
	m_seq->var.pos_demand  = (int32_t)m_seq->var.pos_ref_acc;
	m_seq->var.pos_err     = (int32_t)p_obj->pos.ctrl.perro;
	
	//get the speed actual value
	ltmp = p_obj->cur.rsv.mot_spd;
	p_obj->pos.egear_in.func.fp_vfb_rvscnv(&p_obj->pos.egear_in,&ltmp,&ltmp1);
	p_obj->pos.egear_ex.func.fp_vfb_rvscnv(&p_obj->pos.egear_ex,&ltmp1,&ltmp);
	m_seq->var.spd_act = std_mulgain30(ltmp, p_obj->seq.param.kpu_to_vcmd);

	//get the current actual value
	if(((p_state->status_word.all & SERVO_STATUS_SERVO_MASK)  == SERVO_STATUS_SERVO_OP))
	{
		//get current feed back from other moudle
		iq_fb = p_obj->cur.ctrl.iq_fed;

	}
	else 
	{
	
		//get the current actual value
	    p_obj->cur.adc.func.fp_curadc_feedback(&p_obj->cur.adc,&ia,&ib,&ic);
	    p_obj->cur.rsv.func.fp_enc_elecpos_feedback(&p_obj->cur.rsv,&elec_pos);

	    //dq transform
	    p_obj->cur.dqtr.func.fp_uvw_trans_dq(&p_obj->cur.dqtr,&elec_pos,\
	                                        &ia,&ib,&ic,&id_fb,&iq_fb);
	}

	m_seq->var.cur_act = std_mulgain30(iq_fb, p_obj->seq.param.kpu_to_icmd);
	
    iq_fb = (int16_t)(((int64_t)p_obj->cur.adc.pre_val * (int64_t)1000) >> 24);//m_seq->var.cur_act;
    m_seq->var.trq_act = p_obj->pre.param.maskflag.bits.FDIR ? (-iq_fb):(iq_fb);

	//get vdc actual value
	m_seq->var.vbus = p_obj->cur.adc.vdc * 100;//mV


	//get command compensation value convert to pu
	ltmp = m_seq->var.spd_offset_can_tmp;
	p_obj->pos.egear_in.func.fp_vcmd_egear(&p_obj->pos.egear_in,&ltmp,&ltmp1);
	p_obj->pos.egear_ex.func.fp_vcmd_egear(&p_obj->pos.egear_ex,&ltmp1,&ltmp);
	m_seq->var.vcmd_com = std_mulgain30(ltmp, p_obj->seq.param.kvcmd_to_pu);

	ltmp = m_seq->var.trq_offset_can_tmp;
	m_seq->var.tcmd_com = std_mulgain30(ltmp,p_obj->seq.param.kicmd_to_pu);


	return SERVO_OK;

}

int16_t app_pdtask_module_init(struct app_pd_task *m_pd,void *m_obj,int16_t m_axis)
{
	servo_object_t *p_obj  = (servo_object_t *)m_obj;
	
	(void)m_axis;
//parameters-----------------------------------------------------------------------------
    if(SERVO_PARAMS_EX_MEM_EN == SERVO_ENABLE)
    {
		sev_param_read32(OBJ_MEM_2022_01_ADDR, (uint32_t *)&m_pd->param.mask.all, m_axis);
		sev_param_read32(OBJ_MEM_2022_02_ADDR, (uint32_t *)&m_pd->param.delay_time,  m_axis);
        sev_param_read16(OBJ_MEM_2022_02_ADDR, (uint16_t *)&m_pd->param.mipa_cur_ref,  m_axis);

    }
    else 
    {
        m_pd->param.mask.all     = 0;
        m_pd->param.delay_time   = 320;
        m_pd->param.mipa_cur_ref = 750;
    }

//clear task buffer----------------------------------------------------------------------
    m_pd->step_total = 0;
    m_pd->step_cur   = 0;
    m_pd->delay_cnt  = 0;

    for(uint8_t i = 0;i < SERVO_PD_TASK_NUM ;i++)
    {
        m_pd->pd_task[i] = (int8_t)APP_USER_CTRL_MODE_RSVD;
    }

    if(m_pd->param.mask.bits.AOA)
    {
        m_pd->pd_task[m_pd->step_total++] = (int8_t)APP_USER_CTRL_MODE_AOA;
    }

    if(m_pd->param.mask.bits.MIPA)
    {
        m_pd->pd_task[m_pd->step_total++] = (int8_t)APP_USER_CTRL_MODE_MIPA;
    }

    m_pd->is_active = (m_pd->step_total == 0) ? 0 : 1;

    if(m_pd->is_active == 1)
    {
        p_obj->seq.param.ctrl_mode = SERVO_CTRL_RSVD;
        p_obj->seq.param.user_mode = APP_USER_CTRL_MODE_RSVD;
    }

//function------------------------------------------------------------------------------
    m_pd->func.fp_pdtask_module_init = app_pdtask_module_init;
    m_pd->func.fp_pdtask_var_init    = app_pdtask_var_init;
    m_pd->func.fp_pdtask_isr         = app_pdtask_isr;


    return SERVO_OK;
}


int16_t app_pdtask_var_init(struct app_pd_task *m_pd,void *m_obj)
{
    servo_object_t *p_obj  = (servo_object_t *)m_obj;
//clear task buffer----------------------------------------------------------------------
    m_pd->step_total = 0;
    m_pd->step_cur   = 0;

    for(uint8_t i = 0;i < SERVO_PD_TASK_NUM ;i++)
    {
        m_pd->pd_task[i] = (int8_t)APP_USER_CTRL_MODE_RSVD;
    }

    if((m_pd->param.mask.bits.AOA == 1) && (p_obj->cur.adc.adc_adj_flg == SERVO_FALSE))
    {
        m_pd->pd_task[m_pd->step_total++] = (int8_t)APP_USER_CTRL_MODE_AOA;
    }

    if((m_pd->param.mask.bits.MIPA == 1) && (p_obj->fpj.flux_adj_flag == SERVO_FALSE))
    {
        m_pd->pd_task[m_pd->step_total++] = (int8_t)APP_USER_CTRL_MODE_MIPA;
    }

    m_pd->is_active = (m_pd->step_total == 0) ? 0 : 1;

    if(m_pd->is_active == 1)
    {
        p_obj->seq.param.ctrl_mode = SERVO_CTRL_RSVD;
        p_obj->seq.param.user_mode = APP_USER_CTRL_MODE_RSVD;
    }

    return SERVO_OK;
}


int16_t app_pdtask_isr(struct app_pd_task *m_pd,void *m_obj,void *m_task,void *m_state)
{
    (void)m_task;
    (void)m_state;

    servo_object_t *p_obj  = (servo_object_t *)m_obj;
    servo_task_t   *p_task = (servo_task_t   *)m_task;

    //mode switch
    if(1 == m_pd->is_active)
    {
        
        if(m_pd->step_cur < m_pd->step_total)
        {
            if(m_pd->pd_task[m_pd->step_cur] == (int8_t)APP_USER_CTRL_MODE_AOA)
            {
                if(p_obj->cur.adc.adc_adj_flg == SERVO_TRUE)
                {
                    if(m_pd->delay_cnt++ > m_pd->param.delay_time)
                    {
                        m_pd->step_cur++;
                        m_pd->delay_cnt = 0;
                    }
                }
                else 
                {
                    p_obj->cur.adc.adc_adj_start = 1;
                }
            }
            else if (m_pd->pd_task[m_pd->step_cur] == (int8_t)APP_USER_CTRL_MODE_MIPA) 
            {
                if(p_obj->fpj.flux_adj_flag == SERVO_TRUE)
                {
                    if(m_pd->delay_cnt++ > m_pd->param.delay_time)
                    {
                        m_pd->step_cur++;
                        m_pd->delay_cnt = 0;
                    }
                }
                else 
                { 
                    p_obj->fpj.flux_adj_start = 1;
                    p_task->pos_adj_ref = m_pd->param.mipa_cur_ref;
                }
            }
            else 
            {
            
            }
            if(m_pd->step_cur >= m_pd->step_total)
            {
                //set as vs stop
                p_obj->seq.var.user_mode_in = p_obj->seq.var.user_mode_ex;
                p_obj->seq.param.user_mode = APP_USER_CTRL_MODE_VS;
            }
            else 
            {
                p_obj->seq.var.user_mode_in = m_pd->pd_task[m_pd->step_cur];
            }
            
        }
        else 
        {
            p_obj->seq.var.user_mode_in = p_obj->seq.var.user_mode_ex;
            m_pd->is_active = 0;
        }
        
        
        p_obj->seq.param.user_mode_tmp = p_obj->seq.var.user_mode_in;
    }
    else 
    {
        p_obj->seq.param.user_mode_tmp = p_obj->seq.var.user_mode_ex;
    }


    return SERVO_OK;
}

