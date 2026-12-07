#include "cur_flux_phase_adjust.h"
#include "app_servo_object.h"
#include "inter_memory_list.h"
#include "sev_fram_operate.h"


int16_t flux_pos_adjust_init(struct flux_adjust *m_fpj,void *m_obj,int16_t m_axis)
{
//temporary------------------------------------------------------------------------------
    int64_t lltemp;
    servo_object_t *p_obj = (servo_object_t *)m_obj;
//parameters-----------------------------------------------------------------------------
    if(SERVO_PARAMS_EX_MEM_EN == SERVO_ENABLE)
    {

        //DONE:get parameters from external memory
		sev_param_read16(OBJ_MEM_2019_01_ADDR, (uint16_t *)&m_fpj->param.mask.all,  m_axis);
		sev_param_read16(OBJ_MEM_2019_02_ADDR, (uint16_t *)&m_fpj->param.mode,  m_axis);
		sev_param_read16(OBJ_MEM_2019_03_ADDR, (uint16_t *)&m_fpj->param.times,  m_axis);
		sev_param_read16(OBJ_MEM_2019_04_ADDR, (uint16_t *)&m_fpj->param.pbd_mes_times,  m_axis);
		sev_param_read16(OBJ_MEM_2019_05_ADDR, (uint16_t *)&m_fpj->param.pbd_mes_lim,  m_axis);
		sev_param_read16(OBJ_MEM_2019_06_ADDR, (uint16_t *)&m_fpj->param.pbd_ud_ulim,  m_axis);
		sev_param_read16(OBJ_MEM_2019_07_ADDR, (uint16_t *)&m_fpj->param.pbd_delay_tim,  m_axis);
		sev_param_read16(OBJ_MEM_2019_08_ADDR, (uint16_t *)&m_fpj->param.pbd_lim_divs,  m_axis);
    
        sev_param_read32(OBJ_MEM_2019_09_ADDR, (uint32_t *)&m_fpj->param.klpf_dfpe,  m_axis);
        sev_param_read16(OBJ_MEM_2019_0A_ADDR, (uint16_t *)&m_fpj->param.fp_stop_spd_lim,  m_axis);
        sev_param_read16(OBJ_MEM_2019_0B_ADDR, (uint16_t *)&m_fpj->param.dfpe_lim,  m_axis);
        sev_param_read16(OBJ_MEM_2019_0C_ADDR, (uint16_t *)&m_fpj->param.fp_err_lim,  m_axis);
        sev_param_read16(OBJ_MEM_2019_0D_ADDR, (uint16_t *)&m_fpj->param.fp_delay_time,  m_axis);
        sev_param_read16(OBJ_MEM_2019_0E_ADDR, (uint16_t *)&m_fpj->param.kpf,  m_axis);
        sev_param_read16(OBJ_MEM_2019_0F_ADDR, (uint16_t *)&m_fpj->param.kif,  m_axis);
        sev_param_read16(OBJ_MEM_2019_10_ADDR, (uint16_t *)&m_fpj->param.kdf,  m_axis);
        sev_param_read32(OBJ_MEM_2019_11_ADDR, (uint32_t *)&m_fpj->param.do_fp_lim,  m_axis);
        sev_param_read32(OBJ_MEM_2019_12_ADDR, (uint32_t *)&m_fpj->param.dp_fp_lim,  m_axis);
        sev_param_read32(OBJ_MEM_2019_13_ADDR, (uint32_t *)&m_fpj->param.di_fp_lim,  m_axis);


    }
    else
    {
        m_fpj->param.mask.all = 0x0000;
		m_fpj->param.mask.bit.PBD = 1;	//close the phase break detect
        m_fpj->param.mask.bit.LR  = 1;

        m_fpj->param.mode     = FLUX_ADJUST_SLOW_MODE;
        //m_fpj->param.mode     = FLUX_ADJUST_BST_MODE;
        //m_fpj->param.mode     = FLUX_ADJUST_CLOSE_MODE;
        m_fpj->param.times    = 8000;

        m_fpj->param.pbd_mes_times = 8;
        m_fpj->param.pbd_mes_lim = 150;
        m_fpj->param.pbd_ud_ulim = 3000;
        m_fpj->param.pbd_delay_tim = 4000;
        m_fpj->param.pbd_lim_divs  = 10;

        m_fpj->param.dfpe_lim   = 32;
        m_fpj->param.fp_err_lim = 32;
        m_fpj->param.klpf_dfpe  = Q24(0.1);
        m_fpj->param.fp_stop_spd_lim = 32;
        m_fpj->param.fp_delay_time = 320;
        m_fpj->param.kpf = 16;
        m_fpj->param.kif = 10;
        m_fpj->param.kdf = 16;

        m_fpj->param.do_fp_lim = 524288;
        m_fpj->param.dp_fp_lim = 524288;
        m_fpj->param.di_fp_lim = (524288 << 10);
        
    }


/*-------------------------------------------------------------------------------------*/
/*                   line_num                                                           */
/*  rad->pos = -------------------   Q15                                              */
/*                 65536 * PPN                                                        */
/*-------------------------------------------------------------------------------------*/
    m_fpj->param.kephi_to_pos = p_obj->cur.rsv.param.line_num /(p_obj->cur.mot.PPN << 1);

    m_fpj->param.lr_delta = ((int64_t)m_fpj->param.lr_fre <<20) * (int64_t)p_obj->cur.mot.TS / 1000000000;
    
    m_fpj->param.lr_ki = std_pcalkxgain(2, p_obj->cur.mot.TS, 1000000000, NULL, 24);
    
//variables------------------------------------------------------------------------------
    //phase break detection
    m_fpj->pbd_cnt = 0;
    m_fpj->pbd_ia  = 0;
    m_fpj->pbd_ib  = 0;
    m_fpj->pbd_ic  = 0;

    m_fpj->pbd_ud  = 100;
    m_fpj->pbd_uq  = 0;

    m_fpj->pbd_adj_flag  = SERVO_FALSE;
    m_fpj->pbd_hold_flag = SERVO_FALSE;
    

    //flux adjust   
    m_fpj->flux_adj_flag = SERVO_FALSE;
	m_fpj->flux_adj_start = SERVO_FALSE;
    m_fpj->flux_cnt = 0;
    m_fpj->cur_ref  = 0;
 
    m_fpj->pos_dn   = 0;
    m_fpj->pos_dp   = 0;
    m_fpj->pos_qn   = 0;
    m_fpj->pos_qp   = 0;

    m_fpj->idr_out  = 0;
    m_fpj->iqr_out  = 0;

    m_fpj->ephi_rt  = 0;
    m_fpj->adj_step = 0;
    m_fpj->ephi_1st = 0;
    m_fpj->ephi_2nd = 0;
    m_fpj->circle_cnt = 0;
    m_fpj->ephi_ofst  = 0;
    m_fpj->rot_pos_delta = 0;
    m_fpj->cadj_flag = SERVO_FALSE;
    m_fpj->dfpe_spd          = 0;
    m_fpj->fperr  = 0;
    m_fpj->dfpe   = 0;
    m_fpj->dfpe_o = 0;
    m_fpj->ifpe_o = 0;
    m_fpj->kfpe_o = 0;
    m_fpj->fpe_out = 0;

    m_fpj->lr_angle = 0;
    m_fpj->lr_count = 0;
    m_fpj->lr_flag  = SERVO_FALSE;
    m_fpj->lr_im    = 0;
    m_fpj->lr_re    = 0;
    m_fpj->lr_ud    = 0;
    m_fpj->lr_ui    = 0;
    m_fpj->re_kiwrk[0] = 0;
    m_fpj->re_kiwrk[1] = 0;
    m_fpj->im_kiwrk[0] = 0;
    m_fpj->im_kiwrk[1] = 0;
    m_fpj->ui_kiwrk[0] = 0;
    m_fpj->ui_kiwrk[1] = 0;

    

//function-------------------------------------------------------------------------------    
    m_fpj->func.fp_flux_pos_adjust_init     = flux_pos_adjust_init;
    m_fpj->func.fp_flux_pos_adjust_var_init = flux_pos_adjust_var_init;
    m_fpj->func.fp_flux_pos_adjust          = flux_pos_adjust;


    return SERVO_OK;

}

