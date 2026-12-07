#ifndef __APP_SERVO_USER_H
#define __APP_SERVO_USER_H

#include "misc_basic.h"
#include "std_filter.h"
#include "app_servo_home.h"
#include "misc_config.h"

#ifdef __cplusplus
extern "C"{
#endif

/*----------------------------------[user control word]--------------------------------*/

typedef union user_servo_controlword
{
    struct
    {
        uint16_t so         : 1;	//switch on
        uint16_t ev			: 1;	//enable voltage
        uint16_t qs         : 1;	//quick stop
        uint16_t eo			: 1;	//enable operation
        uint16_t oms		: 3;	//operation mode specific
        uint16_t fr			: 1;	//fault reset
        uint16_t ht         : 1;	// halt
        uint16_t rsvd       : 7;	//reserved
    }bits;
    uint16_t all;
    
}user_servo_cw_t;

#define USER_CW_OMS_GET_BIT0(oms)	((0x01 & oms) >> 0)
#define USER_CW_OMS_GET_BIT1(oms)	((0x02 & oms) >> 1)
#define USER_CW_OMS_GET_BIT2(oms)	((0x04 & oms) >> 2)

#define USER_SW_SET_BIT10(sw)		(sw = ((sw) | (0x0400)))
#define USER_SW_SET_BIT12(sw)		(sw = ((sw) | (0x1000)))
#define USER_SW_SET_BIT13(sw)		(sw = ((sw) | (0x2000)))

#define USER_SW_CLR_BIT10(sw)		(sw = ((sw) & (0xFBFF)))
#define USER_SW_CLR_BIT12(sw)		(sw = ((sw) & (0xEFFF)))
#define USER_SW_CLR_BIT13(sw)		(sw = ((sw) & (0xDFFF)))

/*----------------------------------[user control mode]--------------------------------*/

typedef enum app_user_mode 
{
	APP_USER_CTRL_MODE_NONE = 0X00,	//No mode change / no mode assigned
	APP_USER_CTRL_MODE_PP	= 0X01,	//Profile position mode
	APP_USER_CTRL_MODE_VL	= 0X02,	//Velocity mode -->not support
	APP_USER_CTRL_MODE_PV	= 0X03,	//Profile velocity mode
	APP_USER_CTRL_MODE_TQ	= 0X04,	//Torque profile mode
	APP_USER_CTRL_MODE_HM	= 0X06,	//Homing mode
	APP_USER_CTRL_MODE_IP	= 0X07,	//Interpolated position mode
	APP_USER_CTRL_MODE_CSP	= 0X08,	//Cyclic synchronous position mode
	APP_USER_CTRL_MODE_CSV	= 0X09,	//Cyclic synchronous velocity mode
	APP_USER_CTRL_MODE_CST	= 0X0A,	//Cyclic synchronous torque mode
    APP_USER_CTRL_MODE_CSPR = 0X0B, //Cyclic synchronous pressure mode

	APP_USER_CTRL_MODE_VS	= 0X7F,	//velocity stop mode

    APP_USER_CTRL_MODE_AOA  = 0XFF, //ADC 
    APP_USER_CTRL_MODE_MIPA = 0XFE, //phase judge


	APP_USER_CTRL_MODE_RSVD	= 0X80,	//reserved

}app_user_mode_t;

typedef union user_mode_sup
{
	struct
	{
		uint32_t PP  : 1;
		uint32_t VL  : 1;
		uint32_t PV  : 1;
		uint32_t PT  : 1;
		uint32_t RV1 : 1;
		uint32_t HM  : 1;
		uint32_t IP  : 1;
		uint32_t CSP : 1;
		uint32_t CSV : 1;
		uint32_t CST : 1;
		uint32_t RV2 : 22;
		
	}bits;

	uint32_t all;

}user_mode_sup_t;

/*---------------------------[quick stop option code]----------------------------------*/

#define QUICK_STOP_DEFAULT_SPD_DEC_VALUE (16777216)
#define QUICK_STOP_DEFAULT_TRQ_DEC_VALUE (0xDC)

/*--------------------------------[user command structure]-----------------------------*/
//typedef struct app_user_cmd
//{
	
//	//PP mode command
//	struct
//	{
//		int16_t pos_update;			//position command parameter update
//		int32_t pos_stop_ref;		//position stop [unit:pulse    ]
//		int32_t vel_stop_ref;		//velocity stop [unit:pulse/s  ]
//		int32_t vmax_ref;			//velocity max  [unit:pulse/s  ]
//		int32_t acc_ref;			//velocity stop [unit:pulse/ss ]
//		int32_t dec_ref;			//velocity stop [unit:pulse/ss ]
//	}PP;
	
//	//PV mode command
//	struct 
//	{
//		int32_t spd_ref;			//velocity reference [unit:pulse/s]
//	}PV;

//	//PT mode command
//	struct
//	{
//		int32_t trq_ref;			//torque reference [unit:0.1%*Irate]
//	}PT;
	

//}app_user_cmd_t;

/*---------------------------------[user command source]-------------------------------*/
typedef enum app_user_cmdsrc 
{
	APP_USER_CMD_SRC_PC		= 0X0000,	//pc cotrol 
	APP_USER_CMD_SRC_EC		= 0X0001,	//ethercat
	APP_USER_CMD_SRC_CN		= 0X0002,	//canopen
	APP_USER_CMD_SRC_MD		= 0X0003,	//modbus
	APP_USER_CMD_SRC_AN		= 0x0004,	//analog
    APP_USER_CMD_SRC_PL     = 0x0005,   //pulse in

	APP_USER_CMD_SRC_RD     = 0x8000,	//max

}app_user_cmdsrc_t;


/*---------------------------------[user command direction]----------------------------*/
typedef enum app_user_cmddir
{
	APP_CMD_POS_DIR = 0,
	APP_CMD_NEG_DIR = 1,


	APP_CMD_RSVD    = 0X80,

}app_user_cmddir_t;

/*---------------------------------[task control mode]---------------------------------*/
typedef enum app_ctrl_mode
{
	SERVO_CTRL_POS          = 0x0000,	//position control mode in user task
	SERVO_CTRL_SPD			= 0x0001,	//speed control mode in user task
	SERVO_CTRL_TRQ			= 0x0002,	//torque control mode in user task

    SERVO_CTRL_PRE			= 0x0003,	//torque control mode in user task
    SERVO_CTRL_AOA          = 0x0004,   //adc
    SERVO_CTRL_MIPA         = 0x0005,   //mipa
	SERVO_CTRL_RSVD			= 0x8000,

}app_ctrl_mode_t;

/*-----------------------------------[sequence mask]-----------------------------------*/

typedef union  app_user_mask
{
	struct
	{
		uint32_t PLIM  : 1;				//the position limitation mask flag
		uint32_t VLIM  : 1;				//the velocity limitation mask flag
		uint32_t ALIM  : 1;				//the Acc\Dec limitation mask flag
		uint32_t IOLIM : 1;				//I/O limit mask flag

        uint32_t HMOFT : 1;             //0 enable 1 disable 
        uint32_t IOLIMMOD : 1;          //0 mode one 1 mode two
		uint32_t RSVD  : 27;			//reserved

	}bits;

	uint32_t all;

}app_user_mask_t;

/*-------------------------------[Sequence pre task mode]------------------------------*/ 

typedef union app_pd_task_mask
{
    struct
    {
        
        uint16_t AOA  : 1;              //servo adc offset adjust task mask bit
        uint16_t MIPA : 1;              ////servo motor initialize phase adjust mask bit
    
        uint16_t RSVD : 14;

    }bits;
    
    uint16_t all;

}app_pd_task_mask_t;

typedef struct app_pd_task_param
{

    app_pd_task_mask_t mask;
    uint32_t           delay_time;      //interval circle
    int16_t            mipa_cur_ref;    //flux present

}app_pd_task_param_t;


typedef struct app_pd_task
{

    app_pd_task_param_t param;

    int8_t   pd_task[SERVO_PD_TASK_NUM];        //task buffer
    uint16_t step_cur;          //current predecessor task steps
    uint16_t step_total;        //total predecessor task steps
    uint16_t is_active;         //active predecessor task
    uint32_t delay_cnt;

    struct
    {
        int16_t (*fp_pdtask_module_init)(struct app_pd_task *m_pd,void *m_obj,int16_t m_axis);
        int16_t (*fp_pdtask_isr)(struct app_pd_task *m_pd,void *m_obj,void *m_task,void *m_state);
        int16_t (*fp_pdtask_var_init)(struct app_pd_task *m_pd,void *m_obj);

    }func;

}app_pd_task_t;

int16_t app_pdtask_module_init(struct app_pd_task *m_pd,void *m_obj,int16_t m_axis);
int16_t app_pdtask_isr(struct app_pd_task *m_pd,void *m_obj,void *m_task,void *m_state);
int16_t app_pdtask_var_init(struct app_pd_task *m_pd,void *m_obj);



/*--------------------------------[sequence parameters]--------------------------------*/
typedef struct app_user_param
{
	app_user_mask_t   mask_flag;		//mask
//shared variables-----------------------------------------------------------------------
	
	app_user_mode_t	  user_mode;		//user mode
	app_user_mode_t	  user_mode_tmp;	//user mode tmp
	user_mode_sup_t   sup_mode;			//supported drive modes 

	app_ctrl_mode_t   ctrl_mode;		//control mode for task function
	app_user_cmdsrc_t cmd_src;			//user command source
	app_user_cmddir_t cmd_dir;

//accelerate & decelerate parameter define for only for app tuning-----------------------
	int32_t pos_delta;			//position dec [unit:pulse]
	int32_t vel_delta;			//velocity dec [unit:16777216 Vmax]
	int32_t trq_delta;			//torque dec [unit:15000 Imax]

//profile position parameters------------------------------------------------------------
	uint32_t pos_window;		//posotion placement error window [unit:pulse]
	uint16_t pos_win_time;		//posotion placement error window time [unit:count] ms-->count 1ms = 16
	uint32_t max_pv;			//DS402:0X607F max profile velocity [unit:pulse/s]
	uint32_t max_mv;			//max motor velocity [unit:pulse/s] r/min -->pulse/s
	uint32_t max_acc;			//max acceleration [unit:pulse/ss ]
	uint32_t max_dec;			//Max deceleration [unit:pulse/ss ]

	int32_t pos_max_range;		//Max position range limit [unit:pulse]
	int32_t pos_min_range;		//Min position range limit [unit:pulse]
	int32_t pos_home_offset;	//the difference between the zero position for the application and the machine home position [unit:pulse]
	int32_t pos_soft_max;		//Max software position limit [unit:pulse]
	int32_t pos_soft_min;		//Min software position limit [unit:pulse]

//profile velocity parameters------------------------------------------------------------
	uint16_t vel_window;		//velocity placement error window [unit:pulse/s]
	uint16_t vel_win_time;		//velocity placement error window time [unit:count] ms-->count 1ms = 16

	uint16_t vel_threshold;		//velocity threshold [unit:pulse/s]
	uint16_t vel_thd_time;		//velocity threshold time [unit:count] ms-->count 1ms = 16

	int32_t kvcmd_to_pu;		//pulse/s-->[Q24/NOS]
	int32_t kpu_to_vcmd;		//[Q24/NOS]-->pulse/s
	slope_filter_t v_slope;

//profile torque parameters--------------------------------------------------------------
	uint16_t trq_max;			//the max torque [unit:0.1% * Trate]
	uint32_t trq_rate;			//the rated torque [unit:0.001Nm]
	uint16_t cur_max;			//the max current [unit:0.1% * Irate]
	uint32_t cur_rate;			//the rated current[mA]

	int32_t kicmd_to_pu;		//0.1%*Irate-->[15000/Imax]
	int32_t kpu_to_icmd;		//[15000/Imax]-->0.1%*Irate
	uint32_t trq_slope;			//torque slope[unit:0.1%*Irate/s]
	slope_filter_t i_slope;

//profile pressure parameters------------------------------------------------------------

	int32_t kprecmd_to_pu;		//0.1%*Pre max-->[16777216/Pre max]
	int32_t kpu_to_precmd;		//[16777216/Pre max]-->0.1%*Pre max
    uint32_t pre_slope;			//pressure slope[unit:0.1%*Pre max/s]
    slope_filter_t p_slope;
//quick stop parameters------------------------------------------------------------------
	int16_t  qs_mode;			//quick stop operation mode
	int32_t  qs_spd_lim;		//the limitation speed of quick stop mode 

//mode switch speed limatation-----------------------------------------------------------
	int32_t stop_spd_lim;		//the limitation of speed
	int32_t fre;				//s / scan

//homing mode parameters-----------------------------------------------------------------
	int8_t  hm_mode;			//home mode
	int32_t hm_enc_mul;			//home encoder multiple-value
	int32_t hm_enc_sig;			//home encoder single-value
//motion mode
	int16_t motion_mode;		//0:tarpezpidal 1:doubes
//canopen id-----------------------------------------------------------------------------
	//uint8_t can_id;

}app_user_param_t;


/*---------------------------------[sequence variables]--------------------------------*/
typedef struct app_user_var
{
//control word---------------------------------------------------------------------------
	user_servo_cw_t cw;			//control word get from fsm
	user_servo_cw_t cw_last;	//last period control word get from fsm
//user mode------------------------------------------------------------------------------
    app_user_mode_t user_mode_ex;
    app_user_mode_t user_mode_in;

//profile position command buffer for canopen ethercat----------------------------------
	int32_t pos_stop_ref_can_tmp;		//position stop [unit:pulse    ]
	uint32_t vel_stop_ref_can_tmp;		//velocity stop [unit:pulse/s  ]
	uint32_t vmax_ref_can_tmp;			//velocity max  [unit:pulse/s  ]
	uint32_t acc_ref_can_tmp;			//acc			[unit:pulse/ss ]
	uint32_t dec_ref_can_tmp;			//dec			[unit:pulse/ss ]
	int32_t pos_offset_can_tmp;			//position offset [unit:pulse    ]


//profile velocity command buffer for canopen ethercat----------------------------------
	int32_t spd_ref_can_tmp;			//velocity target [unit:pulse/s  ]
	int32_t spd_offset_can_tmp;			//velocity offset [unit:pulse/s  ]

//profile torque command buffer for canopen ethercat----------------------------------
	int16_t trq_ref_can_tmp;			//torque reference tmp [unit:0.1%*Irate]
	uint32_t trq_acc_can_tmp;			//torque acc tmp [unit:0.1%*Irate]
	int32_t trq_offset_can_tmp;			//torque offset tmp [unit:0.1%*Irate]

//home mode command buffer for canopen and ethercat------------------------------------
	uint32_t hm_spd_search_sw_can_tmp;			//velocity max	[unit:pulse/s  ]
    uint32_t hm_spd_search_inx_can_tmp;			//velocity max	[unit:pulse/s  ]
	uint32_t hm_acc_can_tmp;                    //acc			[unit:pulse/ss ]

//Qquick stop command buffer for canopen and ethercat----------------------------------
	uint32_t qs_dec_can_tmp;	//Quick stop deceleration [unit:pulse/ss]


//command variables define for task function---------------------------------------------
	int32_t iq_cmd;				//q-axis current command from sequence control module	[unit:Imax/15000]
	int32_t spd_cmd;			//velocity command from sequence control module			[unit:NOS/Q24]
	int32_t pcmd_delta;			//delta position command from sequence control module	[uint:pulse]
	int32_t dpcmd;				//delta position command set into task					[uint:pulse]	
	int32_t dvcmd;				//velocity command set into task						[unit:NOS/Q24]
	int32_t dtcmd;				//torque command set into task							[unit:Imax/15000]
	int32_t vcmd_com;			//velocity command compensation							[unit:NOS/Q24]
	int32_t tcmd_com;			//torque command compensation							[unit:Imax/15000]

    int32_t pre_cmd;            //pressure command from sequence control module         [unit:Pmax/Q24]
    int32_t dprecmd;			//pressure command set into task                        [unit:Pmax/Q24]
	

//velocity stop control mode
	int32_t abs_spd;			//the motor abs speed
	int32_t stop_flag;			//the motor stop flag

//profile pressure variables-------------------------------------------------------------
	int16_t pre_ref;			//pressure reference [unit:0.1%*Pre_rate]
	int16_t pre_out;			//pressure command from sequence control module  [unit:0.1%*Pre_rate]

	int16_t pre_act;			//the pressure acual value [unit:0.1%*Pre_rate]
//profile torque variables---------------------------------------------------------------
	int16_t trq_ref;			//torque reference [unit:0.1%*Irate]
	int16_t trq_out;			//torque command from sequence control module  [unit:0.1%*Irate]

	int16_t trq_act;			//the torque acual value [unit:0.1%*Irate]
	int16_t cur_act;			//the torque acual value [unit:0.1%*Irate]

//profile velocity variables-------------------------------------------------------------
	int32_t  spd_ref;			//velocity reference [unit:pulse/s]
	uint32_t spd_acc;			//velocity acc delta [unit:pulse/ss]
	uint32_t spd_dec;			//velocity dec delta [unit:pulse/ss]
	int32_t  spd_out;			//velocity reference [unit:pulse/s]
	int16_t  spd_reach_flag;	//speed command reached flag | 1/reached, 0/not reached
	int16_t  spd_reach_cnt;		//reach count for window time
	int16_t  spd_stop_flag;		//speed command reached flag | 1/stop, 0/moving
	int16_t  spd_stop_cnt;		//stop count for window time
	int32_t  spd_act;			//motor actual speed


//profile position  variables------------------------------------------------------------
	int16_t pos_update;			//position command parameter update
	int32_t pos_stop_ref;		//position stop [unit:pulse    ]
	uint32_t vel_stop_ref;		//velocity stop [unit:pulse/s  ]
	uint32_t vmax_ref;			//velocity max  [unit:pulse/s  ]
	uint32_t acc_ref;			//velocity stop [unit:pulse/ss ]
	uint32_t dec_ref;			//velocity stop [unit:pulse/ss ]
	int32_t pos_act;			//tail position actual value
	int32_t pos_act_inl;
	int32_t pos_err;			//the pos follow error

    int64_t pcmd_acc;			//accumulate position command
    int64_t pos_ref_acc;		//position abs
    int64_t pos_ref_last;		//position abs 
	int64_t vel_ff_traj;		//traj
	int64_t trq_ff_traj;		//traj
	int64_t pos_acc_offset;
	int32_t pos_demand;

	int16_t pos_reach_flag;		//position command reached flag | 1/reached, 0/not reached
	int16_t pos_reach_cnt;		//reach count for window time

//quick stop-----------------------------------------------------------------------------
	int16_t  qs_flag;			//quick stop flag
	uint32_t qs_dec;			//quick stop deceleration
	uint32_t trq_slope_qs;		//torque slope[unit:0.1%*Irate/s]
	uint32_t spd_dec_qs;		//velocity dec delta [unit:pulse/ss]

//home mode------------------------------------------------------------------------------
	int8_t hm_start;			//home start flag
    int8_t hm_flag;             //home flag
	uint32_t hm_spd_search_sw;  //Home velocity for searching switch
    uint32_t hm_spd_search_inx; //Home velocity for searching index
	uint32_t hm_acc;			//Homing acceleration
    //int32_t hm_spd_user;        //For homing plan

	uint32_t vbus;
}app_user_var_t;

/*---------------------------------[sequence structure]--------------------------------*/
typedef struct app_user_seq
{

	app_user_param_t param;
	app_user_var_t   var;

    app_servo_home_t home;
    app_pd_task_t    pd_task;

	struct 
	{
        int16_t (*fp_seqctrl_module_init)(struct app_user_seq *m_seq,void *m_obj,int16_t m_axis);
        int16_t (*fp_seqctrl_var_init)(struct app_user_seq *m_seq,void *m_obj);
		int16_t (*fp_seqctrl_isr)(struct app_user_seq *m_seq,void *m_obj,void *m_task,void *m_state);
        int16_t (*fp_seqstop_isr)(struct app_user_seq *m_seq,void *m_obj,void *m_task,void *m_state);
		int16_t (*fp_seqctrl_cvt)(struct app_user_seq *m_seq,void *m_obj,void *m_task,void *m_state);
	}func;

}app_user_seq_t;



int16_t app_seqctrl_module_init(struct app_user_seq *m_seq,void *m_obj,int16_t m_axis);
int16_t app_seqctrl_var_init(struct app_user_seq *m_seq,void *m_obj);
int16_t app_seqctrl_isr(struct app_user_seq *m_seq,void *m_obj,void *m_task,void *m_state);
int16_t app_seqstop_isr(struct app_user_seq *m_seq,void *m_obj,void *m_task,void *m_state);
int16_t app_seqctrl_cvt(struct app_user_seq *m_seq,void *m_obj,void *m_task,void *m_state);


















#ifdef __cplusplus
}
#endif



#endif
