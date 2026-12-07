#ifndef __CUR_MODEL_DETECT_H
#define __CUR_MODEL_DETECT_H

#include "misc_basic.h"
#include "misc_config.h"

#ifdef __cplusplus
extern "C" {
#endif // DEBUG

typedef struct chirp_param
{
    uint32_t Ts;                //sampling times        [unit:0.1us]
    uint32_t Fs;                //frequency             [unit:Hz]

    uint32_t fre_start;         //chirp start frequency [unit:HZ]
    uint32_t fre_end;           //chirp end frequency   [unit:HZ]
    uint32_t times;             //chirp times           [unit:ms]

    uint32_t Kf1;                //(fre_end - fre_start)/(count*fs)       //Q20
    uint32_t Kf2;                //fre_start/fs       //Q20
    uint32_t count;              //the count of the loop times/ts

}chirp_param_t;


typedef struct chirp
{
    chirp_param_t param;

    uint32_t counter;           //counter
    uint16_t chirp_flag;


    struct
    {
        int16_t (*fp_fdi_chirp_init)(struct chirp *m_chirp);
        int16_t (*fp_fdi_chirp_var_init)(struct chirp *m_chirp);
        int16_t (*fp_fdi_chirp)(struct chirp *m_chirp,int32_t *m_wave);
    }func;
    

}chirp_t;




int16_t fdi_chirp_init(struct chirp *m_chirp);
int16_t fdi_chirp_var_init(struct chirp *m_chirp);
int16_t fdi_chirp(struct chirp *m_chirp,int32_t *m_wave);



#ifdef __cplusplus
}
#endif // DEBUG


#endif // !__CUR_MODEL_DETECT_H