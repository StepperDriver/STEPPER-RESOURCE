#include "misc_config.h"
#include "pos_control_kernel.h"
#include "app_servo_object.h"
#include "std_filter.h"
#include "inter_memory_list.h"
#include "sev_fram_operate.h"
/*----------------------------[Feedforward Control Section]----------------------------*/
int16_t pos_ffd_module_init(struct ffdctrl *m_ffd,void *m_pos,void *m_curr,int16_t m_axis)
{
//temporary variables declare------------------------------------------------------------
	
    int32_t sx;
    int32_t sy;
    int32_t ltemp;
    int32_t ltemp1;
//parameters-----------------------------------------------------------------------------
    curctrl_object_t *pcurr = (curctrl_object_t *)m_curr;
	pos_ctrl_t       *p_pos = (pos_ctrl_t       *)m_pos;
    if(SERVO_ENABLE == SERVO_PARAMS_EX_MEM_EN)
    {
		sev_param_read16(OBJ_MEM_2015_01_ADDR, (uint16_t *)&m_ffd->param.mask.all, m_axis);
		sev_param_read32(OBJ_MEM_2015_02_ADDR, (uint32_t *)&m_ffd->param.ts,  m_axis);
		sev_param_read16(OBJ_MEM_2015_03_ADDR, (uint16_t *)&m_ffd->param.ffgv, m_axis);
		sev_param_read16(OBJ_MEM_2015_04_ADDR, (uint16_t *)&m_ffd->param.ffga, m_axis);
		sev_param_read32(OBJ_MEM_2015_05_ADDR, (uint32_t *)&m_ffd->param.kv,  m_axis);
		sev_param_read32(OBJ_MEM_2015_06_ADDR, (uint32_t *)&m_ffd->param.ka,  m_axis);
		sev_param_read16(OBJ_MEM_2015_07_ADDR, (uint16_t *)&m_ffd->param.un_sel, m_axis);
		sev_param_read32(OBJ_MEM_2015_08_ADDR, (uint32_t *)&m_ffd->param.tfv,  m_axis);
		sev_param_read32(OBJ_MEM_2015_09_ADDR, (uint32_t *)&m_ffd->param.tfa,  m_axis);
		sev_param_read32(OBJ_MEM_2015_0A_ADDR, (uint32_t *)&m_ffd->param.kfv,  m_axis);
		sev_param_read32(OBJ_MEM_2015_0B_ADDR, (uint32_t *)&m_ffd->param.kfa,  m_axis);
    }
    else
    {
        m_ffd->param.mask.all = 0;
        m_ffd->param.ffgv     = 100;    //100%
        m_ffd->param.ffga     = 100;    //100%
        m_ffd->param.tfv      = 16000;  //1/(2*pi*f)
        m_ffd->param.tfa      = 256000;  //1/(2*pi*f)
        m_ffd->param.ts       = 625;    //62.5us
        m_ffd->param.un_sel   = 0xF;
        m_ffd->param.maf_num  = SERVO_TRQFFD_ACC_NUM;
    }
	//set time
	m_ffd->param.ts = p_pos->param.TS;
//calcualte------------------------------------------------------------------------------
    m_ffd->param.kfv = std_pcalklpf1gain(m_ffd->param.tfv,m_ffd->param.ts,m_ffd->param.un_sel);
    m_ffd->param.kfa = std_pcalklpf1gain(m_ffd->param.tfa,m_ffd->param.ts,m_ffd->param.un_sel);
    
    //Kv
    sx = 0;
    ltemp = std_scalkxgain(6000000,m_ffd->param.ffgv,pcurr->mot.Nos,&sx,0);
    ltemp = std_pcalkxgain(ltemp,0x100000,pcurr->rsv.param.line_num_pctl,&sx,0);
    m_ffd->param.kv = std_pcalkxgain(ltemp,0x10,m_ffd->param.ts,&sx,24);

    //Ka
    sx = 0;
    ltemp = std_pcalkxmulx(m_ffd->param.ts*100,pcurr->mot.Imax,pcurr->mot.Kti,&sx);
    sy = 0;
    ltemp1 = std_pcalkxmulx(107,pcurr->mot.Jm,(100 + pcurr->mot.Jrat),&sy);
	ltemp1 = std_pcalkxmulx(ltemp1,m_ffd->param.ffga, pcurr->mot.Nos, &sy);
    m_ffd->param.ka = std_pcalkxdivx(ltemp1,sy,ltemp,sx,24);

//variables------------------------------------------------------------------------------
    m_ffd->spdff_filo = 0;
    m_ffd->spdff      = 0;
    m_ffd->spd_lst    = 0;
    m_ffd->maf_cnt    = 0;
    m_ffd->acc_trq    = 0;
    m_ffd->trqff      = 0;
    m_ffd->trqff_filo = 0;

    for(uint16_t i = 0; i< m_ffd->param.maf_num;i++)
    {
        m_ffd->trq_buf[i] = 0;
    }

//functions------------------------------------------------------------------------------

    m_ffd->func.fp_ffd_module_init = pos_ffd_module_init;
    m_ffd->func.fp_ffd_var_init    = pos_ffd_var_init;
    m_ffd->func.fp_ffd_ctrl        = pos_ffd_ctrl;


    return SERVO_OK;

}

int16_t pos_ffd_var_init(struct ffdctrl *m_ffd)
{

//variables------------------------------------------------------------------------------
    m_ffd->spdff_filo = 0;
    m_ffd->spdff      = 0;
    m_ffd->spd_lst    = 0;
    m_ffd->maf_cnt    = 0;
    m_ffd->acc_trq    = 0;
    m_ffd->trqff      = 0;
    m_ffd->trqff_filo = 0;

    for(uint16_t i = 0; i< m_ffd->param.maf_num;i++)
    {
        m_ffd->trq_buf[i] = 0;
    }

    return SERVO_OK;
}

