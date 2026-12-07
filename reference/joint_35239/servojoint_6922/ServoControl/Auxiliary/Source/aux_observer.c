#include "aux_observer.h"
#include "std_math.h"
#include "std_vfloat.h"
#include "std_filter.h"
#include "vel_control_kernel.h"
#include "app_servo_object.h"
#include "inter_memory_list.h"
#include "sev_fram_operate.h"

int16_t aux_dob_init(struct disturb_observer *m_dob,void *m_spdctrl, void *m_cur,int16_t m_axis)
{
    int32_t kx,sx,ky,sy;
	vel_ctrl_t *p_vel = (vel_ctrl_t *)m_spdctrl;
	curctrl_object_t *p_cur = (curctrl_object_t *)m_cur;

	if(SERVO_PARAMS_EX_MEM_EN == SERVO_ENABLE)
	{

		sev_param_read16(OBJ_MEM_201F_01_ADDR, &m_dob->param.dobbw,m_axis);
		sev_param_read16(OBJ_MEM_201F_02_ADDR, &m_dob->param.dobgn,m_axis);
		sev_param_read16(OBJ_MEM_201F_03_ADDR, &m_dob->param.dobjgn,m_axis);
		sev_param_read16(OBJ_MEM_201F_04_ADDR, &m_dob->param.dtrqgn,m_axis);
		sev_param_read16(OBJ_MEM_201F_05_ADDR, &m_dob->param.dlpf,m_axis);

	}
	else 
	{
        m_dob->param.dobbw  = 1000;
        m_dob->param.dobgn  = 100;
        m_dob->param.dobjgn = 100;
        m_dob->param.dtrqgn = 100;
	}

    //calculate the paramters

    //ks
    kx = std_scalkxgain(m_dob->param.dobgn, m_dob->param.dobbw, 100, &sx, -24);
    kx = std_scalkxgain(kx, 62831853,100000000, &sx,0);
    kx = std_pcalkxgain(kx, p_vel->param.TS, 10000000, &sx, 24);
    m_dob->param.Ks = kx;

    //kj 32170-->10*pi*2^10
    sx = 0;
    kx = std_pcalkxmulx(p_cur->mot.Imax, p_cur->mot.Kti, 3, &sx);
    kx = std_pcalkxmulx(p_vel->param.TS, m_dob->param.dobjgn, 1, &sx);

    sy = 0;
    ky = std_pcalkxmulx(p_cur->mot.Jm, (100+p_cur->mot.Jrat),1,&sy);
    ky = std_pcalkxmulx(p_cur->mot.Nos,32170, 1,&sy);

    m_dob->param.Kj = std_pcalkxdivx(kx, sx,ky, sy,24);

    //Ksj 6434-->pi*Q11
    sx = 0;
    kx = std_pcalkxmulx(m_dob->param.dobgn, m_dob->param.dobbw, 1, &sx);
    kx = std_pcalkxmulx(kx, p_cur->mot.Jm, (100+p_cur->mot.Jrat), &sx);
    kx = std_pcalkxmulx(kx, p_cur->mot.Nos,40426, &sx);

    sy = 0;
    ky = std_pcalkxmulx(100000,p_cur->mot.Imax, p_cur->mot.Kti,&sy);
    ky = std_pcalkxmulx(ky,60, 100000,&sy);

    m_dob->param.Ksj = std_pcalkxdivx(kx, sx,ky,sy,24);

    //kd
    m_dob->param.Kd = std_scalkxgain(1, m_dob->param.dtrqgn, 100,NULL,24);

    //lpf
    kx = std_scalkxgain(m_dob->param.dobgn, m_dob->param.dobbw, 100, &sx, -24);
    kx = (kx << 2)+m_dob->param.dlpf;

    m_dob->param.Klpf = std_pcalklpf1gain(kx,p_vel->param.TS/10,0xf0);




    //variables
    m_dob->spd_err = 0;
    m_dob->spd_obs = 0;
    m_dob->spd_ivar[0] = 0;
    m_dob->spd_ivar[1] = 0;

    m_dob->dis_trq  = 0;
    m_dob->dtrq_lpf = 0;
    m_dob->dtrq_cmp = 0;

    //func
    m_dob->func.fp_dob_init      = aux_dob_init;
    m_dob->func.fp_dob_reset     = aux_dob_reset;
    m_dob->func.fp_dob_calculate = aux_dob_calculate;

    return SERVO_OK;
}

