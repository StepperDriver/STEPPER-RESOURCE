#ifndef __AUX_HARDWARE_H
#define __AUX_HARDWARE_H

#ifdef __cplusplus
extern "C" {
#endif // DEBUG

#include "misc_basic.h"
#include "misc_config.h"
#include "cur_motor_params.h"
#include "hal_interface.h"

//TEST
#include "aux_observer.h"

extern hal_device_ptr_t gdev_group;

/*--------------------------[hardware config section]----------------------------------*/

/**
 * @brief Product Series (Bits 31:28)
 */
typedef enum {
    SERIES_AC_SERVO       = 0x0,
    SERIES_DC_SERVO       = 0x1,
    SERIES_STEPPER_CLOSED = 0x2
} product_series_e;

/**
 * @brief Voltage Class (Bits 27:24)
 */
typedef enum {
    VOLTAGE_220VAC = 0x0,
    VOLTAGE_380VAC = 0x1,
    VOLTAGE_48VDC  = 0x2,
    VOLTAGE_24VDC  = 0x3
} voltage_class_e;

/**
 * @brief Current Sampling Architecture (Bits 15:12)
 */
typedef enum {
    SAMP_HALL        = 0x0,  // Hall effect sensor
    SAMP_SIGMA_DELTA = 0x1,  // Sigma-Delta modulation
    SAMP_SHUNT_OPAMP = 0x2   // Shunt resistor with Op-Amp
} current_samp_e;

/**
 * @brief Hardware IO / Encoder Board Type (Bits 11:8)
 */
typedef enum {
    IO_BOARD_STANDARD = 0x0, // Standard digital (ABZ/RS485)
    IO_BOARD_RESOLVER = 0x1, // Resolver with RDC chip
    IO_BOARD_FULL_CL  = 0x2  // Full closed-loop (Dual encoder)
} io_board_e;

typedef enum{

    ERR_CODE_OK   = 0,
    ERR_CODE_NULL = -1,
    ERR_CODE_MISC = -2,

    ERR_CODE_RSVD = 0x80000000,

}hp_err_code_e ;


/**
 * @brief 32-bit Hardware Feature Code (Product Code)
 * Note: Designed for Little-Endian architecture. 
 * The first declared field occupies the Least Significant Bits (LSB).
 */
typedef union {

    uint32_t all;                       // Used for direct assignment or EEPROM read/write

    struct {
        uint32_t         hw_revision    : 8;  // [7:0]   Hardware Revision (BCD, e.g., 0x10 = V1.0)
        io_board_e       io_board       : 4;  // [11:8]  IO & Encoder Board Type
        current_samp_e   samp_type      : 4;  // [15:12] Current Sampling Architecture
        uint32_t         rated_current  : 8;  // [23:16] Rated Current in Amperes (A)
        voltage_class_e  voltage_class  : 4;  // [27:24] Voltage Class
        product_series_e product_series : 4;  // [31:28] Product Series
    } bits;
} product_code_u;


/**
 * @brief Hardware profile definition (Pure Integer Implementation)
 * Abstracts the physical analog circuit parameters for current sensing.
 */
typedef struct {
    uint32_t       product_code_mask;    // Mask for look-up table matching
    product_code_u pcode;                // The descriptive bit-field union
    
    // --- Pure Integer Electrical Parameters ---
    uint32_t rated_current_mA;           // Rated current (mA)
    uint32_t max_current_mA;             // Peak current (mA) - CRITICAL FOR SAFETY LIMITS
    uint32_t adc_vref_mV;                // ADC reference voltage (mV)
    uint32_t adc_resolution;             // ADC resolution (e.g., 4096 or 65536)
    
    // For Shunt / Sigma-Delta
    uint32_t shunt_resistor_uOhm;        // Shunt resistor (uOhm)
    uint32_t opamp_gain_x1000;           // Op-amp gain multiplied by 1000
    
    // For Hall sensor
    uint32_t hall_sensitivity_uV_A;      // Hall sensitivity (uV/A)

    //hardware oc check
    uint8_t hardware_oc;
    uint8_t hardware_oc_clear;
    uint8_t hardware_pl;

    uint16_t driver_hs;
    uint16_t driver_ls;

} hardware_profile_t;

typedef union hardware_info
{
    uint8_t bytes[SERVO_AXIS_HARDWARE_PARAM_SIZE];

    struct
    {
        uint32_t vid;               //FIXED
        uint32_t product_code;
        uint32_t revision_number;
        uint32_t serial_number;

    }code;
    
}hardware_info_t;

typedef struct hardware_check
{

    hardware_info_t info;
    uint32_t kia_pre;           //Q12
    int32_t err_code;
    const hardware_profile_t *profile;
    struct
    {
        int16_t (*fp_hardware_check_init)(struct hardware_check *m_hard);
        int16_t (*fp_hardware_check)(struct hardware_check *m_hard,void *m_mot);
        bool    (*fp_hardware_oc)(struct hardware_check *m_hard);
        bool    (*fp_hardware_oc_clear)(struct hardware_check *m_hard);

        bool    (*fp_hardware_pl)(struct hardware_check *m_hard);
        int16_t (*fp_hardware_driver_init)(struct hardware_check *m_hard);

    }func;

}hardware_check_t;


typedef struct hardware_config_param
{
    //input
    int16_t di_mode;

    //encoder
    //motor encoder
    int16_t enc_type_1st;
    uint32_t bd_rate_1st;	//recv baud rate
    uint32_t mt_bits_1st;   //recv Multi Turn Value 
    uint32_t st_bits_1st;   //recv Singal Turn Value

    //tail encoder
    int16_t enc_type_2nd;
    uint32_t bd_rate_2nd;	//recv baud rate
    uint32_t mt_bits_2nd;   //recv Multi Turn Value 
    uint32_t st_bits_2nd;   //recv Singal Turn Value

	//compension encoder
    int16_t enc_type_3rd;
    uint32_t bd_rate_3rd;	//recv baud rate
    uint32_t mt_bits_3rd;   //recv Multi Turn Value 
    uint32_t st_bits_3rd;   //recv Singal Turn Value

    //brake
    brake_type_t brake_type;

	//canopen id
	uint8_t can_id;			//canopen address
	uint8_t modbus_id;		//modbus address

	//pulse output
    uint8_t  pulout_src;    //source of encoder
    uint16_t pulout_type;   //type of output
    uint32_t pulout_fre;    //max fre
    uint32_t pulout_abz_res;//abz res line

    uint16_t pulin_type;   //type of output
    uint32_t pulin_res;     //abz res line

}hardware_config_param_t;

typedef struct hardware_config
{
    hardware_config_param_t param;

    struct
    {
        int16_t(*fp_hardware_config_init)(struct hardware_config *m_hc,int16_t m_axis);
    }func;

}hardware_config_t;

/*--------------------------[adc measurement section]----------------------------------*/
typedef enum cur_phase_sel
{
    AB_PHS = 1,
    BC_PHS = 2,
    AC_PHS = 3,

    RSVD   = 0x8000
    
}cur_phase_sel_t;


typedef struct adc_measure_param
{
//current measurement parameters--------------------------------------------------------
    cur_phase_sel_t  phase_sel; // current sample phase select

    int32_t kia;        // sampling gain of phase current a | unit[Q12]
    int32_t kib;        // sampling gain of phase current b | unit[Q12]
    int32_t kic;        // sampling gain of phase current c | unit[Q12]

    // current sample coefficient adjust parameter
    int16_t kia_adj;    // current sampling adjust coefficient of a phase | [Q12]
    int16_t kib_adj;    // current sampling adjust coefficient of b phase | [Q12]
    int16_t kic_adj;    // current sampling adjust coefficient of c phase | [Q12]


    int32_t ia_ofst;  //offset of a phase adc value
    int32_t ib_ofst;  //offset of a phase adc value
    int32_t ic_ofst;  //offset of a phase adc value

//voltage measurement parameters---------------------------------------------------------
    int32_t kvdc;	    // sampling gain of DC bus Voltage              unit[Q14]
    int32_t kv_uv;	    //sampling gain of u-v phase-phase voltage
    int32_t kv_vw;      //sampling gain of v-w phase-phase voltage
   
    int32_t vdc_ofst;   // offset of DC bus Voltage
    int32_t vuv_ofst;	// offset of u-v phase-phase voltage
    int32_t vvw_ofst;   // offset of v-w phase-phase voltage

//temprature measurement parameters------------------------------------------------------
    int32_t kmos;       //sampling gain of mosfet temperature
    int32_t mos_ofst;   //offset of mosfet temperature
//Analog variables-----------------------------------------------------------------------
	int32_t kana;		//sampling gain of analog input
	int32_t ana_offset;	//offset of analog input
//pressure-------------------------------------------------------------------------------
    int32_t kpre;       //analog --> pressure Q24
    int32_t pre_ofst;   //pressure offset
    int32_t kpre_lpf;   //Q24

}adc_measure_param_t;

typedef struct adc_measure
{
//paramesters----------------------------------------------------------------------------
    adc_measure_param_t param;

//current variables----------------------------------------------------------------------
    int16_t ia;             // current a phase current
    int16_t ib;             // current b phase current
    int16_t ic;             // current c phase current

    int32_t ia_in;          // a phase adc value
    int32_t ib_in;          // b phase adc value
    int32_t ic_in;          // c phase adc value

    int64_t ia_sum;         // sum of a phase adc value
    int64_t ib_sum;         // sum of a phase adc value
    int64_t ic_sum;         // sum of c phase adc value

    uint16_t curr_adj_flg;  // current offset adjust flag SERVO_TRUE/finished,SERVO_FALSE/no
	uint16_t adc_adj_start;	//start flag
    uint16_t curr_adj_cnt;	// current offset adjust count variable


//voltage variables----------------------------------------------------------------------
    int16_t vdc;            //voltage bus value
    int16_t v_uv;           //voltage uv value
    int16_t v_vw;           //voltage vw value

    int32_t vdc_in;         //voltage bus adc value
    int32_t v_uv_in;        //voltage uv  adc value
    int32_t v_vw_in;        //voltage vw adc value

    int64_t vdc_sum;
    int64_t vuv_sum;
    int64_t vvw_sum;

    uint16_t vol_adj_flg;   // voltage offset adjust flag SERVO_TRUE/finished,SERVO_FALSE/no
    uint16_t vol_adj_cnt;	// voltage offset adjust count variable
//temprature variables-------------------------------------------------------------------
    int16_t mos_temp;       //mosfet temperature out [unit:0.01]
    int32_t mos_temp_in;    //mosfet temperature adc value

    int64_t mos_temp_sum;
    uint16_t temp_adj_flg;  // temp offset adjust flag SERVO_TRUE/finished,SERVO_FALSE/no
    uint16_t temp_adj_cnt;	// temp offset adjust count variable

	int32_t chip_temp;

//Analog variables-----------------------------------------------------------------------
	int32_t ana_in;			//analog input value
	int16_t ana_value;		//[unit:mV]

	int64_t  ana_sum;
	uint16_t ana_adj_flg;  // temp offset adjust flag SERVO_TRUE/finished,SERVO_FALSE/no
	uint16_t ana_adj_cnt;  // temp offset adjust flag SERVO_TRUE/finished,SERVO_FALSE/no

//pressure vatiables---------------------------------------------------------------------
    int32_t pre_in;         //pressure input value
    int32_t pre_val;        //Q24 ---> Max pre

	int64_t  pre_sum;
	uint16_t pre_adj_flg;  // temp offset adjust flag SERVO_TRUE/finished,SERVO_FALSE/no
	uint16_t pre_adj_cnt;  // temp offset adjust flag SERVO_TRUE/finished,SERVO_FALSE/no


    uint16_t adc_adj_flg;

//functions------------------------------------------------------------------------------
    struct
    {
//current measurement operation function
        int16_t (*fp_curadc_calculate)(struct adc_measure *m_adc , int16_t m_axis);
        int16_t (*fp_curadc_adjust)(struct adc_measure *m_adc , int16_t m_axis);
        int16_t (*fp_curadc_feedback)(struct adc_measure *m_adc ,\
                                    int16_t *m_ia , int16_t *m_ib,int16_t *m_ic);

//voltage measurement operation function
        int16_t (*fp_voladc_calculate)(struct adc_measure *m_adc , int16_t m_axis);
        int16_t (*fp_voladc_adjust)(struct adc_measure *m_adc , int16_t m_axis);
        int16_t (*fp_voladc_feedback)(struct adc_measure *m_adc ,\
                                    int16_t *m_vdc , int16_t *m_vuv,int16_t *m_vvw);      

//temperatrue measurement operation function   
        int16_t (*fp_tempadc_calculate)(struct adc_measure *m_adc , int16_t m_axis);
        int16_t (*fp_tempadc_adjust)(struct adc_measure *m_adc , int16_t m_axis);
        int16_t (*fp_tempadc_feedback)(struct adc_measure *m_adc , int16_t *m_mos);

//analog input measurement operation function
		int16_t (*fp_anaadc_calculate)(struct adc_measure *m_adc , int16_t m_axis);
		int16_t (*fp_anaadc_adjust)(struct adc_measure *m_adc , int16_t m_axis);
		int16_t (*fp_anaadc_feedback)(struct adc_measure *m_adc , int16_t *m_ana);

//pressure input measurement operation function
        int16_t (*fp_preadc_calculate)(struct adc_measure *m_adc , int16_t m_axis);
        int16_t (*fp_preadc_adjust)(struct adc_measure *m_adc , int16_t m_axis);
        int16_t (*fp_preadc_feedback)(struct adc_measure *m_adc ,int32_t *m_pre);


        //DONE:add operating function define for adc module


        int16_t (*fp_adc_measure_module_init)(struct adc_measure *m_adc,hardware_check_t *m_hard,void*m_mot , int16_t m_axis);
        int16_t (*fp_adc_measure_var_init)(struct adc_measure *m_adc);


    }func;
    

}adc_measure_t;




/*------------------------[encoder measurement section]--------------------------------*/
typedef enum aux_encoder_type
{
    ENCODER_ABS = 1,
    ENCODER_INC = 2,

    REV_ENC_TYPE = 0X8000

}aux_encoder_type_t;

typedef union resv_enc_mask
{
    uint32_t all;

    struct
    {
        uint32_t SCAN  : 3;      //scan time of current loop period
        uint32_t SENC  : 1;      //second encoder enable bit

        uint32_t SDIR  : 1;      //direction of second encoder
		uint32_t ROUT  : 1;		//0:normal 1:Shortest path
        uint32_t PCOM2 : 1;     //the second encoder compensation
		uint32_t TENC  : 1;		//the third encoder enable bit 

		uint32_t SDIR3 : 1;     //direction of third encoder
		uint32_t PCOM3 : 1;		//the third encoder compensation
        uint32_t ZSEL  : 1;     //Z capture signal select | 0/main encoder, 1/aux encoder
        uint32_t FEST  : 1;     //fail encoder data estimate mask flag bit

        uint32_t PHC   : 1;     //electrical angle compensation
        uint32_t MUL   : 1;     //mul turns mask

        uint32_t RSVD : 18;
    }bit;
    

}resv_enc_mask_t;

typedef union resv_enc_flag
{
    struct
    {
        uint32_t ZCAP_EN : 1;
        uint32_t ZCAP_STS: 1;
        uint32_t FAULT   : 1;

        uint32_t RSVD    : 29;

    }bits;

    uint32_t all;
}resv_enc_flag_t;

typedef struct resv_enc_param
{

//mask flag------------------------------------------------------------------------------
    resv_enc_mask_t maskflag;
    aux_encoder_type_t  type;

    int16_t phase_seq;                  //motor phase sequence
    uint16_t acc_num;                   //accumulation times  for moving average filter
	int32_t lpf_fre;					//low pass filter frequency [0.1Hz]
    int32_t klpf_spd_fb;                //low pass filter coefficient of speed feedback | [Q24]

    int32_t pos_ofst;                   //position feedback offset
    int32_t line_num;                   //motor encoder line number in each circle
    int32_t line_num_sec;               //motor secondary encoder line number in each circle
    int32_t line_num_pctl;              //motor position ctrl encoder line number in each circle
	int32_t multi_num_pctl;				//motor position ctrl encoder line number in multi-circle
    int32_t kpos_to_ephi;               // transform coefficient from actual position to electrical phi | unit[Q15]

    int32_t kspd;                       // transform coefficient from differential position to actual speed(first encoder) | unit[Q15]
	int32_t kspd2;                      // transform coefficient from differential position to actual speed(second encoder) | unit[Q15]
    int32_t kphc;                       // dq transform FLUX phase adjust coefficient | unit[Q15]
  
    int32_t pcom2_intv;                  //intervar of position error for encoder
    int32_t pcom2_num;                   //number of table
    int32_t pcom3_intv;                  //intervar of position error for encoder
    int32_t pcom3_num;                   //number of table

	int32_t line_num_trd;               //motor secondary encoder line number in each circle

    int32_t mul0;                       //multi-turn first
    int32_t mul1;                       //multi-turn second
    int32_t mul2;                       //multi-turn third

	int32_t *pcom2_table; 
	int32_t *pcom3_table; 

    int16_t error_cnt_lim;              //encoder error count limitation


}resv_enc_param_t;

typedef struct resv_enc
{
//parameters-----------------------------------------------------------------------------
    resv_enc_param_t param;

//variables------------------------------------------------------------------------------
	int8_t   abs_first_in;
    int16_t  down_cnt;                      //down sampling for encoder in current loop

    int32_t	 pos_cnt;                       //increment position encoder pulse counter 
    int32_t	 pos_cnt_last;                  //the last count value of increment position encoder

    int32_t  pos_in;                        //position input[0~line_num]
    int32_t  pos;                           //motor position[0~line_num]
    int32_t  pos_lst;                       //the last motor position[0~line_num]
    int32_t  pos_mul;						//first encoder multi-count
    uint16_t elec_pos;                      //0~2pi ---> 0~65536

    int16_t	 cnt;                           //position accumulation count variable
    int32_t  pos_delta;                     //increment delta position in sampling period
    int32_t  acc_pos;                       //accumulation position for moving average filter
    int32_t	 pos_dbuf[SERVO_RESV_ACC_NUM];  //moving average filter buffer for delta position
    int32_t  dif_spd;                       //before lowpass motor speed | 2^24---->NOS
    int32_t  mot_spd;                       //motor speed | 2^24---->NOS

// accumulate encoder feedback
    int64_t  acc_enc_fb;                    // accumulate encoder feedback for cogging force

//the second encoder variables
    int32_t  pos2_com;                      //
    int32_t  pos2_org;                      //the original value of second encoder single-count 
    int32_t  pos2;
    int32_t  pos2_cnt;
	int32_t  pos2_mul;						//second encoder multi-count
    int32_t  pos2_lst;
    int32_t  pos2_delta;                    //increment delta position in sampling period
    int64_t  acc_enc_fb2;                   // accumulate encoder feedback for cogging forcet
	int64_t  acc_enc_fb4;				    //tmp for acc encoder feedback

//the third encoder variables
    int32_t  pos3_com;                      //
    int32_t  pos3_org;                      //the original value of second encoder single-count 
    int32_t  pos3;
    int32_t  pos3_cnt;
	int32_t  pos3_mul;						//second encoder multi-count
    int32_t  pos3_lst;
    int32_t  pos3_delta;                     //increment delta position in sampling period
    int64_t  acc_enc_fb3;                    // accumulate encoder feedback for cogging forcet


	int32_t pos_oft;

//home use
    resv_enc_flag_t enc_flag;               // interior encoder flag 
    int64_t acc_enc_cap;                    // the capture value of accumulate encoder variable
	
//pos feedback
	//int32_t  pos_act;						 //mul + sig [unit:pulse]
	//int32_t  spd_act;						 //speed[unit:pulse/s]
	
	int16_t	 cnt2;                           //position accumulation count variable
	int32_t  acc_pos2;                       //accumulation position for moving average filter
	int32_t	 pos2_dbuf[SERVO_RESV_ACC_NUM];  //moving average filter buffer for delta position
	int32_t  dif_spd2;                       //before lowpass motor speed | [unit:pulse/s]

//error estimate
    int32_t  dpulr;                          //encoder estimate delta pulse
    int16_t  erro_cnt;                       //encoder error count variables

	//TEST:observer


//functions------------------------------------------------------------------------------
    struct
    {
        int16_t (*fp_enc_calculate)(struct resv_enc*m_resv,\
                                    void *m_curr,void *m_obj,int16_t m_axis);
        int16_t (*fp_enc_mechspd_feedback)(struct resv_enc*m_resv,int32_t *m_spd);
        int16_t (*fp_enc_mechpos_feedback)(struct resv_enc*m_resv,int32_t *m_pos);
        int16_t (*fp_enc_mechdpos_feedback)(struct resv_enc*m_resv,int32_t *m_pos);
        int16_t (*fp_enc_elecpos_feedback)(struct resv_enc*m_resv,uint16_t *m_pos);
        int16_t (*fp_enc_enable_z_capture)(struct resv_enc*m_resv);
        int16_t (*fp_enc_get_capture_flag)(struct resv_enc *m_resv,uint8_t *flag);
        int16_t (*fp_enc_get_capture_pos)(struct resv_enc *m_resv,int64_t *m_pos);

        int16_t (*fp_enc_module_init)(struct resv_enc*m_resv,\
                                    motor_params_t *m_mot,int16_t m_axis);
        int16_t (*fp_enc_var_init)(struct resv_enc*m_resv);


    }func;
    
}resv_enc_t;


/*-----------------------------[driver output section]---------------------------------*/
typedef union driver_maskflag
{
    struct
    {

        uint16_t BS   : 1;                //IGBT/MOSFET bootstrap
        uint16_t RSVD : 15;

    }bit;
    
    uint16_t all;

}driver_maskflag_t;

typedef struct driver_param
{
//pwm parameters
    uint16_t pwm_dt;          //dead time of pwm [unit :0.1us]
    uint16_t pwm_fre;         //the frequency of pwm carrier wave [unit: KHz]
    uint16_t pwm_mode;        //pwm operation mode

    driver_maskflag_t mask;

}driver_param_t;

typedef struct driver_output
{
//parameters-----------------------------------------------------------------------------
    driver_param_t param;


//variables------------------------------------------------------------------------------
//pwm variables
    uint16_t pwm_clk;         //the clock frequency of pwm module [unit: MHz]
    uint32_t pwm_cnt;         //100% duty --> carrier wave count (up and down)
    uint16_t pwm_dt_cnt;      //dead time --> count

    int16_t  pwm_ready;       //SERVO_ENABLE--->pwm is ready/Else pwm is not ready 

//functions------------------------------------------------------------------------------
    struct
    {
//pwm module operation functions declare
        int16_t (*fp_drv_pwm_enable)(struct driver_output *m_drv,int16_t m_axis);
        int16_t (*fp_drv_pwm_disable)(struct driver_output *m_drv,int16_t m_axis);
        int16_t (*fp_drv_pwm_set_halfduty)(struct driver_output *m_drv,int16_t m_axis);
		int16_t (*fp_drv_pwm_enable_db)(struct driver_output *m_drv,int32_t m_intial,int16_t m_axis);
		int16_t (*fp_drv_pwm_disable_db)(struct driver_output *m_drv,int16_t m_axis);
        int16_t (*fp_drv_pwm_set_duty)(struct driver_output *m_drv,\
                                    uint32_t *m_da, uint32_t *m_db,uint32_t *m_dc,\
                                    int16_t m_axis);
//GPIO module operation function decalre
        int16_t (*fp_fan_on)(struct driver_output *m_drv,int16_t m_axis);
        int16_t (*fp_fan_off)(struct driver_output *m_drv,int16_t m_axis);

        int16_t (*fp_relay_on)(struct driver_output *m_drv,int16_t m_axis);
        int16_t (*fp_relay_off)(struct driver_output *m_drv,int16_t m_axis);

        int16_t (*fp_brake_disc_excitation)(struct driver_output *m_drv,int16_t m_axis);
        int16_t (*fp_brake_disc_hold)(struct driver_output *m_drv,int16_t m_axis); 
        int16_t (*fp_brake_disc_off)(struct driver_output *m_drv,int16_t m_axis);

//IO input
		int16_t (*fp_io_get_input_value)(struct driver_output *m_drv,uint32_t *m_reg,int16_t m_axis);
		int16_t (*fp_io_set_output_value)(struct driver_output *m_drv,uint32_t *m_reg,int16_t m_axis);

//driver output module
        int16_t (*fp_drv_init)(struct driver_output *m_drv,int16_t m_axis);
    }func;
    
}driver_output_t;

/*-----------------------[HARDWARE INFO FUNCTION DECLEAR]----------------------------*/
int16_t hardware_check_init(struct hardware_check *m_hard);
int16_t hardware_check(struct hardware_check *m_hard,void *m_mot);
bool    hardware_pl(struct hardware_check *m_hard);
bool    hardware_oc(struct hardware_check *m_hard);
bool    hardware_oc_clear(struct hardware_check *m_hard);
int16_t hardware_set_driver(struct hardware_check *m_hard);

/*-----------------------[HARDWARE CONFIG FUNCTION DECLEAR]----------------------------*/
int16_t hardware_config_init(struct hardware_config *m_hc,int16_t m_axis);

/*-------------------------[CURRENT ADC FUNCTION DECLEAR]------------------------------*/

int16_t curadc_calculate(struct adc_measure *m_adc , int16_t m_axis);
int16_t curadc_adjust(struct adc_measure *m_adc , int16_t m_axis);
int16_t curadc_feedback(struct adc_measure *m_adc ,\
                        int16_t *m_ia , int16_t *m_ib,int16_t *m_ic);

int16_t voladc_calculate(struct adc_measure *m_adc , int16_t m_axis);
int16_t voladc_adjust(struct adc_measure *m_adc , int16_t m_axis);
int16_t voladc_feedback(struct adc_measure *m_adc ,\
                                    int16_t *m_vdc , int16_t *m_vuv,int16_t *m_vvw);

int16_t tempadc_calculate(struct adc_measure *m_adc , int16_t m_axis);
int16_t tempadc_adjust(struct adc_measure *m_adc , int16_t m_axis);
int16_t tempadc_feedback(struct adc_measure *m_adc , int16_t *m_mos);

int16_t anaadc_calculate(struct adc_measure *m_adc , int16_t m_axis);
int16_t anaadc_adjust(struct adc_measure *m_adc , int16_t m_axis);
int16_t anaadc_feedback(struct adc_measure *m_adc , int16_t *m_ana);

int16_t preadc_calculate(struct adc_measure *m_adc , int16_t m_axis);
int16_t preadc_adjust(struct adc_measure *m_adc , int16_t m_axis);
int16_t preadc_feedback(struct adc_measure *m_adc , int32_t *m_pre);


int16_t adc_measure_module_init(struct adc_measure *m_adc,hardware_check_t *m_hard,void*m_mot , int16_t m_axis);
int16_t adc_measure_var_init(struct adc_measure *m_adc);


/*------------------------[ENCODER MEASUREMENT SECTION]--------------------------------*/
int16_t enc_calculate(struct resv_enc*m_resv,\
                                    void *m_curr,void *m_obj,int16_t m_axis);
int16_t enc_mechspd_feedback(struct resv_enc*m_resv,int32_t *m_spd);
int16_t enc_mechpos_feedback(struct resv_enc*m_resv,int32_t *m_pos);
int16_t enc_mechdpos_feedback(struct resv_enc*m_resv,int32_t *m_pos);
int16_t enc_elecpos_feedback(struct resv_enc*m_resv,uint16_t *m_pos);

int16_t enc_enable_z_capture(struct resv_enc*m_resv);
int16_t enc_get_capture_flag(struct resv_enc *m_resv,uint8_t *flag);
int16_t enc_get_capture_pos(struct resv_enc *m_resv,int64_t *m_pos);


int16_t enc_module_init(struct resv_enc*m_resv,\
                                    motor_params_t *m_mot,int16_t m_axis);
int16_t enc_var_init(struct resv_enc*m_resv);

/*-----------------------------[DRIVER OUTPUT SECTION]---------------------------------*/
//pwm module operation functions declare
int16_t drv_pwm_enable(struct driver_output *m_drv,int16_t m_axis);
int16_t drv_pwm_disable(struct driver_output *m_drv,int16_t m_axis);
int16_t drv_pwm_set_halfduty(struct driver_output *m_drv,int16_t m_axis);
int16_t drv_pwm_enable_dynamic_brake(struct driver_output *m_drv,int32_t m_intial,int16_t m_axis);
int16_t drv_pwm_disable_dynamic_brake(struct driver_output *m_drv,int16_t m_axis);
int16_t drv_pwm_set_duty(struct driver_output *m_drv,\
                                    uint32_t *m_da, uint32_t *m_db,uint32_t *m_dc,\
                                    int16_t m_axis);
//GPIO module operation function decalre

int16_t fan_on(struct driver_output *m_drv,int16_t m_axis);
int16_t fan_off(struct driver_output *m_drv,int16_t m_axis);

int16_t relay_on(struct driver_output *m_drv,int16_t m_axis);
int16_t relay_off(struct driver_output *m_drv,int16_t m_axis);

int16_t brake_disc_excitation(struct driver_output *m_drv,int16_t m_axis);
int16_t brake_disc_hold(struct driver_output *m_drv,int16_t m_axis); 
int16_t brake_disc_off(struct driver_output *m_drv,int16_t m_axis);

//IO input
int16_t io_get_input_value(struct driver_output *m_drv,uint32_t *m_reg,int16_t m_axis);
int16_t io_set_output_value(struct driver_output *m_drv,uint32_t *m_reg,int16_t m_axis);

//driver module
int16_t drv_init(struct driver_output *m_drv,int16_t m_axis);

#ifdef __cplusplus
}
#endif // DEBUG

#endif // !__AUX_MEASURE_H