int16_t pos_ffd_ctrl(struct ffdctrl *m_ffd,\
                            int32_t *m_dpos ,int32_t *m_vcmd,\
                            int32_t *m_spdff,int32_t *m_trqff)
{
    int32_t ltemp;

    if(0 == m_ffd->param.mask.bit.FFV)
    {
        ltemp = std_mulgain((*m_dpos),m_ffd->param.kv);
        if(0 == m_ffd->param.mask.bit.LPV)
        {
            m_ffd->spdff_filo = std_lowpass_filter1(ltemp,m_ffd->param.kfv,m_ffd->spdff_filo);
            m_ffd->spdff =  m_ffd->spdff_filo;
        }
        else
        {
            m_ffd->spdff_filo = ltemp;
            m_ffd->spdff =  ltemp;
        }
        *m_spdff = m_ffd->spdff;
    }
    else
    {
        m_ffd->spdff = 0;
        *m_spdff = m_ffd->spdff;
    }

    if(0 == m_ffd->param.mask.bit.FFA)
    {
        if(0 == m_ffd->param.mask.bit.VCMD)
        {
            ltemp = m_ffd->spdff - m_ffd->spd_lst;
            m_ffd->spd_lst = m_ffd->spdff;
        }
        else
        {
            ltemp = *m_vcmd - m_ffd->spd_lst; 
            m_ffd->spd_lst = *m_vcmd;
        }

        ltemp = std_mulgain(ltemp,m_ffd->param.ka);
        
        if(0 == m_ffd->param.mask.bit.LPA)
        {
            m_ffd->trqff_filo = std_lowpass_filter1(ltemp,m_ffd->param.kfa,m_ffd->trqff_filo);
        }
        else
        {
            m_ffd->trqff_filo = ltemp;
        }
        
        if(0 == m_ffd->param.mask.bit.MAFA)
        {
            //moving average filter
            ltemp = m_ffd->acc_trq + m_ffd->trqff_filo - m_ffd->trq_buf[m_ffd->maf_cnt];
            m_ffd->trq_buf[m_ffd->maf_cnt++] = m_ffd->trqff_filo;
            m_ffd->maf_cnt = (m_ffd->maf_cnt < m_ffd->param.maf_num) ? (m_ffd->maf_cnt): (0);
            m_ffd->acc_trq = QSATLMT(ltemp,0x3fffffff,-0x3fffffff);
            m_ffd->trqff = (m_ffd->acc_trq >> SERVO_TRQFFD_SHIF_NUM);
			*m_trqff     = m_ffd->trqff;
        }
        else
        {
			m_ffd->trqff = m_ffd->trqff_filo;
            *m_trqff = m_ffd->trqff;
        }
        
    }
    else
    {
        m_ffd->trqff = 0;
        *m_trqff = m_ffd->trqff;
    }

    return SERVO_OK;
}

/*-----------------------------[POSITION CONTROL SECTION]------------------------------*/