int16_t aux_dob_reset(struct disturb_observer *m_dob)
{
    
    m_dob->spd_err = 0;
    m_dob->spd_obs = 0;
    m_dob->spd_ivar[0] = 0;
    m_dob->spd_ivar[1] = 0;

    m_dob->dis_trq  = 0;
    m_dob->dtrq_lpf = 0;
    m_dob->dtrq_cmp = 0;

    return SERVO_OK;
}



int16_t aux_dob_calculate(struct disturb_observer *m_dob,int32_t *m_spd,int32_t *m_trq)
{
    int32_t u1,u2,x1,x2;

    m_dob->spd_err = *m_spd - m_dob->spd_obs;
    u2 = std_integral(m_dob->spd_err,m_dob->param.Ks, m_dob->spd_ivar);
    u1 = u2 + (m_dob->spd_err << 1);

    x1 = std_mulgain_nolim(u1,m_dob->param.Ks);
    x2 = std_mulgain(*m_trq, m_dob->param.Kj);
    m_dob->spd_obs = QSATLMT((m_dob->spd_obs+x1+x2),0x1000000,-0x1000000);

    m_dob->dis_trq = std_mulgain(u2, m_dob->param.Ksj);

    u2 = m_dob->dis_trq;
    m_dob->dtrq_lpf = std_lowpass_filter1(u2,m_dob->param.Klpf,m_dob->dtrq_lpf);
    m_dob->dtrq_cmp = std_mulgain_nolim(m_dob->dtrq_lpf,m_dob->param.Kd);
    
    return SERVO_OK;
}



int16_t aux_vob_init(struct velocity_observer *m_vob,void *m_spd, void *m_cur,int16_t m_axis)
{

    int32_t kx,sx,ky,sy;
	velctrl_object_t *p_vel = (velctrl_object_t *)m_spd;
	curctrl_object_t *p_cur = (curctrl_object_t *)m_cur;

	if(SERVO_PARAMS_EX_MEM_EN == SERVO_ENABLE)
	{
		sev_param_read16(OBJ_MEM_201F_06_ADDR, &m_vob->param.vobbw,m_axis);
		sev_param_read16(OBJ_MEM_201F_07_ADDR, &m_vob->param.vobjgn,m_axis);
		sev_param_read16(OBJ_MEM_201F_08_ADDR, &m_vob->param.vlpf,m_axis);

	}
	else 
	{
        m_vob->param.vobbw  = 200;
        m_vob->param.vobjgn = 800;
        m_vob->param.vlpf   = 200;
	}

    //k1
    kx = std_scalkxgain(m_vob->param.vobbw,28274,1000, &sx,0);          /* 28274 = 9*π*1000		*/
    m_vob->param.K1 = std_pcalkxgain(kx,1,100000,&sx,24);

    //k2
	kx = m_vob->param.vobbw * m_vob->param.vobbw;
	kx = std_scalkxgain( kx, 266479, 1000, &sx, 0 );					/* 266479 = 27*π^2*1000	*/
	kx = std_pcalkxgain( kx, p_vel->ctrl.param.TS, 10000000, &sx, 0 );
	m_vob->param.K2 = std_pcalkxgain( kx, 1, 100000, &sx, 24 );

    //k3
	kx = m_vob->param.vobbw * m_vob->param.vobbw* m_vob->param.vobbw;
	kx = std_scalkxgain( kx, 837169, 1000, &sx, 0 );					/* 837169 = 27*π^3*1000	*/
	kx = std_pcalkxgain( kx, p_vel->ctrl.param.TS, 10000000, &sx, 0 );
    kx = std_pcalkxgain( kx, p_vel->ctrl.param.TS, 10000000, &sx, 0 );
	m_vob->param.K3 = std_pcalkxgain( kx, 1, 100000, &sx, 24 );

    //kj 32170-->10*pi*2^10
    sx = 0;
    kx = std_pcalkxmulx(p_cur->mot.Imax, p_cur->mot.Kti, 3, &sx);
    kx = std_pcalkxmulx(p_vel->ctrl.param.TS, m_vob->param.vobjgn, 1, &sx);

    sy = 0;
    ky = std_pcalkxmulx(p_cur->mot.Jm, (100+p_cur->mot.Jrat),1,&sy);
    ky = std_pcalkxmulx(p_cur->mot.Nos,32170, 1,&sy);

    m_vob->param.Kj = std_pcalkxdivx(kx, sx,ky, sy,24);

    //LPF
    m_vob->param.Kf = std_pcalklpf1gain(m_vob->param.vlpf*10,(p_vel->ctrl.param.TS+5)/10,0xF);

    //lpf
    m_vob->param.Kf_trq = std_pcalklpf1gain(0,(p_vel->ctrl.param.TS+5)/10,0xF);

	/* 	Tf = scantime * ((1 / Tf_Gain) -1)*/
	if( m_vob->param.Kf > 0 )
	{ 
		m_vob->param.Tf = (0x1000000 * (p_vel->ctrl.param.TS+5)/10 / m_vob->param.Kf) - (p_vel->ctrl.param.TS+5)/10;
		
		m_vob->param.Tf  = m_vob->param.Tf  / 10;

		if( m_vob->param.Tf  < AUXVOBSTFULIM )
		{ 
			m_vob->param.Tf  = AUXVOBSTFULIM;
		}
	}
	else
	{ 
		m_vob->param.Tf  = AUXVOBSTFULIM;
	}


    //variables
    m_vob->trq_fil = 0;
    m_vob->spd_err = 0;
    m_vob->spd_obs = 0;

    m_vob->wk1     = 0;
    m_vob->wk2     = 0;
    m_vob->acc_sum = 0;

    m_vob->iu[0]   = 0;
    m_vob->iu[1]   = 0;


    //function
    m_vob->func.fp_vob_init      = aux_vob_init;
    m_vob->func.fp_vob_reset     = aux_vob_reset;
    m_vob->func.fp_vob_calculate = aux_vob_calculate;



    return SERVO_OK;
}


