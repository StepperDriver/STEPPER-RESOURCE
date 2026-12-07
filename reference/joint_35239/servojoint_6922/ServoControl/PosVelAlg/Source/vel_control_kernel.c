#include "vel_control_kernel.h"
#include "std_servolib.h"
#include "inter_memory_list.h"
#include "hal_interface.h"
#include "sev_fram_operate.h"
/*----------------------------[Mode Switch Select section]-----------------------------*/
int16_t mode_switch_module_init(struct mode_switch *m_sw,int16_t m_axis)
{
//varibale declare-----------------------------------------------------------------------
	(void)m_axis;
//parameters-----------------------------------------------------------------------------
    if(SERVO_ENABLE == SERVO_PARAMS_EX_MEM_EN)
    {

        //DONE:please add read parameters from external memory
		sev_param_read32(OBJ_MEM_200E_01_ADDR, (uint32_t *)&m_sw->param.mode_sel, m_axis);
		sev_param_read32(OBJ_MEM_200E_02_ADDR, (uint32_t *)&m_sw->param.trq_level, m_axis);
		sev_param_read32(OBJ_MEM_200E_03_ADDR, (uint32_t *)&m_sw->param.spd_level, m_axis);
		sev_param_read32(OBJ_MEM_200E_04_ADDR, (uint32_t *)&m_sw->param.acc_level, m_axis);
		sev_param_read32(OBJ_MEM_200E_05_ADDR, (uint32_t *)&m_sw->param.pos_level, m_axis);

	}
    else
    {
        //FIXME:need modify
        m_sw->param.mode_sel  = MODE_SW_TRQREF;
        m_sw->param.trq_level = Q24(2);
        m_sw->param.spd_level = Q24(0.8);
        m_sw->param.acc_level = 0;
        m_sw->param.pos_level = 0;
        
    }

//variables------------------------------------------------------------------------------
    m_sw->flag = SERVO_DISABLE;
    m_sw->acc  = 0;
    m_sw->pos_err = 0;
    m_sw->trq_ref = 0;
    m_sw->spd_ref = 0;

//function-------------------------------------------------------------------------------

    m_sw->func.fp_mode_switch_module_init = mode_switch_module_init;
    m_sw->func.fp_mode_switch_var_init    = mode_switch_var_init;
    m_sw->func.fp_mode_switch             = mode_switch;


    return SERVO_OK;
}


int16_t mode_switch_var_init(struct mode_switch *m_sw)
{

//variables------------------------------------------------------------------------------
    m_sw->flag = SERVO_DISABLE;
    m_sw->acc  = 0;
    m_sw->pos_err = 0;
    m_sw->trq_ref = 0;
    m_sw->spd_ref = 0;

    return SERVO_OK;

}



int16_t mode_switch(struct mode_switch *m_sw,int32_t *m_trqr,int32_t *m_spdr,\
                    int32_t *m_pos,int32_t *m_acc)
{
//temporary variable---------------------------------------------------------------------
    int32_t ltemp;

//logic----------------------------------------------------------------------------------
    m_sw->flag = SERVO_DISABLE;
    ltemp      = 0;

    switch (m_sw->param.mode_sel)
    {
        case MODE_SW_TRQREF:
			if(m_trqr != NULL)
			{
				ltemp = *m_trqr;
			}
			else 
			{
				m_sw->flag = SERVO_FALSE;
				return SERVO_OK;
			}
            ltemp = QABS(ltemp);
            if(ltemp >= m_sw->param.trq_level)
            {
                m_sw->flag = SERVO_ENABLE;
            }
            m_sw->trq_ref = ltemp;
            break;
        case MODE_SW_SPDREF:
			if(m_spdr != NULL)
			{
				ltemp = *m_spdr;
			}
			else 
			{
				m_sw->flag = SERVO_FALSE;
				return SERVO_OK;
			}
            ltemp = QABS(ltemp);
            if(ltemp >= m_sw->param.spd_level)
            {
                m_sw->flag = SERVO_ENABLE;
            }
            m_sw->spd_ref = ltemp;
            break;
        case MODE_SW_POSERR:
			if(m_pos != NULL)
			{
				ltemp = *m_pos;
			}
			else 
			{
				m_sw->flag = SERVO_FALSE;
				return SERVO_OK;
			}
            ltemp = QABS(ltemp);
            if(ltemp >= m_sw->param.pos_level)
            {
                m_sw->flag = SERVO_ENABLE;
            }
            m_sw->pos_err = ltemp;
            break;
        case MODE_SW_ACCREF:
			if(m_acc != NULL)
			{
				ltemp = *m_acc;
			}
			else 
			{
				m_sw->flag = SERVO_FALSE;
				return SERVO_OK;
			}
            ltemp = QABS(ltemp);
            if(ltemp >= m_sw->param.acc_level)
            {
                m_sw->flag = SERVO_ENABLE;
            }
            m_sw->acc = ltemp;
            break;
        case MODE_SW_NOTUSE:
        default:
			m_sw->flag = SERVO_FALSE;
            break;
    }

    return SERVO_OK;
}

