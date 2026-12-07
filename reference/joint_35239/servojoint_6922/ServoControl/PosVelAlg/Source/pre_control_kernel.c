#include "misc_config.h"
#include "inter_memory_list.h"
#include "sev_fram_operate.h"
#include "std_vfloat.h"
#include "std_filter.h"
#include "pre_control_kernel.h"



int16_t pre_loop_module_init(pre_ctrl_t *m_pre,int16_t m_axis)
{

//variables declare----------------------------------------------------------------------
    int32_t ltmp;


//parameters-----------------------------------------------------------------------------
    if(SERVO_ENABLE == SERVO_PARAMS_EX_MEM_EN)
    {
        //TODO:please add read parameters from external memory
		sev_param_read32(OBJ_MEM_200F_01_ADDR, (uint32_t *)&m_pre->param.TS, m_axis);
        sev_param_read16(OBJ_MEM_2021_01_ADDR, (uint16_t *)&m_pre->param.maskflag.all, m_axis);
        sev_param_read16(OBJ_MEM_2021_02_ADDR, (uint16_t *)&m_pre->param.pre_lim, m_axis);
        sev_param_read32(OBJ_MEM_2021_03_ADDR, (uint32_t *)&m_pre->param.kpp, m_axis);
        sev_param_read32(OBJ_MEM_2021_04_ADDR, (uint32_t *)&m_pre->param.kip, m_axis);
        sev_param_read32(OBJ_MEM_2021_05_ADDR, (uint32_t *)&m_pre->param.kdp, m_axis);
        sev_param_read32(OBJ_MEM_2021_06_ADDR, (uint32_t *)&m_pre->param.fre, m_axis);
        sev_param_read32(OBJ_MEM_2021_07_ADDR, (uint32_t *)&m_pre->param.zeta, m_axis);
        sev_param_read32(OBJ_MEM_2021_08_ADDR, (uint32_t *)&m_pre->param.cmd_lpf_tf, m_axis);
        sev_param_read32(OBJ_MEM_2021_09_ADDR, (uint32_t *)&m_pre->param.cmd_rmp_tf, m_axis);
        sev_param_read32(OBJ_MEM_2021_0A_ADDR, (uint32_t *)&m_pre->param.err_ulim, m_axis);
        sev_param_read32(OBJ_MEM_2021_0B_ADDR, (uint32_t *)&m_pre->param.err_llim, m_axis);
        sev_param_read32(OBJ_MEM_2021_0C_ADDR, (uint32_t *)&m_pre->param.acc_lpf_tf, m_axis);
        sev_param_read32(OBJ_MEM_2021_0D_ADDR, (uint32_t *)&m_pre->param.vel_lpf, m_axis);
    }
    else 
    {       
        m_pre->param.maskflag.all = 0;
        m_pre->param.maskflag.bits.FDIR = 1;
        m_pre->param.pre_lim      = Q12(1);
        m_pre->param.TS  = 625;
        m_pre->param.kpp = 167772*10;
        m_pre->param.kip = 100;
        m_pre->param.kdp = 0;
        m_pre->param.fre = 10;
        m_pre->param.zeta = 707;
        m_pre->param.cmd_lpf_tf = 10;
        m_pre->param.cmd_rmp_tf = 10;
        m_pre->param.acc_lpf_tf = 1000;
        m_pre->param.vel_lpf    = 200; //100Hz

        m_pre->param.err_ulim =  30000;
        m_pre->param.err_llim = -30000;

    }
//calculate------------------------------------------------------------------------------
    //diff lpf
    std_pcalkdiffgain(m_pre->param.fre, m_pre->param.zeta, m_pre->param.TS * 100, m_pre->param.kd, 0xF0);

    //lpf pre cmd
    m_pre->param.klpf_pre_lpf = std_pcalklpf1gain(m_pre->param.cmd_lpf_tf * 10000, m_pre->param.TS,0x0F);

    //lpf vel
    m_pre->param.klpf_vel_lpf = std_pcalklpf1gain(m_pre->param.vel_lpf, m_pre->param.TS * 100,0x0F0);

    //lpf acc
    m_pre->param.klpf_acc_lpf = std_pcalklpf1gain(m_pre->param.acc_lpf_tf * 10000, m_pre->param.TS,0x0F);

    //ramp
    ltmp = m_pre->param.cmd_rmp_tf * 10000 / m_pre->param.TS;
    m_pre->param.ramp_delta = Q24(1)/ltmp;

    //limitation
    m_pre->param.kx_ulim = m_pre->param.pre_lim << 12;
    m_pre->param.kx_llim = -m_pre->param.kx_ulim;


//variables------------------------------------------------------------------------------
    
    m_pre->pre_ref = 0;
    m_pre->pre_fd  = 0;
    m_pre->pre_err = 0;

    m_pre->dout[0] = 0;
    m_pre->dout[1] = 0;
    m_pre->dout[2] = 0;

    m_pre->kp_out.ll    = 0;
    m_pre->ki_out.ll    = 0;
    m_pre->kd_out.ll    = 0;
    m_pre->pre_ctrl_out = 0;
    m_pre->vel_out_lpf  = 0;

    m_pre->cmd_lpf_out  = 0;
    m_pre->cmd_rmp_out  = 0;

    m_pre->ki_llim      = 0;
    m_pre->ki_ulim      = 0;

    m_pre->pos_adv = 0;



//function-------------------------------------------------------------------------------

    m_pre->func.fp_pre_loop_module_init = pre_loop_module_init;
    m_pre->func.fp_pre_loop_var_reset   = pre_loop_var_reset;
    m_pre->func.fp_pre_close_loop       = pre_close_loop;

    return SERVO_OK;

}