int16_t aux_vob_reset(struct velocity_observer *m_vob)
{

    //variables
    m_vob->trq_fil = 0;
    m_vob->spd_err = 0;
    m_vob->spd_obs = 0;

    m_vob->wk1     = 0;
    m_vob->wk2     = 0;
    m_vob->acc_sum = 0;

    m_vob->iu[0]   = 0;
    m_vob->iu[1]   = 0;


    return SERVO_OK;
}

int16_t aux_vob_calculate(struct velocity_observer *m_vob,int32_t *m_spd,int32_t *m_trq)
{

    int32_t x1,x2,x3,x4,u1;

    m_vob->trq_fil = std_lowpass_filter1((*m_trq),m_vob->param.Kf_trq,m_vob->trq_fil);

    u1 = m_vob->spd_obs + m_vob->wk2;

    m_vob->wk1 = std_lowpass_filter1(u1,m_vob->param.Kf,m_vob->wk1);

    m_vob->spd_err = (*m_spd) - m_vob->wk1;
    x1 = std_mulgain32(m_vob->spd_err,m_vob->param.Tf);

    x2 = std_mulgain_nolim(x1,m_vob->param.K1);

    m_vob->wk2 = x2 - m_vob->spd_err;

	x2 = std_mulgain_nolim(x1 , m_vob->param.K2 );

	x3 = std_integral(x1,m_vob->param.K3, m_vob->iu);

	x4 = std_mulgain(m_vob->trq_fil, m_vob->param.Kj);

    m_vob->acc_sum = m_vob->acc_sum + x2 + x3 + x4;

    m_vob->spd_obs = QSATLMT(m_vob->acc_sum,0x2000000,-0x2000000);

    return SERVO_OK;
}



