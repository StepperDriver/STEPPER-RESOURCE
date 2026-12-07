#include "misc_config.h"
#include "std_filter.h"
#include "model_control.h"
#include "app_servo_object.h"





int16_t model_control_init(struct model_control *m_mfc,void *m_pos,void *m_vel,void*m_cur)
{
    int32_t Hz;
    int32_t kx ,sx;
    posctrl_object_t *p_pos = (posctrl_object_t *)m_pos;
    velctrl_object_t *p_vel = (velctrl_object_t *)m_vel;
	curctrl_object_t *p_cur = (curctrl_object_t *)m_cur;

	if(SERVO_PARAMS_EX_MEM_EN == SERVO_ENABLE)
	{

	}
	else 
	{
        m_mfc->param.type = MFC_TYPE_ONE_MASS;
        m_mfc->param.gn   = 1000;
        m_mfc->param.zeta = 1000;
        m_mfc->param.Kft1  = 100;
        m_mfc->param.Kfv1  = 100;
    }

    if(m_mfc->param.type == MFC_TYPE_ONE_MASS)
    {
        
        Hz = std_scalkxgain(2 * m_mfc->param.zeta,m_mfc->param.gn * 10,62832,NULL,-24);

    }
    else 
    {
    
    }

    //lpf2 param
    std_pcalklpf2gain(Hz,m_mfc->param.zeta, p_vel->ctrl.param.TS * 100,m_mfc->param.Kf1,0xF0);
    
    //diff -->lpf2 Reconfigure parameters
    m_mfc->param.Kf2 = std_scalkxgain(m_mfc->param.Kf1[0],1,0x1000000,NULL,24);
    m_mfc->param.Kf3 = std_scalkskxkx(m_mfc->param.Kf1[1],10000000,p_vel->ctrl.param.TS, NULL,24);

    //spd->kj1->trq
    kx = std_scalkxgain(62831853,1,p_cur->rsv.param.line_num_pctl,&sx,0);
    kx = std_pcalkxgain(kx,p_cur->mot.Jm,10000000,&sx,0);
    kx = std_pcalkxgain(kx,(100 + p_cur->mot.Jrat),p_cur->mot.Imax,&sx,0);
    kx = std_pcalkxgain(kx,16777216,p_vel->ctrl.param.TS, &sx,0);
    m_mfc->param.Kj1 = std_pcalkxgain(kx,1024,p_cur->mot.Kti,&sx,24);

    //kt
    m_mfc->param.Ktff = std_scalkxgain(m_mfc->param.Kft1,1,100,NULL,24);
    
    //kv
    sx = 0;
    kx = std_scalkxgain(6000000,m_mfc->param.Kfv1,p_cur->mot.Nos,&sx,0);
    kx = std_pcalkxgain(kx,0x100000,p_cur->rsv.param.line_num_pctl,&sx,0);
    m_mfc->param.Kvff = std_pcalkxgain(kx,0x10,p_vel->ctrl.param.TS,&sx,24);


    //variables
    m_mfc->Pffcmd     = 0;
    m_mfc->Vffcmd     = 0;
    m_mfc->Tffcmd     = 0;
    m_mfc->FcmdF      = 0;

    m_mfc->velref     = 0;
    m_mfc->trqref     = 0;

    m_mfc->lpftmp1[0] = 0;
    m_mfc->lpftmp1[1] = 0;

    m_mfc->lpftmp2[0] = 0;
    m_mfc->lpftmp2[1] = 0;

    m_mfc->elpftmp1[0] = 0;
    m_mfc->elpftmp1[1] = 0;

    m_mfc->elpftmp2[0] = 0;
    m_mfc->elpftmp2[1] = 0;

    m_mfc->Efcmd[0]  = 0;
    m_mfc->Efcmd[1]  = 0;
    m_mfc->Efcmd[2]  = 0;

    m_mfc->Fcmd[0]  = 0;
    m_mfc->Fcmd[1]  = 0;
    m_mfc->Fcmd[2]  = 0;

    m_mfc->dFcmd[0] = 0;
    m_mfc->dFcmd[1] = 0;
    m_mfc->Filo     = 0;
    m_mfc->dFilwk   = 0;
    m_mfc->Fwkrem1  = 0;
    m_mfc->Fwkrem2  = 0;



    //functions
    m_mfc->func.fp_model_control_init  = model_control_init;
    m_mfc->func.fp_model_control_reset = model_control_reset;
    m_mfc->func.fp_model_control       = model_control;
    

    return SERVO_OK;
}


