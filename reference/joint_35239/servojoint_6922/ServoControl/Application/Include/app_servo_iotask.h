#ifndef __APP_SERVO_IOTASK_H
#define __APP_SERVO_IOTASK_H

#include "misc_basic.h"
#include "misc_config.h"

#ifdef __cplusplus
extern "C"{
#endif

#define DIGITAL_OUTPUT_NUM  (2)

#if (DIGITAL_OUTPUT_NUM > SERVO_DIGITAL_OUTPUT_MAX)
#error the number of digital output ports exceeds the maximum limit!
#endif

typedef struct app_io_param
{
    //input
    uint32_t toggle_ioi_mask;       //IO input inverted mask
	uint32_t plim_sw_ioi_index;     //Positive limit switch index
	uint32_t nlim_sw_ioi_index;     //Negative limit switch index
    uint32_t home_sw_ioi_index;     //home switch io index
    uint32_t servo_sw_ioi_index;    //servo on switch io index
    uint32_t clear_sw_ioi_index;    //servo clear alarm
    uint32_t param_sw_ioi_index;    //gain switch io index
	
    //output
    uint32_t toggle_ioo_mask;       //IO output inverted mask
    uint32_t src_ioo_select;        //io control output source 0:ex 1:in
    uint32_t alarm_ioo_index;       //alarm output index
    uint32_t running_ioo_index;     //running states output index
    uint32_t home_ioo_index;        //homing status output index
    uint32_t spd_reach_ioo_index;   //speed reach output index
    uint32_t phase_find_ioo_index;  //motor phase find complete index
    uint32_t srv_ready_ioo_index;   //servo ready index
    uint32_t brake_hold_ioo_index;  //servo brake hold index
    
    //others
    uint32_t spd_err_ulim;          //motor running limitation           
    uint32_t spd_err_llim;          //motor stop limitation   
}app_io_param_t;


typedef struct app_io_var
{

	uint32_t io_input;          //Input IO status 
	uint32_t io_output;         //Output IO control 
	uint32_t io_output_ex_tmp;  //external Output IO control
    uint32_t io_output_in_tmp;  //internal Output IO control  

    int8_t io_max;            //max num io

	int8_t plim_flag;		//positive limit io flag
	int8_t nlim_flag;		//negative limit io flag

}app_io_var_t;


typedef struct app_io_config
{
	app_io_param_t param;

	app_io_var_t   var;

	struct
	{

		int16_t (*fp_module_init)(struct app_io_config *m_io,int16_t m_axis);
		int16_t (*fp_var_reset)(struct app_io_config *m_io);
		int16_t (*fp_bk_task)(struct app_io_config *m_io,void *m_obj,void *m_state,void *m_task,int16_t m_axis);
	}func;

}app_io_config_t;



int16_t app_io_module_init(app_io_config_t *m_io,int16_t m_axis);
int16_t app_io_var_reset(app_io_config_t *m_io);
int16_t app_io_bk_task(app_io_config_t *m_io,void *m_obj,void *m_state,void *m_task,int16_t m_axis);











#ifdef __cplusplus
}
#endif



#endif