int16_t pre_loop_var_reset(pre_ctrl_t *m_pre)
{

    m_pre->pre_ref = 0;
    m_pre->pre_fd  = 0;
    m_pre->pre_err = 0;

    m_pre->dout[0] = 0;
    m_pre->dout[1] = 0;
    m_pre->dout[2] = 0;

    m_pre->kp_out.ll    = 0;
    m_pre->ki_out.ll    = 0;
    m_pre->kd_out.ll    = 0;
    m_pre->pre_ctrl_out = 0;
    m_pre->vel_out_lpf  = 0;

    m_pre->cmd_lpf_out  = 0;
    m_pre->cmd_rmp_out  = 0;

    m_pre->ki_llim      = 0;
    m_pre->ki_ulim      = 0;

    m_pre->pos_adv = 0;

    return SERVO_OK;
}


int16_t pre_close_loop(pre_ctrl_t *m_pre,int32_t *m_pref,int32_t *m_pfb,int32_t *m_spdr)
{
    int32_t ltmp = 0;
    int64_t lltmp = 0;
    //ramp
    if(m_pre->param.maskflag.bits.RMP == 0)
    {
        
        m_pre->cmd_rmp_out = std_ramp_filter((*m_pref), m_pre->cmd_rmp_out, m_pre->param.ramp_delta);
    }
    else 
    {
        m_pre->cmd_rmp_out = *m_pref;
    }
    
    //lpf
    if(m_pre->param.maskflag.bits.LPF == 0)
    {

        m_pre->cmd_lpf_out = std_lowpass_filter1(m_pre->cmd_rmp_out, m_pre->param.klpf_pre_lpf,m_pre->cmd_lpf_out);
    }
    else 
    {
        m_pre->cmd_lpf_out = m_pre->cmd_rmp_out;
    }

    m_pre->pre_ref = m_pre->cmd_lpf_out;
    m_pre->pre_fd  = (m_pre->param.maskflag.bits.FDIR)?(-(*m_pfb)):(*m_pfb);
    m_pre->pre_err =  (m_pre->pre_ref - m_pre->pre_fd);
    
    //dead region
    m_pre->pre_err = (m_pre->pre_err > m_pre->param.err_ulim) ? (m_pre->pre_err -  m_pre->param.err_ulim):\
                    ((m_pre->pre_err > m_pre->param.err_llim) ? 0 : (m_pre->pre_err - m_pre->param.err_llim));

    //pid control
    m_pre->kp_out.ll = QMPY64(m_pre->param.kpp,(m_pre->pre_err << 8), 0);


    //limitation
    ltmp = m_pre->param.kx_ulim - m_pre->kp_out.l[1];
    m_pre->ki_ulim = QSATLMT(ltmp,m_pre->param.kx_ulim,0);

    ltmp = m_pre->param.kx_llim - m_pre->kp_out.l[1];
    m_pre->ki_llim = QSATLMT(ltmp,0,m_pre->param.kx_llim);

    
    if(QABS(m_pre->pre_err) >= 16777)
    {
        //acc
        lltmp = m_pre->ki_out.ll + QMPY64(m_pre->param.kip,(m_pre->pre_err << 8), 0);
        m_pre->ki_out.ll = QSATLMT(lltmp, ((int64_t)((int64_t)m_pre->ki_ulim << 32)), ((int64_t)((int64_t)m_pre->ki_llim << 32)));
    }
    else 
    {
        //dec
        m_pre->ki_out.l[1] = std_lowpass_filter1(0,m_pre->param.klpf_acc_lpf,m_pre->ki_out.l[1]);
        m_pre->ki_out.l[0] = 0;
    }

    lltmp = std_diff_filter2(m_pre->pre_ref,m_pre->param.kd, m_pre->dout);
    m_pre->kd_out.ll = QMPY64(m_pre->param.kdp,(lltmp << 8), 0);

    ltmp = QSATLMT(m_pre->kp_out.l[1],m_pre->param.kx_ulim,m_pre->param.kx_llim) +\
           QSATLMT(m_pre->ki_out.l[1],m_pre->param.kx_ulim,m_pre->param.kx_llim) +\
           QSATLMT(m_pre->kd_out.l[1],m_pre->param.kx_ulim,m_pre->param.kx_llim); 

    m_pre->pre_ctrl_out = QSATLMT(ltmp,m_pre->param.kx_ulim,m_pre->param.kx_llim); 

    //lpf
    m_pre->vel_out_lpf  = std_lowpass_filter1(m_pre->pre_ctrl_out,m_pre->param.klpf_vel_lpf,m_pre->vel_out_lpf);

    *m_spdr = m_pre->vel_out_lpf;

    return SERVO_OK;
}