int16_t flux_pos_adjust_var_init(struct flux_adjust *m_fpj ,void *m_obj)
{
	(void)m_obj;
//variables------------------------------------------------------------------------------
    //phase break detection
    m_fpj->pbd_cnt = 0;
    m_fpj->pbd_ia  = 0;
    m_fpj->pbd_ib  = 0;
    m_fpj->pbd_ic  = 0;

    m_fpj->pbd_ud  = 100;
    m_fpj->pbd_uq  = 0;

    m_fpj->pbd_adj_flag  = SERVO_FALSE;
    m_fpj->pbd_hold_flag = SERVO_FALSE;
    

    //flux adjust   
    m_fpj->flux_adj_flag = SERVO_FALSE;
	m_fpj->flux_adj_start = SERVO_FALSE;
    m_fpj->flux_cnt = 0;
    m_fpj->cur_ref  = 0;
 
    m_fpj->pos_dn   = 0;
    m_fpj->pos_dp   = 0;
    m_fpj->pos_qn   = 0;
    m_fpj->pos_qp   = 0;

    m_fpj->idr_out  = 0;
    m_fpj->iqr_out  = 0;

    m_fpj->ephi_rt  = 0;
    m_fpj->adj_step = 0;
    m_fpj->ephi_1st = 0;
    m_fpj->ephi_2nd = 0;
    m_fpj->circle_cnt = 0;
    m_fpj->ephi_ofst  = 0;
    m_fpj->rot_pos_delta = 0;
    m_fpj->cadj_flag = SERVO_FALSE;
    m_fpj->dfpe_spd          = 0;
    m_fpj->fperr = 0;
    m_fpj->dfpe = 0;
    m_fpj->dfpe_o = 0;
    m_fpj->ifpe_o = 0;
    m_fpj->kfpe_o = 0;
    m_fpj->fpe_out = 0;

    m_fpj->lr_angle = 0;
    m_fpj->lr_count = 0;
    m_fpj->lr_flag  = SERVO_FALSE;
    m_fpj->lr_im    = 0;
    m_fpj->lr_re    = 0;
    m_fpj->lr_ud    = 0;
    m_fpj->lr_ui    = 0;
    m_fpj->lr_id1   = 0;
    m_fpj->lr_id2   = 0;
    m_fpj->re_kiwrk[0] = 0;
    m_fpj->re_kiwrk[1] = 0;
    m_fpj->im_kiwrk[0] = 0;
    m_fpj->im_kiwrk[1] = 0;
    m_fpj->ui_kiwrk[0] = 0;
    m_fpj->ui_kiwrk[1] = 0;

    return SERVO_OK;
}