int16_t pos_loop_module_init(struct pos_ctrl *m_ctrl , void *m_curr,int16_t m_axis)
{
//variables declare----------------------------------------------------------------------
	(void)m_axis;
    int32_t ltemp;
    int32_t sx,kx,ky;
	//int16_t rtn = 0;
//parameters-----------------------------------------------------------------------------
    curctrl_object_t *pcur = (curctrl_object_t *)m_curr; 
    if(SERVO_ENABLE == SERVO_PARAMS_EX_MEM_EN)
    {
		sev_param_read32(OBJ_MEM_2014_01_ADDR, (uint32_t *)&m_ctrl->param.TS,  m_axis);
		sev_param_read16(OBJ_MEM_2014_02_ADDR, (uint16_t *)&m_ctrl->param.fbw,  m_axis);
		sev_param_read32(OBJ_MEM_2014_03_ADDR, (uint32_t *)&m_ctrl->param.kp,  m_axis);
		sev_param_read32(OBJ_MEM_2014_04_ADDR, (uint32_t *)&m_ctrl->param.po_ulim,  m_axis);
		sev_param_read32(OBJ_MEM_2014_05_ADDR, (uint32_t *)&m_ctrl->param.po_llim,  m_axis);

        sev_param_read32(OBJ_MEM_2014_06_ADDR, (uint32_t *)&m_ctrl->param.cfg.all,  m_axis);
		sev_param_read16(OBJ_MEM_2014_07_ADDR, (uint16_t *)&m_ctrl->param.fbw_sec,  m_axis);
		sev_param_read32(OBJ_MEM_2014_08_ADDR, (uint32_t *)&m_ctrl->param.kp_sec,  m_axis);
        sev_param_read16(OBJ_MEM_2014_09_ADDR, (uint16_t *)&m_ctrl->param.diff_coff,  m_axis);
        sev_param_read32(OBJ_MEM_2014_0A_ADDR, (uint32_t *)&m_ctrl->param.kdiff,  m_axis);
        sev_param_read32(OBJ_MEM_2014_0B_ADDR, (uint32_t *)&m_ctrl->param.fre,  m_axis);
        sev_param_read32(OBJ_MEM_2014_0C_ADDR, (uint32_t *)&m_ctrl->param.zeta,  m_axis);
        sev_param_read16(OBJ_MEM_2014_0D_ADDR, (uint16_t *)&m_ctrl->param.abs_rat,  m_axis);
        sev_param_read16(OBJ_MEM_2014_0E_ADDR, (uint16_t *)&m_ctrl->param.pos_rat,  m_axis);
        sev_param_read16(OBJ_MEM_2014_0F_ADDR, (uint16_t *)&m_ctrl->param.neg_rat,  m_axis);
        sev_param_read16(OBJ_MEM_2014_10_ADDR, (uint16_t *)&m_ctrl->param.kp_sm_time,  m_axis);
        sev_param_read16(OBJ_MEM_2014_11_ADDR, (uint16_t *)&m_ctrl->param.kp_wa_time,  m_axis);
        sev_param_read32(OBJ_MEM_2014_12_ADDR, (uint32_t *)&m_ctrl->param.kp_sw_spd_ulim,  m_axis);
        sev_param_read32(OBJ_MEM_2014_13_ADDR, (uint32_t *)&m_ctrl->param.kp_sw_spd_llim,  m_axis);
    }
    else
    {
            
        m_ctrl->param.cfg.bits.KVI_SW = 0;
        m_ctrl->param.cfg.bits.KVI_SW_MD = 0;


        m_ctrl->param.fbw     = 60;        //3Hz
        m_ctrl->param.po_ulim = 16777216;   //Q24
        m_ctrl->param.po_llim = -16777216;  //Q24
        m_ctrl->param.TS      = 625;        //62.5us

        m_ctrl->param.fbw_sec    = 100;        //10Hz
        m_ctrl->param.kp_sm_time = 20;
        m_ctrl->param.kp_wa_time = 16;

    
        m_ctrl->param.diff_coff  = 1;

        m_ctrl->param.kp_sw_spd_ulim = Q24(0.3);
        m_ctrl->param.kp_sw_spd_llim = Q24(0.1);


        
        m_ctrl->param.abs_rat = Q12(1);        
        m_ctrl->param.pos_rat = Q12(1);        
        m_ctrl->param.neg_rat = Q12(1);

        //
        m_ctrl->param.fre  = 1000;
        m_ctrl->param.zeta = 707;
    }
/*-------------------------------------------------------------------------------------*/
/*------------------------[Position control gain calculate]----------------------------*/
/*               2*pi                                                                   */
/*  Kfbpls =  -----------        [rad/pulse]                                           */
/*             line_num(Encoder resolution)                                            */
/*-------------------------------------------------------------------------------------*/
/*         Kfbpls * 2^24      60                     1                                 */
/*  Kp = ---------------- *-------- *2*pi*frequency*----                               */
/*           overspeed       2*pi                    10                                */
/*-------------------------------------------------------------------------------------*/ 

//first
    sx = 0;
    ltemp = std_scalkxgain(m_ctrl->param.fbw,603,pcur->mot.Nos,&sx,0);
    m_ctrl->param.kp = std_pcalkxgain(ltemp,0x100000,pcur->rsv.param.line_num_pctl,&sx,24);

//second
    sx = 0;
    ltemp = std_scalkxgain(m_ctrl->param.fbw_sec,603,pcur->mot.Nos,&sx,0);
    m_ctrl->param.kp_sec = std_pcalkxgain(ltemp,0x100000,pcur->rsv.param.line_num_pctl,&sx,24);

//kp delta
    m_ctrl->kp_delta = std_gsgaindelta(m_ctrl->param.kp,m_ctrl->param.kp_sec,m_ctrl->param.kp_sm_time,m_ctrl->param.TS*100);

//kd
    sx = 0;
    ltemp = std_scalkxgain(m_ctrl->param.diff_coff,96,pcur->mot.Nos,&sx,0);
    m_ctrl->param.kdiff = std_pcalkxgain(ltemp,10486,pcur->rsv.param.line_num_pctl,&sx,24);

    sx = 0;
    ltemp = std_scalkxgain(1000,96,pcur->mot.Nos,&sx,0);
    m_ctrl->param.pulse_to_pu = std_pcalkxgain(ltemp,10486,pcur->rsv.param.line_num_pctl,&sx,24);
     

//lpf
    std_pcalkdiffgain(m_ctrl->param.fre, m_ctrl->param.zeta, m_ctrl->param.TS * 100, m_ctrl->param.kd, 0xF0);

//lim
    kx = (int32_t)m_ctrl->param.abs_rat * m_ctrl->param.pos_rat;
    ky = -((int32_t)m_ctrl->param.abs_rat * m_ctrl->param.neg_rat);

    m_ctrl->param.po_ulim = QSATLMT(kx,0x04000000,0);
    m_ctrl->param.po_llim = QSATLMT(ky,0,-0x04000000);


//variable ------------------------------------------------------------------------------
    m_ctrl->kp_act     = m_ctrl->param.kp;
    m_ctrl->kp_lst     = m_ctrl->param.kp;
    m_ctrl->kp_cnt     = 0;
    m_ctrl->kp_sw_flag = 0;
    m_ctrl->kp_sw_ex   = 0;

    m_ctrl->kp_out = 0;
    m_ctrl->kd_out = 0;
    m_ctrl->perro = 0;
    m_ctrl->spdr = 0;
	m_ctrl->mot_pos     = 0;
	m_ctrl->mot_pos_lst = 0;
	m_ctrl->mot_dpos    = 0;
	m_ctrl->pos_ref_acc = 0;
	m_ctrl->pos_fb_acc  = 0;
    m_ctrl->pos_err     = 0;
    m_ctrl->spd_pu      = 0;


    m_ctrl->diff_pos_ref = 0;
    m_ctrl->dout[0] = 0;
    m_ctrl->dout[1] = 0;
    m_ctrl->dout[2] = 0;

//functions------------------------------------------------------------------------------

    m_ctrl->func.fp_pos_loop_module_init = pos_loop_module_init;
    m_ctrl->func.fp_pos_loop_var_init    = pos_loop_var_init;
    m_ctrl->func.fp_pos_close_loop       = pos_close_loop;
	m_ctrl->func.fp_pos_delta_feedback   = pos_delta_feedback;

    return SERVO_OK;
}