/*-----------------------------[Speed P-PI Control Section]----------------------------*/
int16_t vel_loop_module_init(struct vel_ctrl *m_crtl,motor_params_t *m_mot,int16_t m_axis)
{
//variables declare----------------------------------------------------------------------

    int32_t sx;
    int32_t kx;
    int32_t sy;
    int32_t ky;


//parameters-----------------------------------------------------------------------------
    if(SERVO_ENABLE == SERVO_PARAMS_EX_MEM_EN)
    {
        //DONE:please add read parameters from external memory
		sev_param_read32(OBJ_MEM_200F_01_ADDR, (uint32_t *)&m_crtl->param.TS, m_axis);
		sev_param_read16(OBJ_MEM_200F_02_ADDR, (uint16_t *)&m_crtl->param.ki_keep, m_axis);
		sev_param_read32(OBJ_MEM_200F_03_ADDR, (uint32_t *)&m_crtl->param.kfil_integral, m_axis);
		sev_param_read32(OBJ_MEM_200F_04_ADDR, (uint32_t *)&m_crtl->param.fbw, m_axis);
		sev_param_read32(OBJ_MEM_200F_05_ADDR, (uint32_t *)&m_crtl->param.ti, m_axis);
		sev_param_read32(OBJ_MEM_200F_06_ADDR, (uint32_t *)&m_crtl->param.kv, m_axis);
		sev_param_read32(OBJ_MEM_200F_07_ADDR, (uint32_t *)&m_crtl->param.ki, m_axis);
		sev_param_read32(OBJ_MEM_200F_08_ADDR, (uint32_t *)&m_crtl->param.ulim_kv, m_axis);
		sev_param_read32(OBJ_MEM_200F_09_ADDR, (uint32_t *)&m_crtl->param.llim_kv, m_axis);
		sev_param_read32(OBJ_MEM_200F_0A_ADDR, (uint32_t *)&m_crtl->param.ulim_ki, m_axis);
		sev_param_read32(OBJ_MEM_200F_0B_ADDR, (uint32_t *)&m_crtl->param.llim_ki, m_axis);
		sev_param_read16(OBJ_MEM_200F_0C_ADDR, (uint16_t *)&m_crtl->param.abs_rat, m_axis);
		sev_param_read16(OBJ_MEM_200F_0D_ADDR, (uint16_t *)&m_crtl->param.pos_rat, m_axis);
		sev_param_read16(OBJ_MEM_200F_0E_ADDR, (uint16_t *)&m_crtl->param.neg_rat, m_axis);
        
        sev_param_read32(OBJ_MEM_200F_0F_ADDR, (uint32_t *)&m_crtl->param.cfg.all, m_axis);
		sev_param_read32(OBJ_MEM_200F_10_ADDR, (uint32_t *)&m_crtl->param.fbw_sec, m_axis);
		sev_param_read32(OBJ_MEM_200F_11_ADDR, (uint32_t *)&m_crtl->param.ti_sec, m_axis);
		sev_param_read32(OBJ_MEM_200F_12_ADDR, (uint32_t *)&m_crtl->param.kv_sec, m_axis);
		sev_param_read32(OBJ_MEM_200F_13_ADDR, (uint32_t *)&m_crtl->param.ki_sec, m_axis);
		sev_param_read16(OBJ_MEM_200F_14_ADDR, (uint16_t *)&m_crtl->param.kvi_sm_time, m_axis);
		sev_param_read16(OBJ_MEM_200F_15_ADDR, (uint16_t *)&m_crtl->param.kvi_wa_time, m_axis);
		sev_param_read32(OBJ_MEM_200F_16_ADDR, (uint32_t *)&m_crtl->param.kvi_sw_spd_llim, m_axis);
		sev_param_read32(OBJ_MEM_200F_17_ADDR, (uint32_t *)&m_crtl->param.kvi_sw_spd_ulim, m_axis);
    }
    else
    {
        m_crtl->param.ki_keep = SERVO_DISABLE;
        m_crtl->param.kfil_integral = 0x4178;

        m_crtl->param.fbw = 80;           //Hz
        m_crtl->param.ti  = 3300;           //0.01ms
        m_crtl->param.TS  = 625;           //62.5us

        m_crtl->param.fbw_sec = 150;            //Hz
        m_crtl->param.ti_sec  = 330;          //0.01ms

        m_crtl->param.kvi_sm_time = 20;
        m_crtl->param.kvi_wa_time = 16;

        m_crtl->param.ulim_kv = 0x2000000;
        m_crtl->param.llim_kv = -0x2000000;
        m_crtl->param.ulim_ki = 0x2000000;
        m_crtl->param.llim_ki = -0x2000000;

        m_crtl->param.abs_rat = Q12(2);        
        m_crtl->param.pos_rat = Q12(1);        
        m_crtl->param.neg_rat = Q12(1); 
        
        m_crtl->param.cfg.all = 0;
        m_crtl->param.cfg.bits.KVI_SW = 0;
        m_crtl->param.cfg.bits.KVI_SW_MD = 0;

        m_crtl->param.kvi_sw_spd_llim = Q24(0.1);
        m_crtl->param.kvi_sw_spd_ulim = Q24(0.3);
        
    }
//calculate------------------------------------------------------------------------------

    //kv
    sx = 24;
    kx = std_pcalkxmulx(Q24(0.404258996),m_mot->Nos,m_mot->Jm,&sx);
    kx = std_pcalkxmulx(kx,m_crtl->param.fbw,(100+m_mot->Jrat),&sx);
    sy = 0;
    ky = std_pcalkxmulx(m_mot->Imax,m_mot->Kti,6000,&sy);
    m_crtl->param.kv = std_pcalkxdivx(kx,sx,ky,sy,24);

    //ki
	if(m_crtl->param.ti != 0)
	{
	    sx = 0;
		m_crtl->param.ki = std_scalkskxkx(m_crtl->param.kv,m_crtl->param.TS,\
                                    (100*m_crtl->param.ti),&sx,24);
	}
	else 
	{
		m_crtl->param.ki = 0;
	}

    //sec-------------------------------------------------------------------------
    //kv
    sx = 24;
    kx = std_pcalkxmulx(Q24(0.404258996),m_mot->Nos,m_mot->Jm,&sx);
    kx = std_pcalkxmulx(kx,m_crtl->param.fbw_sec,(100+m_mot->Jrat),&sx);
    sy = 0;
    ky = std_pcalkxmulx(m_mot->Imax,m_mot->Kti,6000,&sy);
    m_crtl->param.kv_sec = std_pcalkxdivx(kx,sx,ky,sy,24);

    //ki
	if(m_crtl->param.ti_sec != 0)
	{
	    sx = 0;
		m_crtl->param.ki_sec = std_scalkskxkx(m_crtl->param.kv_sec,m_crtl->param.TS,\
                                    (100*m_crtl->param.ti_sec),&sx,24);
	}
	else 
	{
		m_crtl->param.ki_sec = 0;
	}


    //200F 0C
    kx = (int32_t)m_crtl->param.abs_rat * m_crtl->param.pos_rat;
    ky = -((int32_t)m_crtl->param.abs_rat * m_crtl->param.neg_rat);

    m_crtl->param.ulim_kv = QSATLMT(kx,0x04000000,0);
    m_crtl->param.llim_kv = QSATLMT(ky,0,-0x04000000);
    
    m_crtl->param.ulim_ki = QSATLMT(kx,0x04000000,0);
    m_crtl->param.llim_ki = QSATLMT(ky,0,-0x04000000);



//variables------------------------------------------------------------------------------
    m_crtl->kv_delta = std_gsgaindelta(m_crtl->param.kv,m_crtl->param.kv_sec,m_crtl->param.kvi_sm_time,m_crtl->param.TS*100);
    m_crtl->ki_delta = std_gsgaindelta(m_crtl->param.ki,m_crtl->param.ki_sec,m_crtl->param.kvi_sm_time,m_crtl->param.TS*100);

    m_crtl->kv_lst = m_crtl->param.kv;
    m_crtl->ki_lst = m_crtl->param.ki;
    m_crtl->kv_act = m_crtl->param.kv;
    m_crtl->ki_act = m_crtl->param.ki;
    m_crtl->kv_cnt = 0;
    m_crtl->kv_sw_flag = 0;
    m_crtl->kv_sw_ex   = 0;

	m_crtl->sw_flag = SERVO_DISABLE;
    m_crtl->ki_on = SERVO_TRUE;
    m_crtl->lim_on = SERVO_FALSE;

    m_crtl->iu[0] = 0;
    m_crtl->iu[1] = 0;

    m_crtl->kp_out = 0;
    m_crtl->ki_out = 0;
    m_crtl->tqr    = 0;

    m_crtl->spd_ref = 0;
    m_crtl->spd_fb  = 0;
    m_crtl->spd_err = 0;





//function-------------------------------------------------------------------------------

    m_crtl->func.fp_vel_loop_module_init = vel_loop_module_init;
    m_crtl->func.fp_vel_loop_var_init    = vel_loop_var_init;
    m_crtl->func.fp_vel_close_loop       = vel_close_loop;

    return SERVO_OK;
}


