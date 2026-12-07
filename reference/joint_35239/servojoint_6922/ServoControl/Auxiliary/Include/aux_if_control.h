#ifndef __AUX_IF_CONTROL_H
#define __AUX_IF_CONTROL_H

#include "misc_basic.h"

#ifdef __cplusplus
extern "C" {
#endif




typedef struct ifctrl_param
{
    int16_t ir;     //q axis currrent command [15000 -->Imax]
    int32_t wr;     //motor speed command [16777216 -->Nos]

    int32_t kf;

    int32_t TS;                    //sampling [unit | 0.1us]
    //ramp module
    int32_t ramp_tf;                //ramp time [unit | 1ms]
    int32_t ramp_delta;             //ramp step
    

}ifctrl_param_t;



typedef struct ifctrl
{
    ifctrl_param_t param;
    
    int16_t  iq_out;
    int16_t  id_out;
    int32_t  iu[2];
    uint32_t ele_pos;
    int32_t  ramp_out;
    int32_t  ramp_tar;

    struct
    {
        int16_t (*fp_if_control_init)(struct ifctrl *m_if,void *m_obj,int16_t m_axis);
        int16_t (*fp_if_control_reset)(struct ifctrl *m_if);
        int16_t (*fp_if_control)(struct ifctrl *m_if);
    }func;


}ifctrl_t;





int16_t aux_if_control_init(struct ifctrl *m_if,void *m_obj,int16_t m_axis);
int16_t aux_if_control_reset(struct ifctrl *m_if);
int16_t aux_if_control(struct ifctrl *m_if);













#ifdef __cplusplus
}
#endif


#endif