int16_t pos_loop_var_init(struct pos_ctrl *m_ctrl , void *m_curr)
{
	curctrl_object_t *p_cur = (curctrl_object_t *)m_curr;
//variable ------------------------------------------------------------------------------
    m_ctrl->kp_out = 0;
    m_ctrl->kd_out = 0;
    m_ctrl->perro = 0;
    m_ctrl->spdr = 0;
	m_ctrl->mot_pos     = p_cur->rsv.acc_enc_fb2;
	m_ctrl->mot_pos_lst = m_ctrl->mot_pos;
	m_ctrl->mot_dpos    = 0;
	m_ctrl->pos_ref_acc = 0;
	m_ctrl->pos_fb_acc  = 0;
    m_ctrl->pos_err     = 0;
    m_ctrl->spd_pu      = 0;


    m_ctrl->kp_delta = std_gsgaindelta(m_ctrl->param.kp,m_ctrl->param.kp_sec,\
                            m_ctrl->param.kp_sm_time,m_ctrl->param.TS*100);

    m_ctrl->kp_act     = m_ctrl->param.kp;
    m_ctrl->kp_lst     = m_ctrl->param.kp;
    m_ctrl->kp_cnt     = 0;
    m_ctrl->kp_sw_flag = 0;
    m_ctrl->kp_sw_ex   = 0;

    m_ctrl->diff_pos_ref = 0;
    m_ctrl->dout[0] = 0;
    m_ctrl->dout[1] = 0;
    m_ctrl->dout[2] = 0;

    return SERVO_OK;
}


static inline int16_t pos_gain_sw(struct pos_ctrl *m_ctrl)
{

    if(m_ctrl->param.cfg.bits.KVI_SW)
    {

        switch (m_ctrl->param.cfg.bits.KVI_SW_MD) 
        {
            case 0:

                if((QABS(m_ctrl->spd_pu) >= m_ctrl->param.kp_sw_spd_ulim) && (m_ctrl->kp_sw_flag != 1))
                {
                    if(m_ctrl->kp_cnt++ >= m_ctrl->param.kp_wa_time)
                    {
                        m_ctrl->kp_sw_flag = 1;
                        m_ctrl->kp_cnt     = 0;

                        //kp delta--------------------------------------------------------------------------
                        m_ctrl->kp_delta = std_gsgaindelta(m_ctrl->param.kp,m_ctrl->param.kp_sec,m_ctrl->param.kp_sm_time,m_ctrl->param.TS*100);

                    }
                }
                else if ((QABS(m_ctrl->spd_pu) <= m_ctrl->param.kp_sw_spd_llim) && (m_ctrl->kp_sw_flag != 0))
                {
                    if(m_ctrl->kp_cnt++ >= m_ctrl->param.kp_wa_time)
                    {
                        m_ctrl->kp_sw_flag = 0;
                        m_ctrl->kp_cnt     = 0;
                        //kp delta--------------------------------------------------------------------------
                        m_ctrl->kp_delta = std_gsgaindelta(m_ctrl->param.kp,m_ctrl->param.kp_sec,m_ctrl->param.kp_sm_time,m_ctrl->param.TS*100);
                    }
                }
                else 
                {
                    m_ctrl->kp_cnt = 0;;
                }
                
                if(m_ctrl->kp_sw_flag)
                {
                    m_ctrl->kp_act = std_gslaufilter(m_ctrl->kp_act, m_ctrl->param.kp_sec, m_ctrl->kp_delta);
                    m_ctrl->kp_lst = m_ctrl->param.kp;
                }
                else 
                {
                    m_ctrl->kp_act = std_gslaufilter(m_ctrl->kp_act, m_ctrl->param.kp, m_ctrl->kp_delta);
                    m_ctrl->kp_lst = m_ctrl->param.kp_sec;

                }

            break;

            case 1:

                if(m_ctrl->kp_sw_flag)
                {

                    if((QABS(m_ctrl->spd_pu) < m_ctrl->param.kp_sw_spd_llim) || (QABS(m_ctrl->spd_pu) > m_ctrl->param.kp_sw_spd_ulim))
                    {
                        if(m_ctrl->kp_cnt++ >= m_ctrl->param.kp_wa_time)
                        {
                            m_ctrl->kp_sw_flag = 0;
                            m_ctrl->kp_cnt     = 0;

                            //kp delta--------------------------------------------------------------------------
                            m_ctrl->kp_delta = std_gsgaindelta(m_ctrl->param.kp,m_ctrl->param.kp_sec,m_ctrl->param.kp_sm_time,m_ctrl->param.TS*100);
                        }
   
                    }
                    else 
                    {
                        m_ctrl->kp_cnt     = 0;
                    }     
                }
                else 
                {
                    if((QABS(m_ctrl->spd_pu) >= m_ctrl->param.kp_sw_spd_llim) && (QABS(m_ctrl->spd_pu) <= m_ctrl->param.kp_sw_spd_ulim))
                    {
                        if(m_ctrl->kp_cnt++ >= m_ctrl->param.kp_wa_time)
                        {
                            m_ctrl->kp_sw_flag = 1;
                            m_ctrl->kp_cnt     = 0;

                            //kp delta--------------------------------------------------------------------------
                            m_ctrl->kp_delta = std_gsgaindelta(m_ctrl->param.kp,m_ctrl->param.kp_sec,m_ctrl->param.kp_sm_time,m_ctrl->param.TS*100);

                        }
   
                    }
                    else 
                    {
                        m_ctrl->kp_cnt     = 0;
                    }
                }
     
                if(m_ctrl->kp_sw_flag)
                {
                    m_ctrl->kp_act = std_gslaufilter(m_ctrl->kp_act, m_ctrl->param.kp_sec, m_ctrl->kp_delta);
                    m_ctrl->kp_lst = m_ctrl->param.kp;
                }
                else 
                {
                    m_ctrl->kp_act = std_gslaufilter(m_ctrl->kp_act, m_ctrl->param.kp, m_ctrl->kp_delta);
                    m_ctrl->kp_lst = m_ctrl->param.kp_sec;

                }

            break;
            case 2:
                //extr]
                if((m_ctrl->kp_lst != m_ctrl->param.kp_sec) || (m_ctrl->kp_lst != m_ctrl->param.kp))
                {
                    //kp delta--------------------------------------------------------------------------
                    m_ctrl->kp_delta = std_gsgaindelta(m_ctrl->param.kp,m_ctrl->param.kp_sec,m_ctrl->param.kp_sm_time,m_ctrl->param.TS*100);

                }

                m_ctrl->kp_sw_flag = m_ctrl->kp_sw_ex;

                if(m_ctrl->kp_sw_flag)
                {
                    m_ctrl->kp_act = std_gslaufilter(m_ctrl->kp_act, m_ctrl->param.kp_sec, m_ctrl->kp_delta);
                    m_ctrl->kp_lst = m_ctrl->param.kp;
                }
                else 
                {
                    m_ctrl->kp_act = std_gslaufilter(m_ctrl->kp_act, m_ctrl->param.kp, m_ctrl->kp_delta);
                    m_ctrl->kp_lst = m_ctrl->param.kp_sec;
                }
            break;

            default:

            break;
        
        }
    
    }
    else 
    {
        //kp change
        if((m_ctrl->kp_lst != m_ctrl->param.kp)&& (m_ctrl->kp_sw_flag == 0))
        {
            m_ctrl->kp_delta = std_gsgaindelta(m_ctrl->kp_act,m_ctrl->param.kp,m_ctrl->param.kp_sm_time,m_ctrl->param.TS*100);
            m_ctrl->kp_sw_flag = 1;
        }

        //online change kp ki
        if(m_ctrl->kp_sw_flag == 1)
        {
            m_ctrl->kp_act = std_gslaufilter(m_ctrl->kp_act, m_ctrl->param.kp, m_ctrl->kp_delta);

            if(m_ctrl->kp_act == m_ctrl->param.kp)
            {
                m_ctrl->kp_lst = m_ctrl->param.kp;
                m_ctrl->kp_sw_flag = 0;
            }
        }
        else
        {
            m_ctrl->kp_act = m_ctrl->param.kp;
        }
    }

    return SERVO_OK;
}