int16_t vel_loop_var_init(struct vel_ctrl *m_crtl)
{


//variables------------------------------------------------------------------------------
    m_crtl->sw_flag = SERVO_DISABLE;
    m_crtl->ki_on = SERVO_TRUE;
    m_crtl->lim_on = SERVO_FALSE;

    m_crtl->iu[0] = 0;
    m_crtl->iu[1] = 0;

    m_crtl->kp_out = 0;
    m_crtl->ki_out = 0;
    m_crtl->tqr    = 0;

    m_crtl->spd_ref = 0;
    m_crtl->spd_fb  = 0;
    m_crtl->spd_err = 0;

    //kv delta--------------------------------------------------------------------------
    m_crtl->kv_delta = std_gsgaindelta(m_crtl->param.kv,m_crtl->param.kv_sec,m_crtl->param.kvi_sm_time,m_crtl->param.TS*100);

    //ki delta--------------------------------------------------------------------------
    m_crtl->ki_delta = std_gsgaindelta(m_crtl->param.ki,m_crtl->param.ki_sec,m_crtl->param.kvi_sm_time,m_crtl->param.TS*100);


    m_crtl->kv_lst = m_crtl->param.kv;
    m_crtl->ki_lst = m_crtl->param.ki;
    m_crtl->kv_act = m_crtl->param.kv;
    m_crtl->ki_act = m_crtl->param.ki;
    m_crtl->kv_cnt = 0;
    m_crtl->kv_sw_flag = 0;
    m_crtl->kv_sw_ex   = 0;

    return SERVO_OK;
}