int16_t aux_avib_init(struct atype_vibobs *m_avib,void *m_spd, void *m_cur,int16_t m_axis)
{
    int32_t kx,sx,ky,sy;
	velctrl_object_t *p_vel = (velctrl_object_t *)m_spd;
	curctrl_object_t *p_cur = (curctrl_object_t *)m_cur;


	if(SERVO_PARAMS_EX_MEM_EN == SERVO_ENABLE)
	{

		sev_param_read16(OBJ_MEM_201F_09_ADDR, &m_avib->param.bw,m_axis);
		sev_param_read16(OBJ_MEM_201F_0A_ADDR, &m_avib->param.jgn,m_axis);
		sev_param_read16(OBJ_MEM_201F_0B_ADDR, &m_avib->param.bw2,m_axis);
		sev_param_read16(OBJ_MEM_201F_0C_ADDR, &m_avib->param.damp,m_axis);
		sev_param_read16(OBJ_MEM_201F_0D_ADDR, &m_avib->param.damp2,m_axis);
		sev_param_read16(OBJ_MEM_201F_0E_ADDR, &m_avib->param.fil1,m_axis);
		sev_param_read16(OBJ_MEM_201F_0F_ADDR, &m_avib->param.fil2,m_axis);
	}
	else 
	{
        m_avib->param.bw    = 660;
        m_avib->param.jgn   = 100;
        m_avib->param.bw2   = 0;
        m_avib->param.damp  = 300;
        m_avib->param.damp2 = 0;
        m_avib->param.fil1  = 900;
        m_avib->param.fil2  = 1000;
	}

    //parameters
    //Ks 2 *pi f * Ts
    kx = std_scalkxgain((m_avib->param.bw >> 1),62831853,100000000, &sx,0);
    m_avib->param.Ks = std_pcalkxgain(kx,p_vel->ctrl.param.TS,10000000, &sx,24);

    //kj 32170-->10*pi*2^10
    sx = 0;
    kx = std_pcalkxmulx(p_cur->mot.Imax, p_cur->mot.Kti, 3, &sx);
    kx = std_pcalkxmulx(p_vel->ctrl.param.TS, m_avib->param.jgn, 1, &sx);

    sy = 0;
    ky = std_pcalkxmulx(p_cur->mot.Jm, (100+p_cur->mot.Jrat),1,&sy);
    ky = std_pcalkxmulx(p_cur->mot.Nos,32170, 1,&sy);

    m_avib->param.Kj = std_pcalkxdivx(kx, sx,ky, sy,24);

    //Knd
    m_avib->param.Knd = std_scalkxgain(m_avib->param.damp,1,100,NULL,24);

    //Klpf & Khpf
    /*----------------------------------------------------------*/
    /*															*/
    /*				    2 * 1000000								*/
    /* [0.01ms] = ----------------------------- + adj[0.01ms]	*/
    /*			 	 2*PAI * ResFreq[0.1Hz]						*/
    /*															*/
    /*----------------------------------------------------------*/
    kx = std_scalkxgain(20000000, 1, m_avib->param.bw, &sx, 0);
    kx = std_pcalkxgain(kx, 62831853,100000000, &sx,24);

    ky = std_ksgain2u32(kx);
    kx = ky + ((int32_t)m_avib->param.fil1 * 10);
    kx = (kx < 0)?0:kx;
    m_avib->param.Klpf =std_pcalklpf1gain(kx,(p_vel->ctrl.param.TS + 5)/10,0xF);

    kx = ky + m_avib->param.fil2 * 10;
    kx = (kx < 0)?0:kx;
    m_avib->param.Khpf =std_pcalklpf1gain(kx,(p_vel->ctrl.param.TS + 5)/10,0xF);

    //Khpf1
    m_avib->param.Khpf1 = std_pcalklpf1gain(m_avib->param.bw2,(p_vel->ctrl.param.TS + 5)/10,0xF);
    
    //Knd1
    m_avib->param.Knd1 = std_scalkxgain(m_avib->param.damp2,1,100,NULL,24);

    //variables
    m_avib->spd_err = 0;
    m_avib->spd_obs = 0;
    m_avib->spde_hpf = 0;
    m_avib->spde_lpf = 0;
    m_avib->spde_hpf2 = 0;
    m_avib->spd_cmp   = 0;


    //function
    m_avib->func.fp_avib_init  = aux_avib_init;
    m_avib->func.fp_avib_reset = aux_avib_reset;
    m_avib->func.fp_avib_calculate = aux_avib_calculate;
    
    return SERVO_OK;
}

int16_t aux_avib_reset(struct atype_vibobs *m_avib)
{
    //variables
    m_avib->spd_err = 0;
    m_avib->spd_obs = 0;
    m_avib->spde_hpf = 0;
    m_avib->spde_lpf = 0;
    m_avib->spde_hpf2 = 0;
    m_avib->spd_cmp   = 0;

    return SERVO_OK;
}

int16_t aux_avib_calculate(struct atype_vibobs *m_avib,int32_t *m_spd,int32_t *m_trq)
{
    int32_t x1,x2;
    int32_t u1,u2;
    
    //observer
    m_avib->spd_err = (*m_spd) - m_avib->spd_obs;
    x1 = std_mulgain_nolim(m_avib->spd_err,m_avib->param.Ks);
    x2 = std_mulgain((*m_trq), m_avib->param.Kj);
    m_avib->spd_obs =QSATLMT((m_avib->spd_obs + x1 + x2),0x2000000,-0x2000000);

    //HPF
    u1 = std_highpass_filter1(m_avib->spd_err, m_avib->param.Khpf,&m_avib->spde_hpf);
    //LPF
    m_avib->spde_lpf = std_lowpass_filter1(u1, m_avib->param.Klpf, m_avib->spde_lpf);

    //HPF
    u2 = std_highpass_filter1(m_avib->spde_lpf, m_avib->param.Khpf1,&m_avib->spde_hpf2);

    //VIBRATION HANDLE
    m_avib->spd_cmp = std_mulgain(m_avib->spde_lpf, m_avib->param.Knd) + std_mulgain(u2,m_avib->param.Knd1);
    
    //m_avib->spd_cmp = u1;

    return SERVO_OK;
}