int16_t pos_delta_feedback(struct pos_ctrl *m_ctrl,void *m_cur,int32_t *m_posfb)
{
	servo_object_t *p_obj = (servo_object_t *)m_cur;

	//if((0 == p_obj->pos.param.mask.bit.FULL_CLOSE) && (0 == p_obj->cur.rsv.param.maskflag.bit.SENC))
	//{
		//second encoder
		m_ctrl->mot_pos     = p_obj->cur.rsv.acc_enc_fb2;
		m_ctrl->mot_dpos    = m_ctrl->mot_pos - m_ctrl->mot_pos_lst;
		m_ctrl->mot_pos_lst = m_ctrl->mot_pos;
	//}
	//else 
	//{
	//	//first encoder 
	//	m_ctrl->mot_pos     = p_obj->cur.rsv.acc_enc_fb;
	//	m_ctrl->mot_dpos    = m_ctrl->mot_pos - m_ctrl->mot_pos_lst;
	//	m_ctrl->mot_pos_lst = m_ctrl->mot_pos;
	//}

	*m_posfb = m_ctrl->mot_dpos;
	
	return SERVO_OK;
}


int16_t pos_close_loop(struct pos_ctrl *m_ctrl , int32_t *m_posr,int32_t *m_posf,\
                                    int32_t *m_spdrff,int32_t *m_spdr)
{
    int32_t ltemp;
	int32_t spd_ff;
	m_ctrl->pos_ref = (*m_posr);
	m_ctrl->pos_fb  = (*m_posf);
	
	m_ctrl->pos_ref_acc += m_ctrl->pos_ref;
	m_ctrl->pos_fb_acc  += m_ctrl->pos_fb;

	spd_ff = (m_spdrff != NULL) ? (*m_spdrff) : 0;

    //diff
    m_ctrl->spd_diff = std_posdiff_filter2(&m_ctrl->diff_pos_ref,m_ctrl->pos_ref,m_ctrl->param.kd, m_ctrl->dout);
    
    //get spd
    m_ctrl->spd_pu = std_mulgain(m_ctrl->spd_diff, m_ctrl->param.pulse_to_pu);
    //gain calculate
    pos_gain_sw(m_ctrl);

	//dpref - dpfb
    ltemp = m_ctrl->pos_ref - m_ctrl->pos_fb;
	
	//erro integral
    m_ctrl->perro += ltemp;
    m_ctrl->pos_err = m_ctrl->pos_ref_acc - m_ctrl->pos_fb_acc;

    ltemp = std_mulgain(m_ctrl->pos_err,m_ctrl->kp_act);
    m_ctrl->kp_out = QSATLMT(ltemp , m_ctrl->param.po_ulim,m_ctrl->param.po_llim);

    ltemp = std_mulgain(m_ctrl->spd_diff, m_ctrl->param.kdiff);
    m_ctrl->kd_out = QSATLMT(ltemp , m_ctrl->param.po_ulim,m_ctrl->param.po_llim);

    //m_ctrl->spdr = m_ctrl->kp_out;

    if(m_ctrl->param.cfg.bits.PD_MODE == 1)
    {
        ltemp =  m_ctrl->kp_out + m_ctrl->kd_out;
        m_ctrl->spdr = QSATLMT(ltemp , m_ctrl->param.po_ulim,m_ctrl->param.po_llim);
    }
    else 
    {
        m_ctrl->spdr = m_ctrl->kp_out;
    }

    *m_spdr = m_ctrl->spdr + spd_ff;

    return SERVO_OK;
}