int16_t flux_pos_adjust(struct flux_adjust *m_fpj , int16_t *m_ref,void *m_obj)
{
    //get servo control object
    servo_object_t *p_obj = (servo_object_t*)m_obj;

    int16_t ia , ib , ic;
    int16_t idr_tmp, iqr_tmp;
    int16_t idr,iqr;
    int16_t id,iq;
    int16_t ua , ub , uc;
    int16_t ud , uq;
    int16_t udc, uqc;
    //int16_t ubus;
    uint16_t epos;
    int32_t  tmp,tmpa,tmpb,tmpc;
    int64_t lltmp;

    udc = 0;
    uqc = 0;

	//set the current
	m_fpj->cur_ref = *m_ref;

    if(SERVO_FALSE == m_fpj->flux_adj_flag &&\
		SERVO_TRUE == m_fpj->flux_adj_start)
    {
        //get current
        p_obj->cur.adc.func.fp_curadc_feedback(&p_obj->cur.adc,&ia,&ib,&ic);

        if((SERVO_FALSE == m_fpj->pbd_adj_flag) && (SERVO_FALSE == m_fpj->param.mask.bit.PBD))
        {
            //counter
            m_fpj->pbd_cnt++;
            //set voltage
            ud = m_fpj->pbd_ud;
            uq = m_fpj->pbd_uq;
            epos = 0;
            p_obj->cur.dqtr.func.fp_dq_trans_uvw(&p_obj->cur.dqtr,&epos,&ua,&ub,&uc,&uq,&uq);

            //get current 
            //filter : m_fpj->pbd_ib * 0.9 + ib * 0.1
            m_fpj->pbd_ib = QMPY(m_fpj->pbd_ib,29491,15) + QMPY(ib,3277,15);
            m_fpj->pbd_ic = QMPY(m_fpj->pbd_ic,29491,15) + QMPY(ic,3277,15);
            m_fpj->pbd_ia = -m_fpj->pbd_ib - m_fpj->pbd_ic;

            //get the max current of abc phase
            tmpa = QABS(m_fpj->pbd_ia);
            tmpb = QABS(m_fpj->pbd_ib);
            tmpc = QABS(m_fpj->pbd_ic);
            tmp  = QMAX(tmpa,tmpb);
            tmp  = QMAX(tmp,tmpc);

            if((tmp > (m_fpj->param.pbd_lim_divs * m_fpj->param.pbd_mes_lim)) || \
               (m_fpj->pbd_ud > m_fpj->param.pbd_ud_ulim ))
            {
                m_fpj->pbd_hold_flag = SERVO_TRUE;
            }

            if(SERVO_FALSE == m_fpj->pbd_hold_flag)
            {
                if(m_fpj->pbd_cnt >= m_fpj->param.pbd_mes_times)
                {
                    m_fpj->pbd_cnt = 0;
                    m_fpj->pbd_ud  ++;
                }
            }
            else
            {
                if(m_fpj->pbd_cnt >= m_fpj->param.pbd_delay_tim)
                {
                    //phase break detection
                    if( (tmpa < m_fpj->param.pbd_mes_lim) ||\
                        (tmpb < m_fpj->param.pbd_mes_lim) ||\
                        (tmpc < m_fpj->param.pbd_mes_lim) )
                    {
                        p_obj->cur.alm.alarm_flag.bit.PB = SERVO_TRUE;
                    }
                    //reset
                    m_fpj->pbd_ud = 100;
                    m_fpj->pbd_adj_flag = SERVO_TRUE;
                    m_fpj->pbd_hold_flag = SERVO_FALSE;
                }
            }
            
        }
        else if(FLUX_ADJUST_FAST_MODE == m_fpj->param.mode)
        {
            //TODO:add fast mode code
            m_fpj->flux_cnt++;
            if((m_fpj->flux_cnt >= 1) && (m_fpj->flux_cnt < m_fpj->param.times))
            {
                idr_tmp = m_fpj->cur_ref;
                iqr_tmp = 0;
            }
            else
            {
                idr_tmp = 0;
                iqr_tmp = 0;

                p_obj->cur.rsv.param.pos_ofst = p_obj->cur.rsv.pos_in;
                m_fpj->flux_adj_flag = SERVO_TRUE;
                m_fpj->flux_cnt = 0;
            }

            tmpa = m_fpj->idr_out + 1;
            tmpb = m_fpj->idr_out - 1;
            m_fpj->idr_out = QSATLMT(idr_tmp , tmpa ,tmpb);

            tmpa = m_fpj->iqr_out + 1;
            tmpb = m_fpj->iqr_out - 1;
            m_fpj->iqr_out = QSATLMT(iqr_tmp , tmpa ,tmpb);

            //low pass
            p_obj->cur.lpf.func.fp_dqr_filter(&p_obj->cur.lpf,
                                            &m_fpj->idr_out,& m_fpj->idr_out,\
                                            &idr,&iqr);
            //electrical angle
            epos = 0;

            p_obj->cur.dqtr.func.fp_uvw_trans_dq(&p_obj->cur.dqtr,&epos,&ia,&ib,&ic,&id,&iq);

            //close loop
            p_obj->cur.ctrl.func.fp_curctl_close_loop(&p_obj->cur.ctrl,&id,&iq,\
                                                        &idr,&iqr,&udc,&uqc,&ud,&uq);
            
        }
        else if(FLUX_ADJUST_SLOW_MODE == m_fpj->param.mode)
        {
            //DONE: add slow mode code
            m_fpj->flux_cnt++;
            if((m_fpj->flux_cnt >= 1) && (m_fpj->flux_cnt < m_fpj->param.times))
            {
                idr_tmp = 0;
                iqr_tmp = m_fpj->cur_ref;
                m_fpj->pos_qp = p_obj->cur.rsv.pos_in;
            }
            else if((m_fpj->flux_cnt >= m_fpj->param.times) &&\
                    (m_fpj->flux_cnt < ((int32_t)m_fpj->param.times * (int32_t)2)))
            {
                idr_tmp = m_fpj->cur_ref;
                iqr_tmp = 0;
                m_fpj->pos_dp = p_obj->cur.rsv.pos_in;                
            }
            else if((m_fpj->flux_cnt >= ((int32_t)m_fpj->param.times * (int32_t)2)) &&\
                    (m_fpj->flux_cnt < ((int32_t)m_fpj->param.times * (int32_t)3)))
            {
                idr_tmp = 0;
                iqr_tmp = -m_fpj->cur_ref;
                m_fpj->pos_qn = p_obj->cur.rsv.pos_in;                
            }
            else if((m_fpj->flux_cnt >= ((int32_t)m_fpj->param.times * (int32_t)3)) &&\
                    (m_fpj->flux_cnt < ((int32_t)m_fpj->param.times * (int32_t)4)))
            {
                idr_tmp = m_fpj->cur_ref;
                iqr_tmp = 0;
                m_fpj->pos_dn = p_obj->cur.rsv.pos_in;                   
            }
            else
            {
                idr_tmp = 0;
                iqr_tmp = 0;

                //half line numners
                tmp = p_obj->cur.rsv.param.line_num >> 1;
                tmpa = m_fpj->pos_dp - m_fpj->pos_dn;

                if((tmpa >= -tmp) && (tmpa <= tmp ))
                {
                    //same N pole
                    tmpb = m_fpj->pos_dp + m_fpj->pos_dn;
                    //round off
                    tmpc = (tmpb + 1) >> 1;
                }
                else
                {
                    if(tmpa < 0)
                    {
                        tmpb = p_obj->cur.rsv.param.line_num - m_fpj->pos_dn;
                        tmpc = (tmpb + m_fpj->pos_dp) >> 1;
                        if(tmpb > m_fpj->pos_dp)
                        {
                            tmpc = tmpc + m_fpj->pos_dn;
                        }
                        else
                        {
                            tmpc = -tmpc + m_fpj->pos_dp;
                        }
                        
                    }
                    else
                    {
                        tmpb = p_obj->cur.rsv.param.line_num - m_fpj->pos_dp;
                        tmpc = (tmpb + m_fpj->pos_dn) >> 1;
                        if(tmpb > m_fpj->pos_dn)
                        {
                            tmpc = tmpc + m_fpj->pos_dp;
                        }
                        else
                        {
                            tmpc = -tmpc + m_fpj->pos_dn;
                        }
                    }
                }

                //complete
                p_obj->cur.rsv.param.pos_ofst = QSATLMT(tmpc , p_obj->cur.rsv.param.line_num - 1,0);
                m_fpj->flux_adj_flag = SERVO_TRUE;
                m_fpj->flux_cnt      = 0;

                //phase sequence
                tmpa = (int32_t)(m_fpj->pos_qp) - (int32_t)(m_fpj->pos_dp);
                if(((tmpa > 0) && (tmpa < (int32_t)(tmp))) || (tmpa < (int32_t)(-tmp)))
                {
                    p_obj->cur.rsv.param.phase_seq = 0;
                }
                else
                {
                    p_obj->cur.rsv.param.phase_seq = 1;
                }
                
                //motor pole
                if(p_obj->cur.alm.param.mask_flag.bit.PPNE == SERVO_FALSE)
                {
                    //get 90 degree
                    lltmp = (tmpa > tmp)?(tmpa - p_obj->cur.rsv.param.line_num):((tmpa < (-tmp))?(tmpa + p_obj->cur.rsv.param.line_num):tmpa);

                    tmpb = QABS(lltmp);
                    tmpc = (p_obj->cur.rsv.param.line_num / p_obj->cur.mot.PPN) >> 2;//90
                    
                    tmpa = QABS((tmpb - tmpc));
                    tmpc = tmpc >> 1;//45
                    if(tmpa > tmpc)
                    {
                        //p_obj->cur.alm.alarm_flag.bit.PPNE = SERVO_TRUE;
                    }
                    
                    //calculate the ppn
                    tmp = (p_obj->cur.rsv.param.line_num + (tmpb << 1)) >> 2;
                    tmp = tmp / tmpb;
                    
                }

            }

            tmpa = m_fpj->idr_out + 1;
            tmpb = m_fpj->idr_out - 1;
            m_fpj->idr_out = QSATLMT(idr_tmp , tmpa ,tmpb);

            tmpa = m_fpj->iqr_out + 1;
            tmpb = m_fpj->iqr_out - 1;
            m_fpj->iqr_out = QSATLMT(iqr_tmp , tmpa ,tmpb);

            //low pass
            p_obj->cur.lpf.func.fp_dqr_filter(&p_obj->cur.lpf,
                                            &m_fpj->idr_out,& m_fpj->iqr_out,\
                                            &idr,&iqr);
            //electrical angle
            epos = 0;

            p_obj->cur.dqtr.func.fp_uvw_trans_dq(&p_obj->cur.dqtr,&epos,&ia,&ib,&ic,&id,&iq);
			p_obj->cur.dqtr.func.fp_dq_trans_alpbeta(&p_obj->cur.dqtr,&epos,&m_fpj->i_alpha_fd,&m_fpj->i_beta_fd,&id,&iq);
            //close loop
            p_obj->cur.ctrl.func.fp_curctl_close_loop(&p_obj->cur.ctrl,&id,&iq,\
                                                        &idr,&iqr,&udc,&uqc,&ud,&uq);
        }
        else if(FLUX_ADJUST_BST_MODE == m_fpj->param.mode)
        {
            //set current command
            idr_tmp = m_fpj->cur_ref;
            iqr_tmp = 0;
            
            switch (m_fpj->adj_step) 
            {
                case 0:
                    m_fpj->ephi_1st = p_obj->cur.rsv.elec_pos;
                    m_fpj->ephi_2nd = m_fpj->ephi_1st;

                    m_fpj->ephi_rt  = 0;
                    m_fpj->ephi_ofst = 0x8000;  //180 degree

                    m_fpj->idr_out = 0;
                    m_fpj->iqr_out = 0;

                    m_fpj->adj_step = 1;
                    m_fpj->flux_cnt = 0;

                break;

                case 1:
                    tmpa = m_fpj->idr_out + 1;
                    tmpb = m_fpj->idr_out - 1;
                    m_fpj->idr_out = QSATLMT(idr_tmp , tmpa ,tmpb);

                    m_fpj->iqr_out = 0;

                    m_fpj->flux_cnt++;
                    m_fpj->ephi_1st = p_obj->cur.rsv.elec_pos;

                    m_fpj->rot_pos_delta = (int16_t)m_fpj->ephi_1st - (int16_t)m_fpj->ephi_2nd;

                    if(((m_fpj->rot_pos_delta > 45) || (m_fpj->rot_pos_delta < -45)) && (m_fpj->ephi_ofst > 16))
                    {
                        m_fpj->flux_cnt = 0;
                        m_fpj->ephi_ofst =  m_fpj->ephi_ofst >> 1;
                        
                        m_fpj->circle_cnt++;
                        m_fpj->adj_step = 2;
                    }
                    else if (m_fpj->flux_cnt > m_fpj->param.times) 
                    {
                        if(m_fpj->ephi_ofst == 0x8000)
                        {
                            m_fpj->flux_cnt = 0;
                            m_fpj->ephi_ofst =  m_fpj->ephi_ofst >> 1;
                        
                            m_fpj->rot_pos_delta = -45;
                            m_fpj->adj_step = 2;

                        }
                        else
                        {
                            lltmp = QMPY64(m_fpj->param.kephi_to_pos, m_fpj->ephi_rt, 15);
                            tmp   = p_obj->cur.rsv.pos_in;

                            if(p_obj->cur.rsv.param.phase_seq != 1)
                            {
                                lltmp = tmp - lltmp;
                            }
                            else
                            {
                                lltmp = tmp + lltmp;
                            }

                            //get offst
                            p_obj->cur.rsv.param.pos_ofst = (lltmp >= p_obj->cur.rsv.param.line_num)?\
                                                            (lltmp - p_obj->cur.rsv.param.line_num):\
                                                            ((lltmp < 0)?(lltmp + p_obj->cur.rsv.param.line_num):lltmp);
                             m_fpj->flux_cnt = 0;
                             m_fpj->adj_step = 3;
                        }
                    }
                    else 
                    {
                        ;
                    }

                break;
                case 2:
                    m_fpj->idr_out = 0;
                    m_fpj->iqr_out = 0;

                    m_fpj->flux_cnt++;

                    if(m_fpj->flux_cnt > 3200)
                    {
                        if(m_fpj->rot_pos_delta < 0)
                        {
                             m_fpj->ephi_rt += m_fpj->ephi_ofst;
                        }
                        else 
                        {
                            m_fpj->ephi_rt -= m_fpj->ephi_ofst;
                        }
                        m_fpj->ephi_1st = p_obj->cur.rsv.elec_pos;
                        m_fpj->ephi_2nd = m_fpj->ephi_1st;

                        m_fpj->flux_cnt = 0;
                        m_fpj->adj_step = 1;
                    }
                break;
                case 3:
                    m_fpj->idr_out = 0;
                    m_fpj->iqr_out = 0;
                    m_fpj->flux_cnt = 0;

                    if((p_obj->cur.alm.param.mask_flag.bit.MPHA == SERVO_FALSE) && (m_fpj->circle_cnt == 0))
                    {
                        p_obj->cur.alm.alarm_flag.bit.MPHA = SERVO_TRUE;
                        m_fpj->flux_adj_flag = SERVO_FALSE;
                    }
                    else 
                    {
                        m_fpj->flux_adj_flag = SERVO_TRUE;
                    }

                break;
                default:
                    m_fpj->adj_step = 0;
                break;
            
            }
            
            //low pass
            p_obj->cur.lpf.func.fp_dqr_filter(&p_obj->cur.lpf,
                                            &m_fpj->idr_out,& m_fpj->iqr_out,\
                                            &idr,&iqr);



            p_obj->cur.dqtr.func.fp_uvw_trans_dq(&p_obj->cur.dqtr,(uint16_t*)&m_fpj->ephi_rt,&ia,&ib,&ic,&id,&iq);
			p_obj->cur.dqtr.func.fp_dq_trans_alpbeta(&p_obj->cur.dqtr,(uint16_t*)&m_fpj->ephi_rt,&m_fpj->i_alpha_fd,&m_fpj->i_beta_fd,&id,&iq);
            //close loop
            p_obj->cur.ctrl.func.fp_curctl_close_loop(&p_obj->cur.ctrl,&id,&iq,\
                                                        &idr,&iqr,&udc,&uqc,&ud,&uq);
        }
        else if (FLUX_ADJUST_CLOSE_MODE == m_fpj->param.mode) 
        {
            //get mot spd ---> dpos
            m_fpj->dfpe_spd = std_lowpass_filter1(p_obj->cur.rsv.mot_spd, m_fpj->param.klpf_dfpe, m_fpj->dfpe_spd);
            switch (m_fpj->adj_step) 
            {
                case 0:
                {
                    idr_tmp = 0;

                    m_fpj->ephi_1st = p_obj->cur.rsv.elec_pos;
                    m_fpj->ephi_2nd = m_fpj->ephi_1st;

                    m_fpj->ephi_ofst = 0;
                    m_fpj->ephi_rt   = 0;
                    
                    m_fpj->adj_step = 1;
                    m_fpj->flux_cnt = 0;

                    break;
                }
                case 1:
                {
                    idr_tmp = m_fpj->cur_ref;

                    m_fpj->flux_cnt++;
                    m_fpj->ephi_rt   = m_fpj->ephi_ofst;

                    m_fpj->ephi_1st = p_obj->cur.rsv.elec_pos;
                    m_fpj->rot_pos_delta = (int32_t)m_fpj->ephi_1st - (int32_t)m_fpj->ephi_2nd;

                    if(m_fpj->rot_pos_delta > m_fpj->param.dfpe_lim || m_fpj->rot_pos_delta < (-m_fpj->param.dfpe_lim))
                    {

                        m_fpj->adj_step = 2;
                        m_fpj->flux_cnt = 0;
                        if(0 == m_fpj->ephi_ofst)
                        {
                            if(m_fpj->rot_pos_delta > 0)
                            {
                                m_fpj->ephi_ofst = MATH_3PI_2;
                            }
                            else 
                            {
                                m_fpj->ephi_ofst = MATH_PI_2;
                            }
                        }
                    }
                    else if((m_fpj->flux_cnt > m_fpj->param.times) && (m_fpj->flux_cnt <= (m_fpj->param.times *2)))
                    {
                        m_fpj->ephi_ofst = MATH_PI_2;
                    }
                    else if((m_fpj->flux_cnt > (m_fpj->param.times *2)) && (m_fpj->flux_cnt <= (m_fpj->param.times *3)))
                    {
                        m_fpj->ephi_ofst = MATH_3PI_2;
                    }
                    else if(m_fpj->flux_cnt > (m_fpj->param.times *3))
                    {
                        p_obj->cur.alm.alarm_flag.bit.MPHA = SERVO_TRUE;
                    }


                    break;
                }
                case 2:
                {
                    idr_tmp = m_fpj->cur_ref;

                    m_fpj->flux_cnt++;

                    m_fpj->ephi_1st = p_obj->cur.rsv.elec_pos;
                    m_fpj->ephi_1st =  (uint32_t)(((int32_t)m_fpj->ephi_1st << 12) >> 12);
                    m_fpj->rot_pos_delta = (int32_t)m_fpj->ephi_2nd - (int32_t)m_fpj->ephi_1st;

                    if((m_fpj->rot_pos_delta < MATH_PI_2) && (m_fpj->rot_pos_delta > -MATH_PI_2))
                    {
                        m_fpj->fperr = m_fpj->rot_pos_delta;
                        m_fpj->dfpe  = -(m_fpj->dfpe_spd >> 6);
                        
                        tmp = QMPY(m_fpj->param.kdf,m_fpj->dfpe, 5);
                        m_fpj->dfpe_o = QSATLMT(tmp, m_fpj->param.dp_fp_lim, -m_fpj->param.dp_fp_lim);

                        tmp = m_fpj->ifpe_o + (int32_t)m_fpj->param.kif * (int32_t)m_fpj->fperr;
                        m_fpj->ifpe_o = QSATLMT(tmp, m_fpj->param.di_fp_lim, -m_fpj->param.di_fp_lim);
                        
                        tmp = m_fpj->dfpe_o + (m_fpj->ifpe_o >> 10) + (int32_t)m_fpj->param.kpf *(int32_t)m_fpj->fperr;
                        m_fpj->kfpe_o = QSATLMT(tmp, m_fpj->param.do_fp_lim, -m_fpj->param.do_fp_lim);

                        m_fpj->fpe_out = m_fpj->kfpe_o;

                        m_fpj->ephi_rt = m_fpj->fpe_out + m_fpj->ephi_ofst;

                    }
                    else 
                    {
                        m_fpj->flux_cnt  = 0;
                        m_fpj->adj_step  = 3;//stop
                        m_fpj->cadj_flag = SERVO_FALSE;
                    }

                    //adj
                    if(m_fpj->flux_cnt >= m_fpj->param.times)
                    {
                        tmpa = QABS(m_fpj->fperr);
                        tmpb = QABS(m_fpj->dfpe);

                        if(tmpa <= m_fpj->param.fp_err_lim && tmpb <= m_fpj->param.fp_stop_spd_lim)
                        {
                            m_fpj->circle_cnt++;
                        }
                        else
                        {
                            m_fpj->circle_cnt = 0;
                        }

                        if(m_fpj->circle_cnt > m_fpj->param.fp_delay_time)
                        {
                            lltmp = QMPY64(m_fpj->param.kephi_to_pos, m_fpj->ephi_rt, 15);
                            tmp   = p_obj->cur.rsv.pos_in;

                            if(p_obj->cur.rsv.param.phase_seq != 1)
                            {
                                lltmp = tmp - lltmp;
                            }
                            else
                            {
                                lltmp = tmp + lltmp;
                            }

                            //get offst
                            p_obj->cur.rsv.param.pos_ofst = (lltmp >= p_obj->cur.rsv.param.line_num)?\
                                                            (lltmp - p_obj->cur.rsv.param.line_num):\
                                                            ((lltmp < 0)?(lltmp + p_obj->cur.rsv.param.line_num):lltmp);
                             m_fpj->flux_cnt = 0;
                             m_fpj->circle_cnt = 0;
                             m_fpj->adj_step = 3;
                             m_fpj->cadj_flag = SERVO_TRUE;

                        }

                        if(m_fpj->flux_cnt >= (m_fpj->param.times << 4))
                        {
                             m_fpj->flux_cnt = 0;
                             m_fpj->circle_cnt = 0;
                             m_fpj->adj_step = 3;
                             m_fpj->cadj_flag = SERVO_FALSE;
                        }
                    }

                    break;

                }

                case 3:
                {
                    idr_tmp =  0;

                    m_fpj->flux_cnt++;

                    if(m_fpj->flux_cnt > m_fpj->param.fp_delay_time)
                    {
                        m_fpj->flux_cnt  = 0;
                        m_fpj->adj_step  = 4;//adjust
                    }

                    break;
                }

                case 4:
                {
                    idr_tmp =  0;

                    if(m_fpj->cadj_flag == SERVO_TRUE)
                    {
                        m_fpj->flux_adj_flag = SERVO_TRUE;
                    }
                    else 
                    {
                        p_obj->cur.alm.alarm_flag.bit.MPHA = SERVO_TRUE;
                    }

                    m_fpj->flux_cnt  = 0;
                    
                    break;
                }
                
                default:
                {
                    idr_tmp =  0;
                    m_fpj->flux_cnt  = 0;
                    m_fpj->adj_step  = 0;//start
                    break;
                }
            }

            tmpa = m_fpj->idr_out + 1;
            tmpb = m_fpj->idr_out - 1;
            m_fpj->idr_out = QSATLMT(idr_tmp , tmpa ,tmpb);

            m_fpj->iqr_out = 0;

            //low pass
            p_obj->cur.lpf.func.fp_dqr_filter(&p_obj->cur.lpf,
                                            &m_fpj->idr_out,& m_fpj->iqr_out,\
                                            &idr,&iqr);

            p_obj->cur.dqtr.func.fp_uvw_trans_dq(&p_obj->cur.dqtr,(uint16_t*)&m_fpj->ephi_rt,&ia,&ib,&ic,&id,&iq);
			p_obj->cur.dqtr.func.fp_dq_trans_alpbeta(&p_obj->cur.dqtr,(uint16_t*)&m_fpj->ephi_rt,&m_fpj->i_alpha_fd,&m_fpj->i_beta_fd,&id,&iq);
            //close loop
            p_obj->cur.ctrl.func.fp_curctl_close_loop(&p_obj->cur.ctrl,&id,&iq,\
                                                        &idr,&iqr,&udc,&uqc,&ud,&uq);
        
        }
        else
        {
            //others
            ;
        }
        
        //get voltage
        //p_obj->cur.adc.func.fp_voladc_feedback(&p_obj->cur.adc,ubus,NULL,NULL);
        
        //set voltage
        p_obj->cur.svpwm.func.fp_svpwm(&p_obj->cur.svpwm,\
                                        &p_obj->cur.dqtr,&p_obj->cur.adc.vdc,&ud,&uq);



        p_obj->cur.drv.func.fp_drv_pwm_set_duty(&p_obj->cur.drv,\
                                                &p_obj->cur.svpwm.ta,&p_obj->cur.svpwm.tb,&p_obj->cur.svpwm.tc,\
                                                p_obj->cur.param.axis_num);
        

    }
    else
    {
        
        if((m_fpj->param.mask.bit.LR == SERVO_FALSE) && (m_fpj->lr_flag != SERVO_TRUE) && (SERVO_TRUE == m_fpj->flux_adj_flag))
        {
            //get current
            epos = 0;
            p_obj->cur.adc.func.fp_curadc_feedback(&p_obj->cur.adc,&ia,&ib,&ic);
            p_obj->cur.dqtr.func.fp_uvw_trans_dq(&p_obj->cur.dqtr,&epos,&ia,&ib,&ic,&id,&iq);
            m_fpj->lr_id = id;

            m_fpj->lr_count++;
            
            if(m_fpj->lr_count < 32000)
            {
                //integral
                tmp = QMPY64(id, std_cos(m_fpj->lr_angle), 15);
                m_fpj->lr_re = std_integral(tmp,m_fpj->param.lr_ki,m_fpj->re_kiwrk);
                tmp = QMPY64(id, std_sin(m_fpj->lr_angle), 15);
                m_fpj->lr_im = std_integral(tmp,m_fpj->param.lr_ki,m_fpj->im_kiwrk);
                tmp = QMPY64(id,m_fpj->lr_ud , 14);
                m_fpj->lr_ui = std_integral(tmp,m_fpj->param.lr_ki,m_fpj->ui_kiwrk);


                //get angle
                m_fpj->lr_angle += m_fpj->param.lr_delta;
                if(m_fpj->lr_angle >= 1048576)
                {
                    m_fpj->lr_angle -= 1048576;
                }

                tmp = std_cos(m_fpj->lr_angle);
                //m_fpj->lr_ud = 4 * QMPY64(m_fpj->param.lr_amp, tmp, 15);
                m_fpj->lr_ud = 4 * QMPY64(m_fpj->param.lr_amp, tmp, 15);

            }
            else if (m_fpj->lr_count < 48000) 
            {
                m_fpj->lr_ud = m_fpj->param.lr_amp;
                if(m_fpj->lr_count > 40000 && m_fpj->lr_count < 42049)
                {
                    m_fpj->lr_id1 += id;
                }
            }
            else if (m_fpj->lr_count < 64000) 
            {
                m_fpj->lr_ud = m_fpj->param.lr_amp << 1;

                if(m_fpj->lr_count > 56000 && m_fpj->lr_count < 58049)
                {
                    m_fpj->lr_id2 += id;
                }
            }
            else 
            {
                m_fpj->lr_count = 0;
                m_fpj->lr_flag  = SERVO_TRUE;
                m_fpj->lr_ud    = 0;

                m_fpj->lr_id1 = m_fpj->lr_id1 >> 11;
                m_fpj->lr_id2 = m_fpj->lr_id2 >> 11;
                //get R
                m_fpj->lr_r   = (((int64_t)m_fpj->param.lr_amp) * (int64_t)9155 *(int64_t)p_obj->cur.mot.Vmax) / ((int64_t)(m_fpj->lr_id2 - m_fpj->lr_id1) * p_obj->cur.mot.Imax);
                lltmp   = ((int64_t)m_fpj->lr_re * (int64_t)628318 * (int64_t)m_fpj->param.lr_fre)/((int64_t)m_fpj->lr_im * (int64_t)100000);
                m_fpj->lr_l   = (m_fpj->lr_r * 100) / lltmp;
            }

            //set voltage
            ud = m_fpj->lr_ud;
            uq = 0;

            //set voltage
            p_obj->cur.svpwm.func.fp_svpwm(&p_obj->cur.svpwm,\
                                            &p_obj->cur.dqtr,&p_obj->cur.adc.vdc,&ud,&uq);



            p_obj->cur.drv.func.fp_drv_pwm_set_duty(&p_obj->cur.drv,\
                                                    &p_obj->cur.svpwm.ta,&p_obj->cur.svpwm.tb,&p_obj->cur.svpwm.tc,\
                                                    p_obj->cur.param.axis_num);
        }
        else if(SERVO_TRUE == m_fpj->flux_adj_flag)
		{
            p_obj->cur.drv.func.fp_drv_pwm_set_halfduty(&p_obj->cur.drv,p_obj->cur.param.axis_num);
			//p_obj->cur.drv.func.fp_drv_pwm_disable(&p_obj->cur.drv,p_obj->cur.param.axis_num);
		}
        else 
        {
            ;
        }
    }


    return SERVO_OK;
}