static inline int16_t vel_gain_sw(struct vel_ctrl *m_crtl)
{

    if(m_crtl->param.cfg.bits.KVI_SW)
    {

        switch (m_crtl->param.cfg.bits.KVI_SW_MD) 
        {
            case 0:

                if((QABS(m_crtl->spd_ref) >= m_crtl->param.kvi_sw_spd_ulim) && (m_crtl->kv_sw_flag != 1))
                {
                    if(m_crtl->kv_cnt++ >= m_crtl->param.kvi_wa_time)
                    {
                        m_crtl->kv_sw_flag = 1;
                        m_crtl->kv_cnt     = 0;

                        //kv delta--------------------------------------------------------------------------
                        m_crtl->kv_delta = std_gsgaindelta(m_crtl->param.kv,m_crtl->param.kv_sec,m_crtl->param.kvi_sm_time,m_crtl->param.TS*100);

                        //ki delta--------------------------------------------------------------------------
                        m_crtl->ki_delta = std_gsgaindelta(m_crtl->param.ki,m_crtl->param.ki_sec,m_crtl->param.kvi_sm_time,m_crtl->param.TS*100);

                    }
                }
                else if ((QABS(m_crtl->spd_ref) <= m_crtl->param.kvi_sw_spd_llim) && (m_crtl->kv_sw_flag != 0))
                {
                    if(m_crtl->kv_cnt++ >= m_crtl->param.kvi_wa_time)
                    {
                        m_crtl->kv_sw_flag = 0;
                        m_crtl->kv_cnt     = 0;
                        //kv delta--------------------------------------------------------------------------
                        m_crtl->kv_delta = std_gsgaindelta(m_crtl->param.kv,m_crtl->param.kv_sec,m_crtl->param.kvi_sm_time,m_crtl->param.TS*100);

                        //ki delta--------------------------------------------------------------------------
                        m_crtl->ki_delta = std_gsgaindelta(m_crtl->param.ki,m_crtl->param.ki_sec,m_crtl->param.kvi_sm_time,m_crtl->param.TS*100);
                    }
                }
                else 
                {
                    m_crtl->kv_cnt = 0;;
                }
                
                if(m_crtl->kv_sw_flag)
                {
                    m_crtl->kv_act = std_gslaufilter(m_crtl->kv_act, m_crtl->param.kv_sec, m_crtl->kv_delta);
                    m_crtl->ki_act = std_gslaufilter(m_crtl->ki_act, m_crtl->param.ki_sec, m_crtl->ki_delta);
                    m_crtl->kv_lst = m_crtl->param.kv;
                }
                else 
                {
                    m_crtl->kv_act = std_gslaufilter(m_crtl->kv_act, m_crtl->param.kv, m_crtl->kv_delta);
                    m_crtl->ki_act = std_gslaufilter(m_crtl->ki_act, m_crtl->param.ki, m_crtl->ki_delta);
                    m_crtl->kv_lst = m_crtl->param.kv_sec;

                }

            break;

            case 1:

                if(m_crtl->kv_sw_flag)
                {

                    if((QABS(m_crtl->spd_ref) < m_crtl->param.kvi_sw_spd_llim) || (QABS(m_crtl->spd_ref) > m_crtl->param.kvi_sw_spd_ulim))
                    {
                        if(m_crtl->kv_cnt++ >= m_crtl->param.kvi_wa_time)
                        {
                            m_crtl->kv_sw_flag = 0;
                            m_crtl->kv_cnt     = 0;

                            //kv delta--------------------------------------------------------------------------
                            m_crtl->kv_delta = std_gsgaindelta(m_crtl->param.kv,m_crtl->param.kv_sec,m_crtl->param.kvi_sm_time,m_crtl->param.TS*100);

                            //ki delta--------------------------------------------------------------------------
                            m_crtl->ki_delta = std_gsgaindelta(m_crtl->param.ki,m_crtl->param.ki_sec,m_crtl->param.kvi_sm_time,m_crtl->param.TS*100);
                        }
   
                    }
                    else 
                    {
                        m_crtl->kv_cnt     = 0;
                    }     
                }
                else 
                {
                    if((QABS(m_crtl->spd_ref) >= m_crtl->param.kvi_sw_spd_llim) && (QABS(m_crtl->spd_ref) <= m_crtl->param.kvi_sw_spd_ulim))
                    {
                        if(m_crtl->kv_cnt++ >= m_crtl->param.kvi_wa_time)
                        {
                            m_crtl->kv_sw_flag = 1;
                            m_crtl->kv_cnt     = 0;

                            //kv delta--------------------------------------------------------------------------
                            m_crtl->kv_delta = std_gsgaindelta(m_crtl->param.kv,m_crtl->param.kv_sec,m_crtl->param.kvi_sm_time,m_crtl->param.TS*100);

                            //ki delta--------------------------------------------------------------------------
                            m_crtl->ki_delta = std_gsgaindelta(m_crtl->param.ki,m_crtl->param.ki_sec,m_crtl->param.kvi_sm_time,m_crtl->param.TS*100);
                        }
   
                    }
                    else 
                    {
                        m_crtl->kv_cnt     = 0;
                    }
                }
     
                if(m_crtl->kv_sw_flag)
                {
                    m_crtl->kv_act = std_gslaufilter(m_crtl->kv_act, m_crtl->param.kv_sec, m_crtl->kv_delta);
                    m_crtl->ki_act = std_gslaufilter(m_crtl->ki_act, m_crtl->param.ki_sec, m_crtl->ki_delta);
                    m_crtl->kv_lst = m_crtl->param.kv;
                }
                else 
                {
                    m_crtl->kv_act = std_gslaufilter(m_crtl->kv_act, m_crtl->param.kv, m_crtl->kv_delta);
                    m_crtl->ki_act = std_gslaufilter(m_crtl->ki_act, m_crtl->param.ki, m_crtl->ki_delta);
                    m_crtl->kv_lst = m_crtl->param.kv_sec;

                }

            break;
            case 2:
                //extr]
                if((m_crtl->kv_lst != m_crtl->param.kv_sec) || (m_crtl->kv_lst != m_crtl->param.kv))
                {
                    //kv delta--------------------------------------------------------------------------
                    m_crtl->kv_delta = std_gsgaindelta(m_crtl->param.kv,m_crtl->param.kv_sec,m_crtl->param.kvi_sm_time,m_crtl->param.TS*100);

                    //ki delta--------------------------------------------------------------------------
                    m_crtl->ki_delta = std_gsgaindelta(m_crtl->param.ki,m_crtl->param.ki_sec,m_crtl->param.kvi_sm_time,m_crtl->param.TS*100);
                }

                m_crtl->kv_sw_flag = m_crtl->kv_sw_ex;

                if(m_crtl->kv_sw_flag)
                {
                    m_crtl->kv_act = std_gslaufilter(m_crtl->kv_act, m_crtl->param.kv_sec, m_crtl->kv_delta);
                    m_crtl->ki_act = std_gslaufilter(m_crtl->ki_act, m_crtl->param.ki_sec, m_crtl->ki_delta);
                    m_crtl->kv_lst = m_crtl->param.kv;
                }
                else 
                {
                    m_crtl->kv_act = std_gslaufilter(m_crtl->kv_act, m_crtl->param.kv, m_crtl->kv_delta);
                    m_crtl->ki_act = std_gslaufilter(m_crtl->ki_act, m_crtl->param.ki, m_crtl->ki_delta);
                    m_crtl->kv_lst = m_crtl->param.kv_sec;
                }
            break;

            default:

            break;
        
        }
    
    }
    else 
    {
        //kv change
        if(((m_crtl->kv_lst != m_crtl->param.kv) || (m_crtl->ki_lst != m_crtl->param.ki))&& (m_crtl->kv_sw_flag == 0))
        {
            m_crtl->kv_delta = std_gsgaindelta(m_crtl->kv_act,m_crtl->param.kv,m_crtl->param.kvi_sm_time,m_crtl->param.TS*100);
            m_crtl->ki_delta = std_gsgaindelta(m_crtl->ki_act,m_crtl->param.ki,m_crtl->param.kvi_sm_time,m_crtl->param.TS*100);
            m_crtl->kv_sw_flag = 1;
        }

        //online change kv ki
        if(m_crtl->kv_sw_flag == 1)
        {
            m_crtl->kv_act = std_gslaufilter(m_crtl->kv_act, m_crtl->param.kv, m_crtl->kv_delta);
            m_crtl->ki_act = std_gslaufilter(m_crtl->ki_act, m_crtl->param.ki, m_crtl->ki_delta);

            if((m_crtl->kv_act == m_crtl->param.kv) && (m_crtl->ki_act == m_crtl->param.ki))
            {
                m_crtl->kv_lst = m_crtl->param.kv;
                m_crtl->ki_lst = m_crtl->param.ki;
                m_crtl->kv_sw_flag = 0;
            }
        }
        else
        {
            m_crtl->kv_act = m_crtl->param.kv;
            m_crtl->ki_act = m_crtl->param.ki;
        }
    }

    return SERVO_OK;
}

