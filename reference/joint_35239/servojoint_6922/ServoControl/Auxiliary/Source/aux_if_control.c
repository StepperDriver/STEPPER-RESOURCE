#include "cur_motor_params.h"
#include "aux_if_control.h"
#include "app_servo_object.h"
#include "inter_memory_list.h"
#include "sev_fram_operate.h"

int16_t aux_if_control_init(struct ifctrl *m_if,void *m_obj,int16_t m_axis)
{
    (void)m_axis;
    struct servo_object * p_obj = (struct servo_object *)m_obj;
    motor_params_t *p_mot = &p_obj->cur.mot;
    int32_t kx,sx,ky,sy;

    if(SERVO_PARAMS_EX_MEM_EN == SERVO_ENABLE)
    {
		sev_param_read16(OBJ_MEM_2023_01_ADDR, (uint16_t *)&m_if->param.ir, m_axis);
		sev_param_read32(OBJ_MEM_2023_02_ADDR, (uint32_t *)&m_if->param.wr,m_axis);
		sev_param_read32(OBJ_MEM_2023_03_ADDR, (uint32_t *)&m_if->param.ramp_tf,m_axis);
    }
    else 
    {
        m_if->param.ir      = 3000;
        m_if->param.wr      = 167772;//5%
        m_if->param.ramp_tf = 20000;  //10s
    }

    //set TS
    m_if->param.TS      = p_obj->vel.ctrl.param.TS;

    //parameters--------------------------------------------------------------------------------------
    //ramp module coefficuent
    m_if->param.ramp_delta = std_pcalrampdelta((m_if->param.ramp_tf),(m_if->param.TS * 100),Q24(1));
    
    //kf
    sx = 0;
    kx = std_pcalkxmulx(p_mot->Nos,p_mot->PPN,m_if->param.TS,&sx);
    kx = std_pcalkxmulx(kx,411775,1, &sx);

    sy = 0;
    ky = std_pcalkxmulx(16777216,60,10000000,&sy);

    m_if->param.kf = std_pcalkxdivx(kx, sx,ky,sy,24);


    //variables---------------------------------------------------------------------------------------

    m_if->ele_pos = 0;
    m_if->id_out  = 0;
    m_if->iq_out  = 0;
    m_if->ramp_out = 0;
    m_if->ramp_tar = m_if->param.wr;
    m_if->iu[0] = 0;
    m_if->iu[1] = 0;


    //functions---------------------------------------------------------------------------------------
    m_if->func.fp_if_control_init  = aux_if_control_init;
    m_if->func.fp_if_control_reset = aux_if_control_reset;
    m_if->func.fp_if_control       = aux_if_control;

    return SERVO_OK;
}




int16_t aux_if_control_reset(struct ifctrl *m_if)
{

    m_if->ele_pos = 0;
    m_if->id_out  = 0;
    m_if->iq_out  = 0;

    m_if->ramp_out = 0;
    m_if->ramp_tar = m_if->param.wr;

    m_if->iu[0] = 0;
    m_if->iu[1] = 0;

    return SERVO_OK;
}






int16_t aux_if_control(struct ifctrl *m_if)
{
    
    //get speed
    m_if->ramp_out = std_ramp_filter(m_if->ramp_tar,m_if->ramp_out,m_if->param.ramp_delta);
    
    m_if->ele_pos  = std_integral(m_if->ramp_out, m_if->param.kf,m_if->iu);

    if(m_if->ele_pos >= 65536)
    {
        m_if->ele_pos = 0;
        m_if->iu[0] = 0;
        m_if->iu[1] = 0;
    }

    m_if->id_out   = 0;
    m_if->iq_out   = m_if->param.ir;

    return SERVO_OK;
}