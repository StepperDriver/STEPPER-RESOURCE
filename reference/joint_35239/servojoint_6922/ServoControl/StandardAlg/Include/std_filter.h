#ifndef __STD_FILTER_H
#define __STD_FILTER_H

//#include "std_servolib.h"
#include "misc_config.h"

#ifdef __cplusplus
extern "C" {
#endif // DEBUG



/*------------------------------[basic filter module]----------------------------------*/
int32_t std_ramp_filter(int32_t u,int32_t z,int32_t dz);
int32_t std_lowpass_filter1(int32_t u,int32_t k,int32_t x);			//zero-hold
int32_t std_highpass_filter1(int32_t u,int32_t k,int32_t *z);		//zero-hold
int32_t std_lowpass_filter2(int32_t u,int32_t k[2],int32_t z[3]);	//zero-hold
int32_t std_notch_filter1(int32_t u,int32_t k[3],int32_t z[3]);     //zero-hold
int32_t std_notch_filter2(int32_t u,int32_t k[3],int32_t z[3]);     //zero-hold
int32_t std_pcmd_filter1(int32_t pcmdin,int32_t kf,int32_t *z);		//rv=z*kf, z=z+pcmdin-rv
int32_t std_pcmd_filter2(int32_t pcmdin,int32_t kf[2],int32_t z[2]);//rv=z[1]*kf1, z[0]=z[0]+pcmdin-rv
int32_t	std_pcmd_nxfil2( int32_t pcmdin, int32_t kf[3], int32_t z[3]);

int32_t std_pcalrampdelta(int32_t tf,int32_t ts,int32_t max);		//ms ns
int32_t std_pcalklpf1gain(int32_t tf,int32_t ts,int32_t sel);
int32_t std_pcalklpf2gain(int32_t hz,int32_t dx,int32_t ts,int32_t kf[2],int32_t sel);//[ZYX] 0xf0:ns.0x00:us
int32_t std_pcalknf2gain(int32_t hz,int32_t qx,int32_t gm,int32_t ts,int32_t kf[3],int32_t sel); //sel:[ZYX] Y=f:ns.Y=0:us //sel X=f kesi X=0 Q

//difference filter
int32_t std_pcalkdiffgain(int32_t hz,int32_t dx,int32_t ts,int32_t kf[3],int32_t sel);//[ZYX] 0xf0:ns.0x00:us
int32_t std_diff_filter2(int32_t u,int32_t k[3],int32_t z[3]);	    //zero-hold
int32_t std_posdiff_filter2(int32_t *pos_ref,int32_t pos_delta,int32_t k[3],int32_t z[3]);//zero-hold u->delta pos

typedef struct slope_filter
{
	int32_t dz_i;		
	int32_t dz_r;	//Qshlx
	
	int32_t out;
	int32_t rem;

	int32_t shlx;	

}slope_filter_t;

int16_t std_slope_init(struct slope_filter *m_slope);
int16_t std_slope_update(uint32_t m_acc,uint32_t m_fre,struct slope_filter *m_slope);
int32_t std_slope_filter(int32_t u,struct slope_filter *m_slope);


//typedef struct ip_filter_param
//{
//	uint8_t shift;

//}ip_filter_param_t;

//typedef struct ip_filter
//{

//	ip_filter_param_t param;

//	int32_t cmdx;
//	int32_t remx;

//}ip_filter_t;

//int32_t ip_filter(ip_filter_t *m_ip,);

typedef struct mafilter
{
    int16_t index;                  // index
    int16_t ksub;                   // subtraction weight gain
    int32_t sumx;                   // sum variable
    int32_t remx;                   // remainder variable
    uint16_t zcntx;                 // finish flag(0:finished)

	int32_t maf_in;					//input
	int32_t maf_out;				//output

}mafilter_t;

int32_t move_average_filter(mafilter_t *m_fil,int32_t *m_in,int32_t *m_buf,int32_t *m_num);

/*---------------------------[basic command filter module]------------------------------*/

typedef enum filter_sel
{
    SHORT_CIRCUIT     = 0X00,
    FIRST_ORDER_LPF   = 0X01,
    SECOND_ORDER_LPF  = 0X02,
	NOTCH_FILTER_1    = 0X03,//one orders
	NOTCH_FILTER_2	  = 0x04,//two orders

    FILTER_SEL_RSVD   = 0X8000,

}filter_sel_t;

typedef struct filter_param
{

    filter_sel_t fil_sel;

    int16_t sel_lpf1;       //0xZYX X:0.1us/ns Y:hz
	int16_t sel_lpf2;		//0xZYX 0xf0:tf ns.0x00:tf us
	int16_t sel_nf;			//[ZYX] Y=F:tf[ns].Y= 0 tf[us] //sel X=F kesi X=0 Q
    
	//first order low pass filter
    int32_t fn1;            // first low pass filter corner frequency | unit[us/0.1Hz]
    //int32_t tf1;          // first low pass filter time constant    | unit[0.1us/ns]
	
	//second order low pass filter
    int32_t fn2;            // second low pass filter corner frequency        | unit[0.1Hz]
    int32_t qx2;            // second low pass filter Attenuation coefficient | unit[0.001]

	//notch filter
	int32_t fn_nch;			// notch filter core frequency | unit[0.1Hz]
	int32_t qx_nch;			// notch filter quality factor | unit[0.001] qx = 1/(2*kesi)
	int32_t gm_nch;			// notch filter depth          | unit [0.001] gm = 10^(M_db/20)

    int32_t kf1;            // first order low pass filter coefficient
    int32_t kf2[2];         // second order low pass filter coefficient
	int32_t knf[3];			// notch filter coefficientcoefficient

}filter_param_t;

typedef struct filter_var
{
    int32_t x1;             // first order low pass filter variable|last output
    int32_t x2[3];          // second order low pass filter variable|last output
	int32_t xnch[3];		// notch filter filter variable|last output

    int32_t in;             //input
    int32_t out;            //output

}filter_var_t;
/*-------------------------[current command filter module]-----------------------------*/

typedef struct trqr_filter_param
{
    int32_t TS;                 //sampling [unit | 0.1us]

    filter_param_t fil_prm[SERVO_TCMD_FILTER_LEVELS];

}trqr_filter_param_t;

typedef struct trqr_filter
{
//parameters-----------------------------------------------------------------------------
    trqr_filter_param_t param;
//variables------------------------------------------------------------------------------
    filter_var_t var[SERVO_TCMD_FILTER_LEVELS];
//functions------------------------------------------------------------------------------
    struct
    {

        int16_t (*fp_trqref_filter_module_init)(struct trqr_filter *m_fil,void *m_spd,int16_t m_axis);
        int16_t (*fp_trqref_filter_var_init)(struct  trqr_filter *m_fil);
        int16_t (*fp_trqref_filter)(struct  trqr_filter *m_fil,int32_t *m_in,int32_t *m_out);

    }func;
    

}trqr_filter_t;


/*-------------------------[velocity command filter module]----------------------------*/

typedef union velr_fil_mask
{
    uint16_t all;
    struct
    {
        
        uint16_t RAMP   : 1;     //use ramp module
        uint16_t FILTER : 1;     //use filter module
        uint16_t RSVD   : 14;     //reserved

    }bit;
    
}velr_fil_mask_t;

typedef struct velr_fil_param
{
    velr_fil_mask_t maskflag;

    int32_t TS;                    //sampling [unit | 0.1us]
    //ramp module
    int32_t ramp_tf;                //ramp time [unit | 1ms]
    int32_t ramp_delta;             //ramp step

    //filter module
    filter_param_t fil_prm[SERVO_VCMD_FILTER_LEVELS];

}velr_fil_param_t;

typedef struct  velr_filter
{
//parameters-----------------------------------------------------------------------------
    velr_fil_param_t param;

//variable-------------------------------------------------------------------------------
    filter_var_t var[SERVO_VCMD_FILTER_LEVELS];
    int32_t ramp_out;

//functions------------------------------------------------------------------------------

    struct
    {
        int16_t (*fp_velref_filter_module_init)(struct  velr_filter *m_fil,const void* m_spd,int16_t m_axis);
        int16_t (*fp_velref_filter_var_init)(struct  velr_filter *m_fil);
        int16_t (*fp_velref_filter)(struct  velr_filter *m_fil,int32_t *m_in,int32_t *m_out);
    }func;
    

}velr_filter_t;

/*-------------------------[position command filter module]----------------------------*/

typedef union posr_fil_mask
{
    uint16_t all;
    struct
    {
        uint16_t IIR  : 1;
        uint16_t FIR  : 1;
        uint16_t RSVD : 14;
    }bit;
    
}posr_fil_mask_t;

typedef struct posr_fil_param
{
    posr_fil_mask_t mask;

    int32_t TS;						//scan time [unit : 0.1us]
    //FIR
    int32_t smooth_time;            //position reference smooth time  [unit :0.1ms]
    int32_t smooth_ulim;            //upper limitation

    int32_t maf_num;                //the number of buffer for smooth     
	//IIR                                        
    filter_param_t iir_prm[SERVO_PCMD_FILTER_LEVELS];       //buffer

}posr_fil_param_t;

typedef struct posr_filter
{
//parameters-----------------------------------------------------------------------------
    posr_fil_param_t param;
//variable-------------------------------------------------------------------------------
    //FIR
    mafilter_t maf_var;
    int32_t maf_buf[SERVO_PCMD_MAF_NUM];
    //IIR
    filter_var_t iir_var[SERVO_PCMD_FILTER_LEVELS];
//functions------------------------------------------------------------------------------
    struct
    {

        int16_t (*fp_posref_filter_module_init)(struct posr_filter *m_fil,void* m_pos,int16_t m_axis);
        int16_t (*fp_posref_filter_var_init)(struct posr_filter *m_fil);
        int16_t (*fp_posref_filter)(struct posr_filter *m_fil , int32_t *m_in,int32_t *m_out);
		int16_t (*fp_posref_smooth)(struct posr_filter *m_fil , int32_t *m_in,int32_t *m_out);

    }func;
    

}posr_filter_t;

int16_t std_filter_param_cal(filter_param_t *m_param,int32_t m_ns);

/*-------------------------[POSITION COMMAND FILTER MODULE]----------------------------*/
int16_t posref_filter_module_init(struct posr_filter *m_fil,void* m_pos,int16_t m_axis);
int16_t posref_filter_var_init(struct posr_filter *m_fil);
int16_t posref_filter(struct posr_filter *m_fil , int32_t *m_in,int32_t *m_out);
int16_t posref_smooth(struct posr_filter *m_fil , int32_t *m_in,int32_t *m_out);

/*-------------------------[VELOCITY COMMAND FILTER MODULE]----------------------------*/
int16_t velref_filter_module_init(struct  velr_filter *m_fil,const void* m_spd,int16_t m_axis);
int16_t velref_filter_var_init(struct  velr_filter *m_fil);
int16_t velref_filter(struct  velr_filter *m_fil,int32_t *m_in,int32_t *m_out);

/*--------------------------[TORQUE COMMAND FILTER MODULE]-----------------------------*/
int16_t trqref_filter_module_init(struct trqr_filter *m_fil,void *m_spd,int16_t m_axis);
int16_t trqref_filter_var_init(struct  trqr_filter *m_fil);
int16_t trqref_filter(struct  trqr_filter *m_fil,int32_t *m_in,int32_t *m_out);


#ifdef __cplusplus
}
#endif // DEBUG


#endif // !__STD_FILTER