int16_t vel_close_loop(struct vel_ctrl *m_crtl,int32_t *m_spdr,int32_t *m_spdf,\
                                                int32_t *m_tqrp,int32_t *m_tqr)
{
    int32_t ltemp;
	int32_t trq_ff;
    m_crtl->spd_ref = *m_spdr;
    m_crtl->spd_fb  = *m_spdf;
	trq_ff = (m_tqrp != NULL) ? (*m_tqrp) : 0;

    m_crtl->spd_err = m_crtl->spd_ref - m_crtl->spd_fb;

    m_crtl->spd_err = QSATLMT(m_crtl->spd_err,0x4000000,-0x4000000);

    if((((m_crtl->spd_err) >= 0) && (m_crtl->tqr < 0)) || \
       (((m_crtl->spd_err) < 0) && (m_crtl->tqr > 0)))
    {
        m_crtl->ki_on = SERVO_ENABLE;
    }
    else
    {
        m_crtl->ki_on = SERVO_DISABLE;
    }


    //gain swwitch
    vel_gain_sw(m_crtl);


    if(SERVO_ENABLE == m_crtl->sw_flag)
    {

        //m_crtl->kp_out  = std_mulgain(m_crtl->spd_err,m_crtl->param.kv);
        m_crtl->kp_out  = std_mulgain(m_crtl->spd_err,m_crtl->kv_act);
        m_crtl->kp_out  = QSATLMT(m_crtl->kp_out,m_crtl->param.ulim_kv,m_crtl->param.llim_kv);

		//decrease
        if(SERVO_DISABLE == m_crtl->param.ki_keep)
        {
            m_crtl->ki_out = std_lowpass_filter1(0,m_crtl->param.kfil_integral,m_crtl->ki_out);
            m_crtl->iu[1] = (m_crtl->ki_out << 1);
            m_crtl->iu[0] = 0;
        }

    }
    else
    {

        m_crtl->kp_out  = std_mulgain(m_crtl->spd_err,m_crtl->kv_act);
        m_crtl->kp_out  = QSATLMT(m_crtl->kp_out,m_crtl->param.ulim_kv,m_crtl->param.llim_kv);
		
		//Ki limit value calculate Anti-windup
		ltemp = m_crtl->param.ulim_kv - m_crtl->kp_out;
		ltemp = QSATLMT(ltemp, m_crtl->param.ulim_kv, 0);
		m_crtl->param.ulim_ki = ltemp;

		ltemp = m_crtl->param.llim_kv - m_crtl->kp_out;
		ltemp = QSATLMT(ltemp, 0, m_crtl->param.llim_kv);
		m_crtl->param.llim_ki = ltemp;

#if 0 
		//When the trque is not in limitation or sign of Trque command and error is different
        if(((SERVO_ENABLE == m_crtl->ki_on) || (SERVO_FALSE == m_crtl->lim_on)))
        {
            //ltemp  = std_integral(m_crtl->spd_err,m_crtl->param.ki,m_crtl->iu);
            ltemp  = std_integral_lim(m_crtl->spd_err,m_crtl->param.ki,m_crtl->iu,m_crtl->param.ulim_ki,m_crtl->param.llim_ki);
            m_crtl->ki_out  = QSATLMT(ltemp,m_crtl->param.ulim_ki,m_crtl->param.llim_ki);
        }
#endif

        ltemp  = std_integral_lim(m_crtl->spd_err,m_crtl->ki_act,m_crtl->iu,m_crtl->param.ulim_ki,m_crtl->param.llim_ki);
        m_crtl->ki_out  = QSATLMT(ltemp,m_crtl->param.ulim_ki,m_crtl->param.llim_ki);

    }

    ltemp = m_crtl->kp_out + m_crtl->ki_out;
	m_crtl->tqr = QSATLMT(ltemp,0x2000000,-0x2000000);

    m_crtl->lim_on = (ltemp == m_crtl->tqr)?(SERVO_FALSE):(SERVO_TRUE);
    
    m_crtl->tqr_out = m_crtl->tqr + trq_ff;

    *m_tqr = m_crtl->tqr_out;

    return SERVO_OK;
}