/*-----------------------------[Electronic Gear Section]------------------------------*/
int16_t pos_egear_param_cal(struct pos_egear *m_egear)
{
	uint32_t k1,k2;
	uint32_t g1,g2;

	//electronic gear numerator value select external
	if((m_egear->param.anu_sel == ELE_EGEAR_FIRST)       && (m_egear->param.anu[0] != 0))
	{
		m_egear->param.A = m_egear->param.anu[0];
	}
	else if((m_egear->param.anu_sel == ELE_EGEAR_SECOND) && (m_egear->param.anu[1] != 0))
	{
		m_egear->param.A = m_egear->param.anu[1];
	}
	else if((m_egear->param.anu_sel == ELE_EGEAR_THIRD)  && (m_egear->param.anu[2] != 0))
	{
		m_egear->param.A = m_egear->param.anu[2];
	}
	else 
	{
		m_egear->param.A = m_egear->param.A;
	}

	//pcmd convert parameters
	k1 = m_egear->param.B/m_egear->param.A;
	k2 = std_divua((m_egear->param.B%m_egear->param.A),m_egear->param.A,31);
	
	//pulse convert parameters
	g1 = m_egear->param.A/m_egear->param.B;
	g2 = std_divua((m_egear->param.A%m_egear->param.B),m_egear->param.B,31);

	//parameters set
	m_egear->param.k1 = k1;
	m_egear->param.k2 = k2;
	m_egear->param.g1 = g1;
	m_egear->param.g2 = g2;

	return SERVO_OK;
}

int16_t pos_egear_init(struct pos_egear *m_egear,void *m_obj,int16_t m_axis)
{
	(void)m_axis;
	(void)m_obj;
	//uint32_t k1,k2;
	//uint32_t g1,g2;

	////pcmd convert parameters
	//k1 = m_egear->param.B/m_egear->param.A;
	//k2 = std_divua((m_egear->param.B%m_egear->param.A),m_egear->param.A,31);
	
	////pulse convert parameters
	//g1 = m_egear->param.A/m_egear->param.B;
	//g2 = std_divua((m_egear->param.A%m_egear->param.B),m_egear->param.B,31);

	////parameters set
	//m_egear->param.k1 = k1;
	//m_egear->param.k2 = k2;
	//m_egear->param.g1 = g1;
	//m_egear->param.g2 = g2;
	pos_egear_param_cal(m_egear);

	//function set
	m_egear->func.fp_egear_init      = pos_egear_init;
	m_egear->func.fp_egear_var_init  = pos_egear_var_init;
	m_egear->func.fp_pcmd_egear      = pos_pcmd_egear;
	m_egear->func.fp_vcmd_egear      = pos_vcmd_egear;
	m_egear->func.fp_vfb_rvscnv      = pos_vfb_rvscnv;
	m_egear->func.fp_egear_rvscnv    = pos_egear_rvscnv;
	m_egear->func.fp_egear_perrocala = pos_egear_perrocala;
	m_egear->func.fp_egear_perrocalx = pos_egear_perrocalx;

	
	return SERVO_OK;

}


int16_t pos_egear_var_init(struct pos_egear *m_egear)
{


	m_egear->pcmda    = 0;
	m_egear->pcmdb    = 0;
	m_egear->pcmd_rem = 0;

	m_egear->vcmda    = 0;
	m_egear->vcmdb    = 0;
	m_egear->vcmd_rem = 0;

	m_egear->plsin    = 0;
	m_egear->plsout   = 0;
	m_egear->pls_rem  = 0;

	m_egear->vfbin    = 0;
	m_egear->vfbout   = 0;
	m_egear->vfb_rem  = 0;

	m_egear->perrb    = 0;
	m_egear->perb64[0] = 0;
	m_egear->perb64[1] = 0;

	m_egear->perra.per32a  = 0;
	m_egear->perra.per32ax = 0;
	m_egear->perra.per32mx = 0;
	m_egear->perra.per32s  = 0;
	m_egear->perra.per32sx = 0;	
	m_egear->perra.per64[0]= 0;
	m_egear->perra.per64[1]= 0;
	m_egear->perra.perr64  = 0;
	m_egear->perra.pfbkb   = 0;
	m_egear->perra.pfbkrem = 0;

	return SERVO_OK;

}


