#ifndef __AUX_ALARM_MANAGEMENT_H
#define __AUX_ALARM_MANAGEMENT_H

#include "misc_basic.h"
#include "aux_hardware.h"
#include "cur_motor_params.h"

#ifdef __cplusplus
extern "C" {
#endif

//servo system protect mask bit define
#define SERVO_ALARM_MASK_OC_BIT         0x0001  //servo system over current mask 
#define SERVO_ALARM_MASK_OV_BIT         0x0002  //servo system over voltage mask 
#define SERVO_ALARM_MASK_UV_BIT         0x0004  //servo system under voltage mask 
#define SERVO_ALARM_MASK_MP_BIT         0x0008  //servo system miss phase mask 

#define SERVO_ALARM_MASK_EL_BIT         0x0010  //servo system encoder loss mask 
#define SERVO_ALARM_MASK_OL_BIT         0x0020  //servo system over load mask 
#define SERVO_ALARM_MASK_OT_BIT         0x0040  //servo system over temperature mask 
#define SERVO_ALARM_MASK_IO_BIT         0x0080  //servo system I/O protect mask 

#define SERVO_ALARM_MASK_RE_BIT         0x0100  //servo system regen mask
#define SERVO_ALARM_MASK_SC_BIT         0x0200  //servo system power short circuit mask
#define SERVO_ALARM_MASK_OS_BIT         0x0400  //servo system over speed mask
#define SERVO_ALARM_MASK_OP_BIT         0x0800  //servo system over pressure mask

//servo system power state
//typedef enum power_management_state
//{
//    POWER_IDLE_STATE        = 0x01,             //idle power states
//    POWER_READY_STATE       = 0x02,             //ready to active servo state
//    POWER_ON_STATE          = 0x03,             //servo was activated state
//    //POWER_OP_STATE          = 0x04,             //servo operation
//    POWER_OFF_STATE         = 0x05,             //sevo shut down state
//    POWER_ALM_STATE         = 0x06,             //servo not ready on state

//    POWER_RESERVED_STATE    = 0x8000,

//}power_management_state_t;

typedef union warning_flag
{
	struct
	{
		uint32_t IO_PLIM : 1;		//Position positive limit warning 
		uint32_t IO_NLIM : 1;		//Position negative limit warning

	}bits;

	uint32_t all;


}warning_flag_t;


typedef union alarm_flag
{
    struct
    {
        uint32_t OC         :   1;      //over current alarm mask bit
        uint32_t OV         :   1;      //over voltage alarm mask bit
        uint32_t UV         :   1;      //under voltage alarm mask bit
        uint32_t MP         :   1;      //miss phase alarm mask bit

        uint32_t EL         :   1;      //encoder loss alarm mask bit
        uint32_t OL         :   1;      //over load alarm mask bit
        uint32_t OT         :   1;      //over temperature alarm mask bit
        uint32_t IO         :   1;      //I/O protect

        uint32_t RE         :   1;      //regen protect mask bit
        uint32_t SC         :   1;      //power short circuit mask bit
        uint32_t OS         :   1;      //over speed mask
        uint32_t OP         :   1;      //over pressure mask

        uint32_t PB         :   1;      //phase break
		uint32_t PF			:	1;		//position follow error
		uint32_t BUS		:	1;		//communcation bus error 
        uint32_t STO        :   1;      //sto warning

        uint32_t PUL        :   1;      //pulse input error
        uint32_t PPNE       :   1;      //encoder and motor pole pairs not matching
        uint32_t MPHA       :   1;      // mot phase find fail alarm


		//uint32_t EL2		:	1;		//Encoder2 loss alarm

    }bit;
    
    uint32_t all;
    
}alarm_mask_t;


typedef struct alarm_param
{
    alarm_mask_t mask_flag;     //alarm mask flag

    uint16_t Ts;                //alarm sampleing time | unit[1us] 

    //over current and over load parameters
    int16_t tf_oc;              //over current low pass filter time constant |[unit | 0.01s]
    int16_t tf_ol;              //over load low pass filter time constant |[unit | 0.01s]
    int32_t kf_oc;              //over current low pass filter coefficient [Q24]
    int32_t kf_ol;              //over load low pass filter coefficient [Q24]

    int16_t kg_oc;              // gain coefficient for over current [Q13] (kg_oc*Irate)
    int16_t kg_ol;              // gain coefficient for over load [Q13](kg_ol*Irate)
    int16_t k_pu_to_real;      //gain coefficient from feedback value to real value [Q18]

    int32_t oc_ulim;            // over current max limits[Q10] = [Q5]*[Q5]
    int32_t ol_ulim;            // over load max limits [Q10] = [Q5]*[Q5]
  

    //voltage bus
    int32_t kf_vdc;             //voltage bus low pass filter coefficient [Q24]  
    int16_t vdc_ulim;           //upper limit of bus voltage for protect unit[0.1V]
    int16_t vdc_llim;           //lower limit of bus voltage for protect unit[0.1V]

    //under voltage delay times
    int16_t uv_delay_time;      //servo system under voltage delay time [unit | ms]

    //overspeed 
	int32_t kf_os;              //over speed low pass filter coefficient [Q24]
    int32_t os_ulim;            //upper limit speed of motor
    int32_t os_llim;            //lower limit speed of motor

	//servo self check times
    int16_t self_check_time;    //servo system self check times [unit | ms]


    //temperature and fan
    int32_t kf_mos;             //mosfet low pass filter coefficient [Q24]
	int16_t mos_temp_lim;       //mosfet temperature limitation

	//out of control
	uint32_t perr_win;			//Position following error window [unit:pulse]
	uint16_t perr_win_time;		//Position following error time out[unit:ms]
    
    int16_t fan_on_ulim;        //fan on temperature
    int16_t fan_off_llim;       //fan off temperature

	//braking resistor
    int16_t brake_switch;       // dc bus voltage brake resistor enable parameter


}alarm_param_t;

typedef struct  aux_alarm
{
//parameters-----------------------------------------------------------------------------
    alarm_param_t param;

//variables------------------------------------------------------------------------------
    alarm_mask_t  alarm_flag;
    int16_t alarm;              //true / false

	uint16_t erro_code;			//for cia402
    
    int16_t self_check_flag;
    int16_t self_check_cnt;

    // oc and ol temper variable
    int64_t oc_out_sum;     // over current output sum variable
    int64_t ol_out_sum;     // over load output sum variable
    int32_t oc_out;         // Three-phase current over current effective value summation low pass filter output [Q10]
    int32_t ol_out;         // Three-phase current over load effective value summation low pass filter output [Q10]

	int32_t os_out;			// over speed sum variables 

    int16_t vdc_out;        //vdc lpf out
    int16_t brake_flag;     //brake flag 1:braking on / 0:brake off  
    int16_t uv_delay_cnt;

    int32_t mos_out;        //mos temperature lpf out
	int32_t ctemp_out;      //chip temperature lpf out

    int32_t spd_out;

	uint16_t perr_count;

    uint16_t alm_cnt;       //error code update count
	
	uint16_t enc_stat;		//encoder error

    struct
    {
        //sub module
        int16_t(*fp_alarm_over_load)(struct  aux_alarm *m_alarm,adc_measure_t *m_adc);
        
        int16_t(*fp_alarm_vdc)(struct  aux_alarm *m_alarm,adc_measure_t *m_adc,\
                                void *m_power , int16_t m_axis);
		
		int16_t(*fp_alarm_over_speed)(struct  aux_alarm *m_alarm,void * m_servo,int16_t m_axis);

		int16_t(*fp_alarm_out_control)(struct  aux_alarm *m_alarm,void * m_servo,int16_t m_axis);
        
        int16_t(*fp_alarm_temp)(struct  aux_alarm *m_alarm,adc_measure_t *m_adc,\
                                void*m_drive , int16_t m_axis);

		int16_t (*fp_alarm_comm)(struct  aux_alarm *m_alarm,int16_t m_axis);
        int16_t (*fp_alarm_encoder)(struct  aux_alarm *m_alarm,void *m_obj,int16_t m_axis);
        int16_t (*fp_alarm_sto)(struct  aux_alarm *m_alarm,int16_t m_axis);
        int16_t (*fp_alarm_led)(struct aux_alarm *m_alarm, int16_t m_axis);
        int16_t (*fp_alarm_pulse_input)(struct aux_alarm *m_alarm, int16_t m_axis);
        int16_t (*fp_hardware_oc)(struct aux_alarm *m_alarm, int16_t m_axis);
        
        //module function
        int16_t(*fp_alarm_module_init)(struct  aux_alarm *m_alarm,motor_params_t*m_mot,\
                                        int16_t m_axis);
        int16_t(*fp_alarm_var_init)(struct  aux_alarm *m_alarm,int16_t m_axis);
        int16_t(*fp_alarm_manage)(struct  aux_alarm *m_alarm,void * m_servo,int16_t m_axis);

    }func;
    
}aux_alarm_t;


typedef union aux_power_mask
{
    struct
    {
        uint16_t RELAY : 1;         // 0/enable soft start relay operation, 1/disable soft start relay operation
		uint16_t DBRA  : 1;			// 0/enable dynamic brake disc operation, 1/disable dynamic brake disc operation
        uint16_t EBRA  : 1;         // 0/enable external brake disc operation, 1/disable external brake disc operation
        uint16_t RSVD  : 13;
    }bit;

    uint16_t all;
    
}aux_power_mask_t;

//-------------------------------------------------------------------------------------
//					define the type of dynamic brake closed control mode
//-------------------------------------------------------------------------------------
typedef enum aux_dynamic_mode
{
	DYNAMIC_BRAKE_FREE_STOP		=	0x0001,	//free stop
	DYNAMIC_BRAKE_LINEAR_ADJ	=	0x0002,	//accord to mot spd
	DYNAMIC_BRAKE_CURR_CLOSE	=	0x0003,	//current close loop
	DYNAMIC_BRAKE_FAST_STOP		=	0x0004,	//short circuit low side bridge

	DYNAMIC_BRAKE_RSVD			=	0x8000,

}aux_dynamic_mode_t;

typedef struct aux_dynamic_brake_param
{

	aux_dynamic_mode_t db_mode;	//mode
	int16_t db_cur_lim;			//dynamic brake current peak limit | 15000[Imax]
	int16_t fnc;				// bandwidth in dynamic current loop | unit[Hz]
	int32_t tic;				// integral time constant in dynamic current loop | unit[us]

	int16_t kpc;				// suitable Kp parameter in dynamic current loop | Q9
	int16_t kic;				// suitable Ki parameter in dynamic current loop | Q13

	int16_t co_ulim;			// output upper limit in dynamic current loop
	int16_t co_llim;			// output lower limit in dynamic current loop	
	int32_t ci_ulim;			// integral upper limit in dynamic current loop
	int32_t ci_llim;			// integral lower limit in dynamic current loop

	int32_t stop_spd_lim;

}aux_dynamic_brake_param_t;

typedef struct aux_dynamic_brake
{

	aux_dynamic_brake_param_t param;

	int16_t db_on_flag;

	uint16_t idb;					// dynamic brake peak current feedback
	int16_t	idb_ref;				// dynamic brake peak current reference
	int16_t	udb;					// dynamic brake voltage output

	int32_t	idb_s;					// control output
	reg32_t	idbi_s;					// control integral value output

	struct
	{
		int16_t(*fp_dynamic_brake_open)(struct aux_dynamic_brake * m_db,void *m_obj,int16_t m_axis);
		int16_t(*fp_dynamic_brake_close)(struct aux_dynamic_brake * m_db,void *m_obj,int16_t m_axis);
		int16_t(*fp_dynamic_brake_init)(struct aux_dynamic_brake * m_db,motor_params_t *m_mot,int16_t m_axis);
		int16_t(*fp_dynamic_brake_ctrl)(struct aux_dynamic_brake * m_db,void *m_obj,int16_t m_axis);

	}func;

}aux_dynamic_brake_t;

int16_t dynamic_brake_open(struct aux_dynamic_brake * m_db,void *m_obj,int16_t m_axis);
int16_t dynamic_brake_close(struct aux_dynamic_brake * m_db,void *m_obj,int16_t m_axis);
int16_t dynamic_brake_init(struct aux_dynamic_brake * m_db,motor_params_t *m_mot,int16_t m_axis);
int16_t dynamic_brake_ctrl(struct aux_dynamic_brake * m_db,void *m_obj,int16_t m_axis);


typedef struct aux_power_param
{
    //mask
    aux_power_mask_t mask_flag;
    //power
    int32_t kf_vbus;			//Vbus lpf
    int16_t dv_lim;				//delta bus voltage limit for judge voltage stable[unit:0.1V]
    int16_t vbus_detec_time;	//soft start relay bus voltage detect times | unit [ms]

    int16_t soft_on_thd;		//power soft on Threshold  [unit 0.1v]
    int16_t soft_off_thd;		//power soft off Threshold  [unit 0.1v]

    int16_t brake_disc_delay;   //brake disc excitation delay[unit:ms]

}aux_power_paramt_t;

typedef struct aux_power_management
{
//parameters-----------------------------------------------------------------------------
    aux_power_paramt_t param;

//variables------------------------------------------------------------------------------
    int16_t vbus;                   //voltage bus value [0.1v]
    int16_t vbus_last;              //last cyclical voltage bus value [0.1v]
    int16_t vbus_detec_cnt;         //voltage bus counter

    int16_t brake_disc_cnt;         //excitation counter
    int16_t brake_hold_flag;        //excitation finish and the hold it

    int16_t in_brake_disc_flag;     //from internal
    int16_t ex_brake_disc_flag;     //from external  

    uint16_t soft_start_flag;       //flag for servo system

    //power_management_state_t safe_state;
//functions------------------------------------------------------------------------------
    struct
    {

        int16_t(*fp_power_manage_init)(struct aux_power_management * m_pwr,motor_params_t *m_mot,int16_t m_axis);
        int16_t(*fp_power_manage)(struct aux_power_management * m_pwr ,\
                                    adc_measure_t *m_adc,
                                    driver_output_t *m_drive,int16_t m_axis);

    }func;
    
}aux_power_management_t;





int16_t alarm_over_load(struct  aux_alarm *m_alarm,adc_measure_t *m_adc);

int16_t alarm_over_speed(struct  aux_alarm *m_alarm,void * m_servo,int16_t m_axis);
int16_t alarm_out_control(struct  aux_alarm *m_alarm,void * m_servo,int16_t m_axis);
int16_t alarm_vdc(struct  aux_alarm *m_alarm,adc_measure_t *m_adc,\
                                void *m_power , int16_t m_axis);
int16_t alarm_temp(struct  aux_alarm *m_alarm,adc_measure_t *m_adc,\
                                void*m_drive , int16_t m_axis);
int16_t alarm_comm(struct  aux_alarm *m_alarm,int16_t m_axis);
int16_t alarm_encoder(struct  aux_alarm *m_alarm,void *m_obj,int16_t m_axis);
int16_t alarm_sto(struct  aux_alarm *m_alarm,int16_t m_axis);
int16_t alarm_led(struct aux_alarm *m_alarm, int16_t m_axis);
int16_t alarm_pulse_input(struct aux_alarm *m_alarm, int16_t m_axis);
int16_t alarm_hardware_oc(struct aux_alarm *m_alarm, int16_t m_axis);

//module function
int16_t alarm_module_init(struct  aux_alarm *m_alarm,motor_params_t*m_mot,\
                                        int16_t m_axis);
int16_t alarm_var_init(struct  aux_alarm *m_alarm,int16_t m_axis);
int16_t alarm_manage(struct  aux_alarm *m_alarm,void * m_servo,int16_t m_axis);


int16_t power_manage_init(struct aux_power_management * m_pwr,motor_params_t *m_mot,int16_t m_axis);
int16_t power_manage(struct aux_power_management * m_pwr ,\
                                    adc_measure_t *m_adc,
                                    driver_output_t *m_drive,int16_t m_axis);
#ifdef __cplusplus
}
#endif

#endif // !__AUX_ALARM_MANAGEMENT_H