int16_t model_control_reset(struct model_control *m_mfc)
{
    //variables
    m_mfc->Pffcmd     = 0;
    m_mfc->Vffcmd     = 0;
    m_mfc->Tffcmd     = 0;
    m_mfc->FcmdF      = 0;

    m_mfc->velref     = 0;
    m_mfc->trqref     = 0;

    m_mfc->lpftmp1[0] = 0;
    m_mfc->lpftmp1[1] = 0;

    m_mfc->lpftmp2[0] = 0;
    m_mfc->lpftmp2[1] = 0;

    m_mfc->elpftmp1[0] = 0;
    m_mfc->elpftmp1[1] = 0;

    m_mfc->elpftmp2[0] = 0;
    m_mfc->elpftmp2[1] = 0;

    m_mfc->Efcmd[0]  = 0;
    m_mfc->Efcmd[1]  = 0;
    m_mfc->Efcmd[2]  = 0;

    m_mfc->Fcmd[0]  = 0;
    m_mfc->Fcmd[1]  = 0;
    m_mfc->Fcmd[2]  = 0;

    m_mfc->dFcmd[0] = 0;
    m_mfc->dFcmd[1] = 0;
    m_mfc->Filo     = 0;
    m_mfc->dFilwk   = 0;
    m_mfc->Fwkrem1  = 0;
    m_mfc->Fwkrem2  = 0;

    return SERVO_OK;
}

//s
static int32_t mfc_dtr_cmd_filter(struct model_control *m_mfc,int32_t m_dpos)
{
    int32_t wk;
    int32_t dFilo;
    
    //low pass
    wk = (m_dpos - m_mfc->Filo) - m_mfc->dFilwk;
    wk = std_pfbkxremnolim(wk,m_mfc->param.Kf2,&m_mfc->Fwkrem1);
    m_mfc->dFilwk += wk;

    //diff 
    dFilo = std_mulgain32(m_mfc->dFilwk,m_mfc->param.Kf3);

    //integral
    wk = std_pfbkxremnolim(m_mfc->dFilwk,m_mfc->param.Kf1[1],&m_mfc->Fwkrem2);
    m_mfc->Filo += wk;

    return dFilo;
}


static void mfc_one_mass(struct model_control *m_mfc,void *m_pos,int32_t m_dpos)
{
    int32_t ltmp;
    int32_t epos;
    posctrl_object_t *p_pos = (posctrl_object_t *)m_pos;
    
    m_mfc->Fcmd[1] = m_mfc->Fcmd[0];

    //dpos--> lpf2 -->lpf2
    ltmp = std_pcmd_filter2(m_dpos,m_mfc->param.Kf1,m_mfc->lpftmp1);
    m_mfc->Fcmd[0] = std_pcmd_filter2(ltmp,m_mfc->param.Kf1,m_mfc->lpftmp2);

    //TODO:add internal egear
    if(0 == p_pos->param.mask.bit.FULL_CLOSE)
    {
        //Egear
        p_pos->egear_in.func.fp_pcmd_egear(&p_pos->egear_in,&m_dpos,&epos);
        
        //LPF
        m_mfc->Efcmd[1] = m_mfc->Efcmd[0];
        ltmp = std_pcmd_filter2(epos,m_mfc->param.Kf1,m_mfc->elpftmp1);
        m_mfc->Efcmd[0] = std_pcmd_filter2(ltmp,m_mfc->param.Kf1,m_mfc->elpftmp2);

    }
    else 
    {
        m_mfc->Efcmd[0] = m_mfc->Fcmd[0];
        m_mfc->Efcmd[1] = m_mfc->Fcmd[1];
    }
    //diff --> lpf2
    m_mfc->dFcmd[0] = mfc_dtr_cmd_filter(m_mfc,ltmp);
    
    //spd--->trq
    m_mfc->trqref = std_mulgain(m_mfc->dFcmd[0],m_mfc->param.Kj1);
    m_mfc->velref = m_mfc->Efcmd[1];


    //output
    m_mfc->Pffcmd = m_mfc->Fcmd[1];
    m_mfc->Vffcmd = std_mulgain(m_mfc->velref, m_mfc->param.Kvff);
    m_mfc->Tffcmd = std_mulgain(m_mfc->trqref, m_mfc->param.Ktff);
    m_mfc->Posacc += m_mfc->Pffcmd;
}

static void mfc_two_mass(struct model_control *m_mfc,void *m_pos,int32_t m_dpos)
{
    posctrl_object_t *p_pos = (posctrl_object_t *)m_pos;

}

int16_t model_control(struct model_control *m_mfc,void *m_pos,int32_t m_dpos)
{

    switch (m_mfc->param.type) 
    {
        case MFC_TYPE_ONE_MASS:
            mfc_one_mass(m_mfc,m_pos,m_dpos);
        break;
    
        case MFC_TYPE_TWO_MASS:
            mfc_two_mass(m_mfc,m_pos,m_dpos);
        break;
        default:

        break;
    }

    return SERVO_OK;
}