int16_t pos_pcmd_egear(struct pos_egear *m_egear,int32_t *m_pcmda,int32_t *m_pcmdb)
{
	int32_t wk1[2] = {0};
	int32_t wk2[2] = {0};

	m_egear->pcmda = (*m_pcmda);
	
	//position command calculate
	//pcmdb = pcmda*k1 + (pcmd *k2) >> 31;
	QMUL3232(m_egear->pcmda,m_egear->param.k1,wk1);
	QMUL3232(m_egear->pcmda,m_egear->param.k2,wk2);
	m_egear->pcmdb = wk1[0] + (wk2[1] << 1) + ((uint32_t)wk2[0] >> 31);
	
	//remainder += B* pcmda - A*pcmdb
	QMUL3232(m_egear->pcmda,m_egear->param.B,wk1);
	QMUL3232(m_egear->pcmdb,m_egear->param.A,wk2);
	m_egear->pcmd_rem += ((uint32_t)wk1[0] - (uint32_t)wk2[0]);

	//remainder check (-A/2) <= pcmdrem < (A/2)
	if(m_egear->pcmd_rem < 0) 
	{
		--m_egear->pcmdb;
		m_egear->pcmd_rem += m_egear->param.A;
	}

	if(m_egear->pcmd_rem >= m_egear->param.A) 
	{
		++m_egear->pcmdb;
		m_egear->pcmd_rem -= m_egear->param.A;
	}

	if(m_egear->pcmd_rem >= ((m_egear->param.A + 1) >> 1)) 
	{
		++m_egear->pcmdb;
		m_egear->pcmd_rem -= m_egear->param.A;
	}

	*m_pcmdb = m_egear->pcmdb;

	return SERVO_OK;

}

int16_t pos_vcmd_egear(struct pos_egear *m_egear,int32_t *m_vcmda,int32_t *m_vcmdb)
{
	int32_t wk1[2] = {0};
	int32_t wk2[2] = {0};

	m_egear->vcmda = (*m_vcmda);
	
	//position command calculate
	//pcmdb = pcmda*k1 + (pcmd *k2) >> 31;
	QMUL3232(m_egear->vcmda,m_egear->param.k1,wk1);
	QMUL3232(m_egear->vcmda,m_egear->param.k2,wk2);
	m_egear->vcmdb = wk1[0] + (wk2[1] << 1) + ((uint32_t)wk2[0] >> 31);
	
	//remainder += B* vcmda - A*pcmdb
	QMUL3232(m_egear->vcmda,m_egear->param.B,wk1);
	QMUL3232(m_egear->vcmda,m_egear->param.A,wk2);
	m_egear->vcmd_rem += ((uint32_t)wk1[0] - (uint32_t)wk2[0]);

	//remainder check (-A/2) <= pcmdrem < (A/2)
	if(m_egear->vcmd_rem < 0) 
	{
		--m_egear->vcmdb;
		m_egear->vcmd_rem += m_egear->param.A;
	}

	if(m_egear->vcmd_rem >= m_egear->param.A) 
	{
		++m_egear->vcmdb;
		m_egear->vcmd_rem -= m_egear->param.A;
	}

	if(m_egear->vcmd_rem >= ((m_egear->param.A + 1) >> 1)) 
	{
		++m_egear->vcmdb;
		m_egear->vcmd_rem -= m_egear->param.A;
	}

	*m_vcmdb = m_egear->vcmdb;

	return SERVO_OK;

}

int16_t pos_vfb_rvscnv(struct pos_egear *m_egear,int32_t *m_vfbin,int32_t *m_vfbout)
{
	int32_t wk1[2] = {0};
	int32_t wk2[2] = {0};

	m_egear->vfbin = *m_vfbin;
	
	//m_plsout = g1*vfbin + ((g2*vfbin)>>31);
	QMUL3232(m_egear->vfbin, m_egear->param.g1,wk1);
	QMUL3232(m_egear->vfbin, m_egear->param.g2,wk2);
	m_egear->vfbout = wk1[0] + (wk2[1] << 1) + ((uint32_t)wk2[0] >> 31);

	//remainder vfbrem = vfbrem + ( A*vfbin - B*vfbout )
	//QMUL3232(m_egear->vfbin,m_egear->param.A,wk1);
	//QMUL3232(m_egear->vfbout,m_egear->param.B,wk2);
	//m_egear->vfb_rem += ((uint32_t)wk1[0] - (uint32_t)wk2[0]);

	////remainder check (-B/2) <= vfbrem < (B/2)
	//if(m_egear->vfb_rem < 0) 
	//{
	//	--m_egear->vfbout;
	//	m_egear->vfb_rem += m_egear->param.B;
	//}

	//if(m_egear->vfb_rem >= m_egear->param.B) 
	//{
	//	++m_egear->vfbout;
	//	m_egear->vfb_rem -= m_egear->param.B;
	//}

	//if(m_egear->vfb_rem >= ((m_egear->param.B + 1) >> 1)) 
	//{
	//	++m_egear->vfbout;
	//	m_egear->vfb_rem -= m_egear->param.B;
	//}

	*m_vfbout = m_egear->vfbout;

	return SERVO_OK;

}

//rv=(A/B)*inpls
int16_t pos_egear_rvscnv(struct pos_egear *m_egear,int32_t *m_plsin,int32_t *m_plsout)
{
	int32_t wk1[2] = {0};
	int32_t wk2[2] = {0};

	m_egear->plsin = *m_plsin;
	
	//m_plsout = g1*m_plsin + ((g2*m_plsin)>>31);
	QMUL3232(m_egear->plsin, m_egear->param.g1,wk1);
	QMUL3232(m_egear->plsin, m_egear->param.g2,wk2);
	m_egear->plsout = wk1[0] + (wk2[1] << 1) + ((uint32_t)wk2[0] >> 31);

	//remainder plsrem = plsrem + ( A*m_plsin - B*m_plsout )
	QMUL3232(m_egear->plsin,m_egear->param.A,wk1);
	QMUL3232(m_egear->plsout,m_egear->param.B,wk2);
	m_egear->pls_rem += ((uint32_t)wk1[0] - (uint32_t)wk2[0]);

	//remainder check (-B/2) <= pls_rem < (B/2)
	if(m_egear->pls_rem < 0) 
	{
		--m_egear->plsout;
		m_egear->pls_rem += m_egear->param.B;
	}

	if(m_egear->pls_rem >= m_egear->param.B) 
	{
		++m_egear->plsout;
		m_egear->pls_rem -= m_egear->param.B;
	}

	if(m_egear->pls_rem >= ((m_egear->param.B + 1) >> 1)) 
	{
		++m_egear->plsout;
		m_egear->pls_rem -= m_egear->param.B;
	}

	*m_plsout = m_egear->plsout;

	return SERVO_OK;

}


