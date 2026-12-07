#ifndef __POS_COMMAND_MAKER_H
#define __POS_COMMAND_MAKER_H

#include "misc_basic.h"

#ifdef __cplusplus
extern "C" {
#endif // DEBUG


typedef struct pcmd_maker_param
{
    int16_t pshlx;              //position command multiplying power
    int32_t ts;                 //position maker module sampling time[unit :us]
    int32_t osvpm;              //position command velocity [unit pulse/scan]

    int32_t maxvp;              //actual maximum velocity limit (position command maker) | unit[pulses/scan]
    int32_t vpacc;              //position command acceleration | unit[pulses/scan/scan]
    int32_t vpdec;              //position command deceleration | unit[pulses/scan/scan]
    
}pcmd_maker_param_t;


typedef struct pcmd_maker_var
{

    int16_t endf;               //position command maker end flag | 1/true,0/false
    int32_t vpx;                //velocity of position command | unit[pulses/scan] 
    int32_t vpxrem;             //remainder velocity in position command | unit[pulses/scan]
    int32_t avp;                //absolute value velocity of position command | unit[pulses/scan]
    int32_t n;                  //quotient (avp/vpdec)
    int32_t rem;                //remainder (avp/vpdec)
    int64_t pcmd_out;           //position command output | unit[pulses]
    int64_t pcmd_err;           //position command maker position error

}pcmd_maker_var_t;


typedef struct pcmd_maker
{
    pcmd_maker_param_t param;
    pcmd_maker_var_t var;

    struct
    {
        int16_t (*fp_pcmd_maker)(struct pcmd_maker *m_pmaker,int64_t *pcmd_in,int32_t *m_dpcmd);
    }func;
    

}pcmd_maker_t;




int16_t pcmd_maker(struct pcmd_maker *m_pmaker,int64_t *pcmd_in,int32_t *m_dpcmd);










#ifdef __cplusplus
}
#endif // DEBUG

#endif // !__POS_COMMAND_MAKER_H
