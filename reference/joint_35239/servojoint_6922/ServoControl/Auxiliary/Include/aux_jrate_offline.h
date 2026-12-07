#ifndef __AUX_JRATE_OFFLINE_H
#define __AUX_JRATE_OFFLINE_H

#include "misc_basic.h"

#ifdef __cplusplus
extern "C" {
#endif


#define JRATE_INITIAL			0x00
#define JRATE_CW_START			0x01
#define JRATE_CW_STOP			0x02
#define JRATE_CCW_START			0x03
#define JRATE_CCW_STOP			0x04
#define JRATE_SUM_END			0x05
#define JRATE_EX_END			0x08



typedef struct jrate_param
{

	int32_t mkv;					//velocity loop gai
	int32_t mki;					//velocity integral coefficient
	int32_t mkj;					//motor inertia model gain
	int32_t mklpf;					//motor inertia model Tf
	int32_t mjrate;					//motor inertia model J rate defaulte 100%

	int32_t mkk;

    //ramp module
    int32_t ramp_tf;                //ramp time [unit | 1ms]
    int32_t ramp_delta;             //ramp step

	int32_t delay;					//62.5us
	
}jrate_param_t;




typedef struct jrate_offline
{

	jrate_param_t param;

	uint8_t jrate_start;	//operation procedure
	
	int32_t mtrf;			//motor model torque reference
	int32_t mvref;			//motor model velocity reference
	int32_t mvfb;			//motor model velocity feedback for integral
	int32_t mvfbwrk[2];		//motor model velocity integral cache
	int32_t mverr;			//motor model velocity error(mvref - mvfb)
	int32_t mverrkp;		//kp out
	int32_t mverrki;		//ki out
	int32_t mvkiwrk[2];		//ki integral work cache

	int32_t sum1;			//torque sum up-down
	int32_t msum1;			//model torque sum up-down
	int32_t sum2;			//torque sum down-up
	int32_t msum2;			//model torque sum down-up

	int64_t sum3;
	int64_t sum4;

	int32_t j0;				//sum1/msum1
	int32_t j1;				//reserved
	int32_t j2;				//sum2/msum2

	int32_t jrate;			//estimate J rate

	int32_t delay_cnt;		//speed reference interval
	int32_t ramp_out;		//speed up-time---->max speed
	int32_t spd_ref;		//speed reference
	int32_t first_in;

	struct
	{

		int16_t (*fp_jrate_module_init)(struct jrate_offline *m_jrate,void *m_obj,int16_t m_axis);
		int16_t (*fp_jrate_var_reset)(struct jrate_offline *m_jrate);
		int16_t (*fp_jrate_offline_cal)(struct jrate_offline *m_jrate,void *m_task,void *m_obj,int32_t *m_trq);

	}func;


}jrate_offline_t;


int16_t jrate_module_init(struct jrate_offline *m_jrate,void *m_obj,int16_t m_axis);
int16_t jrate_var_reset(struct jrate_offline *m_jrate);
int16_t jrate_offline_cal(struct jrate_offline *m_jrate,void *m_task,void *m_obj,int32_t *m_trq);



#ifdef __cplusplus
}
#endif

#endif