int16_t pos_egear_perrocala(struct pos_egear *m_egear,int32_t *m_pcmda,int32_t *m_pfbka)
{
	
	int64_t perrx;
	int32_t carry;
	int32_t wk1[2] = {0};
    int32_t wk2[2] = {0};
	
	//FB
	QMUL3232(m_egear->param.g1,(*m_pfbka),wk1);
	QMUL3232(m_egear->param.g2,(*m_pfbka),wk2);
	m_egear->perra.pfbkb = wk1[0] + (wk2[1]<<1) + ((uint32_t)wk2[0]>>31);//1= 32 - 31
	QMUL3232(m_egear->param.A, (*m_pfbka), wk1);
	QMUL3232(m_egear->param.B, m_egear->perra.pfbkb, wk2);
	m_egear->perra.pfbkrem = m_egear->perra.pfbkrem + ((uint32_t)wk1[0] - (uint32_t)wk2[0]);
	
	if(m_egear->perra.pfbkrem < 0)
	{
		--(m_egear->perra.pfbkb);
		m_egear->perra.pfbkrem += m_egear->param.B;
	}
	if(m_egear->perra.pfbkrem >= m_egear->param.B)
	{
		++(m_egear->perra.pfbkb);
		m_egear->perra.pfbkrem -= m_egear->param.B;
	}
	if(m_egear->perra.pfbkrem >= ((m_egear->param.B + 1) >> 1))
	{
		++(m_egear->perra.pfbkb);
		m_egear->perra.pfbkrem -= m_egear->param.B;
	}
	
	//error
	perrx = *m_pcmda - m_egear->perra.pfbkb;

	//m_egear->perra.perr64 = m_egear->perra.perr64 + (int64_t)perrx;
	
	//perrx = QSATLMT(m_egear->perra.perr64, 0x3FFFFFFF, -0x40000000);
	//perrx = (int64_t)(m_egear->perra.perr64 >> 30);
	//if(perrx > 0)//max
	//{
	//	m_egear->perra.per32s =  0x3FFFFFFF;
	//}
	//else if (perrx < -1)//min 
	//{
	//	m_egear->perra.per32s =  -0x40000000;
	//}
	//else 
	//{
	//	m_egear->perra.per32s = (int32_t)(m_egear->perra.perr64 & 0xFFFFFFFF);
	//}

	carry = (((uint32_t)(m_egear->perra.per64[0] + perrx)) < ((uint32_t)m_egear->perra.per64[0]));
	m_egear->perra.per64[0] += perrx;
	m_egear->perra.per64[1] += ((perrx >> 31) + carry);
	perrx = (m_egear->perra.per64[1]<<2) + (((uint32_t)m_egear->perra.per64[0])>>30);

	if( perrx > 0) 
	{
		m_egear->perra.per32s =  0x3FFFFFFF;//max
	}
	else if( perrx < -1 ) 
	{
		m_egear->perra.per32s = -0x40000000;//mix
	}
	else                  
	{
		m_egear->perra.per32s =  m_egear->perra.per64[0];
	}

	//abs
	m_egear->perra.per32a = (m_egear->perra.per32s>=0)? m_egear->perra.per32s : -m_egear->perra.per32s;


	m_egear->perra.per32sx = m_egear->perra.per32s;
	if( (m_egear->perra.pfbkrem < 0)&&( m_egear->perra.per32s >= 0) ) m_egear->perra.per32sx += 1;
	if( (m_egear->perra.pfbkrem > 0)&&( m_egear->perra.per32s <= 0) ) m_egear->perra.per32sx -= 1;
	m_egear->perra.per32ax = (m_egear->perra.per32sx>=0)? m_egear->perra.per32sx : -m_egear->perra.per32sx;

	m_egear->perra.per32mx = (m_egear->perra.per32s==0)? 0 : m_egear->perra.per32sx;


	return SERVO_OK;

}



int16_t pos_egear_perrocalx(struct pos_egear *m_egear,int32_t *m_pcmdx,int32_t *m_pfbkx)
{

	int32_t perrx;
	int32_t carry;
	int32_t perrchk;

	perrx = (*m_pcmdx) - (*m_pfbkx);
	carry = (((uint32_t)(m_egear->perb64[0] + perrx)) < (uint32_t)m_egear->perb64[0]);
	
	m_egear->perb64[0] += (perrx);
	m_egear->perb64[1] += ((perrx >> 31) + carry);
	
	perrchk = (m_egear->perb64[1] << 2) + ((uint32_t)m_egear->perb64[0] >> 30);

	if(perrchk > 0) //max
	{
		m_egear->perrb = 0x3fffffff;
	}
	else if(perrchk < -1)//min 
	{
		m_egear->perrb = -0x40000000;
	}
	else 
	{
		m_egear->perrb = m_egear->perb64[0];
	}
	

	return SERVO_OK;

}


