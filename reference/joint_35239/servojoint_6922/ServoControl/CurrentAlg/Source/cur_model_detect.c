#include "cur_model_detect.h"
#include "std_math.h"
#include "misc_log.h"

int16_t fdi_chirp_init(struct chirp *m_chirp)
{
    uint32_t ultmp;
    uint64_t ulltmp;
//parameters-----------------------------------------------------------------------------
    if(SERVO_ENABLE == SERVO_PARAMS_EX_MEM_EN)
    {


    }
    else
    {
        m_chirp->param.fre_start = 0;           //0Hz
        m_chirp->param.fre_end   = 1000;        //2kHz
        m_chirp->param.times     = 1000;        //1000ms
        m_chirp->param.Ts        = 625;         //62.5us
        m_chirp->param.Fs        = 16000;       //16KHz
    }

    m_chirp->param.count         = (uint32_t)m_chirp->param.times * (uint32_t)10000 / m_chirp->param.Ts;
    
    ultmp = m_chirp->param.fre_end - m_chirp->param.fre_start;
    ulltmp = ((uint64_t)ultmp << 19);
    //m_chirp->param.Kf = ulltmp / m_chirp->param.count;      //Q20
    m_chirp->param.Kf1 = ulltmp / (m_chirp->param.count * m_chirp->param.Fs);
    m_chirp->param.Kf2 = (m_chirp->param.fre_start << 20) / m_chirp->param.Fs;


//variables------------------------------------------------------------------------------

    m_chirp->counter = 0;
    m_chirp->chirp_flag = SERVO_FALSE;

//functions------------------------------------------------------------------------------

    m_chirp->func.fp_fdi_chirp_init     = fdi_chirp_init;
    m_chirp->func.fp_fdi_chirp_var_init = fdi_chirp_var_init;
    m_chirp->func.fp_fdi_chirp          = fdi_chirp;

//exit-----------------------------------------------------------------------------------
    return SERVO_OK;
}



int16_t fdi_chirp_var_init(struct chirp *m_chirp)
{

//variables------------------------------------------------------------------------------
    m_chirp->counter = 0;
    m_chirp->chirp_flag = SERVO_FALSE;

    return SERVO_OK;
}

//x(n) = Kf *n^2 + f_start *n
int16_t fdi_chirp(struct chirp *m_chirp,int32_t *m_wave)
{
    uint32_t ultmp;
    uint64_t ulltmp;
    m_chirp->counter++;
    
    if((m_chirp->counter <= m_chirp->param.count) && (m_chirp->chirp_flag == SERVO_FALSE))
    {
        ulltmp = (uint64_t)m_chirp->counter * (uint64_t)m_chirp->counter* (uint64_t)m_chirp->param.Kf1; 
        ulltmp = ulltmp + m_chirp->counter * m_chirp->param.Kf2;
        
        //angle
        ultmp  =  ulltmp % 1048576;
        *m_wave = std_sin(ultmp);
    
    }
    else
    {
        *m_wave = 0;
        m_chirp->counter = 0;
        m_chirp->chirp_flag = SERVO_TRUE;
    }
    
    

    return SERVO_OK;
}