#ifndef __MODEL_CONTROL_H
#define __MODEL_CONTROL_H

#include "misc_basic.h"

#ifdef __cplusplus
extern "C" {
#endif // DEBUG





typedef enum model_type
{
    MFC_TYPE_ONE_MASS = 1,
    MFC_TYPE_TWO_MASS = 2,

    MFC_TYPE_RSVD     = 0X8000,

}model_type_t;

typedef struct mfc_param
{
    model_type_t type;

    uint16_t gn;        //Model following control gain [unit:0.1/s]
    uint16_t zeta;      //Model following control gain compensation[unit:0.1%]
    uint16_t Kft1;      //[unit:%]
    uint16_t Kfv1;      //[unit:%]

    int32_t Kf1[2];     //2-od low pass filter
    int32_t Kf2;
    int32_t Kf3;
    int32_t Kj1;
    int32_t Ktff;          
    int32_t Kvff;


}mfc_param_t;


typedef struct model_control
{
    mfc_param_t param;

    int32_t Pffcmd;
    int32_t Vffcmd;
    int32_t Tffcmd;

    int32_t trqref;
    int32_t velref;     
    
    int32_t lpftmp1[2];
    int32_t lpftmp2[2];
    int32_t elpftmp1[2];
    int32_t elpftmp2[2];

    int32_t FcmdF;
    int32_t Efcmd[3];   //egear pos out
    int32_t Fcmd[3];
    int32_t dFcmd[2];
    int32_t Filo;	
    int32_t dFilwk;	
    int32_t Fwkrem1;	
    int32_t Fwkrem2;
    int32_t Posacc;


    struct
    {

        int16_t (*fp_model_control_init)(struct model_control *m_mfc,void *m_pos,void *m_vel,void*m_cur);
        int16_t (*fp_model_control_reset)(struct model_control *m_mfc);
        int16_t (*fp_model_control)(struct model_control *m_mfc,void *m_pos,int32_t m_dpos);

    }func;

}model_control_t;






int16_t model_control_init(struct model_control *m_mfc,void *m_pos,void *m_vel,void*m_cur);
int16_t model_control_reset(struct model_control *m_mfc);
int16_t model_control(struct model_control *m_mfc,void *m_pos,int32_t m_dpos);









#ifdef __cplusplus
}
#endif // DEBUG


#endif



