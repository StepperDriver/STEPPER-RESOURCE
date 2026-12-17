//////////////////////////////////////////////////////////////////////////////////////////
//	summary				:	Servo system permanent magnet synchronous motor flux		//
//							position adjust												//
//	file				:	PmsmFluxPosAdj.h											//
//	Description			:	use for SERVO system flux position adjust					//
//	lib					:	none														//
//	    I wish I was your derivative so I could lie tangent to your curves				//
//======================================================================================//
//		programmer:		|	date:		|	Corporation:	|		copyright(C):		//
//--------------------------------------------------------------------------------------//
//		liu.g(1487)		|	2014/08/26	|	googoltech		|		2015 - 2020			//
//--------------------------------------------------------------------------------------//
//////////////////////////////////////////////////////////////////////////////////////////

#ifndef		__FLUXPOSADJ_H__
#define		__FLUXPOSADJ_H__


#define     HFI_CURR_BUF_NUM            16
#define     HFI_CUR_RMP_NUM             11


#define     HFI_CURR_HALF_PERIOD_NUM        (HFI_CURR_BUF_NUM)
#define     HFI_CURR_PERIOD_NUM             (HFI_CURR_BUF_NUM * 2)


//-------------------------------------------------------------------------------------
//					   		encoder  module mask option
//-------------------------------------------------------------------------------------
typedef struct	mfpa_mask_bits
{
    Uint16		POBA        : 1;                                                    // power output phase break mask flag bit
    Uint16      HMDRSEL     : 1;                                                    // home initialization direction select | 0/by home dir, 1/by posr_dir
    Uint16      CREFDIR     : 1;                                                    // current reference direction for hall position offset search | 0/positive direction, 1/negative direction
    Uint16      HMTMOUT     : 1;                                                    // home time out enable bit | 1/enable, 0/disable

    Uint16      PAJTIMEX    : 1;                                                    // postion adjust time extend enable bit | 1/enable, 0/disable
    Uint16      CLOFPEMOD   : 1;                                                    // closed loop flux position estimate mode | 0/mode one, 1/mode two

    Uint16      HMOFSTDIR   : 1;                                                    // home direction select bit | 1/by posr dir, 0/by user
    Uint16		rsvd        : 9;                                                    // rsvd
}MFPA_MASK_BITS;

typedef union
{
    Uint16			all;
    MFPA_MASK_BITS	bit;
}tMfpaMaskFlag;

//-------------------------------------------------------------------------------------
//					   	      HALL OFFSET SEARCH STATE DEFINE
//-------------------------------------------------------------------------------------

typedef	enum
{
    ROT_100_PROB_HOES               =   0,                                          // 100 state
    ROT_110_PROB_HOES               =	1,											// 110 state
    ROT_010_PROB_HOES               =	2,                                          // 010 state
    ROT_011_PROB_HOES               =   3,                                          // 011 state
    ROT_001_PROB_HOES               =   4,                                          // 001 state
    ROT_101_PROB_HOES               =   5,                                          // 101 state
    ROT_JUDG_PROB_HOES              =   6,                                          // judge state
    ROT_END_PROB_HOES               =   7,                                          // finish state
    REV_ROT_PROB_HOES               =	0x8000
}tHallRotState;

//-------------------------------------------------------------------------------------
//					   	      HOME STATE DEFINE
//-------------------------------------------------------------------------------------
typedef	enum
{
    READY_TO_SEARCH_HOME            =   0,                                          // ready to move mode
    SEARCH_SW_HOME                  =	1,											// search switch state
    SEARCH_INDEX_HOME               =	2,                                          // search index state
    SEARCH_FINISH_HOME              =   3,                                          // search finished state
    SEARCH_HOME_POS_EDGE            =   4,                                          // search home posedge
    SEARCH_HOME_NEG_EDGE            =   5,                                          // search home negedge
    REV_SEARCH_HOME                 =	0x8000
}tHomeSchState;

//-------------------------------------------------------------------------------------
//					   	      hall  table define
//-------------------------------------------------------------------------------------
typedef struct	mfpa_hall_tbl_bits
{
    Uint32		ABC_100	: 3;                                                        // UA UB UC |100 
	Uint32		ABC_110	: 3;														// UA UB UC |110 
	Uint32		ABC_010 : 3;														// UA UB UC |010						
	Uint32		ABC_011 : 3;														// UA UB UC |011		
	Uint32		ABC_001 : 3;														// UA UB UC |001
	Uint32		ABC_101 : 3;														// UA UB UC |101
    Uint32		rsvd	: 14;                                                       // rsvd
}MFPA_HALL_TBL_BITS;

typedef union
{
    Uint32				all;
    MFPA_HALL_TBL_BITS	bit;
}tMfpaHallTblCfg;



//-------------------------------------------------------------------------------------
//							  MOTOR FLUX POSITION ADJUST
//-------------------------------------------------------------------------------------
typedef		struct	flux_adj_prm
{
// parameter define for motor flux position adjust
    Uint16          pos_adj_tims;                                                   // position offset adjust step times (default value == 8000)

    Uint16          pobk_mes_times;                                                 // power output phase break measure unit times (default value  == 8)
    Uint16          pobk_mes_lim;                                                   // current limit for power output phase break measure (default value  == 300)
    Uint16          pobk_ud_ulim;                                                   // power output phase break measure ud upper limit (default value  == 3000)
    Uint16          pobk_delay_tim;                                                 // power output phase break measure delay times (default value  == 4000)
    Uint16          pobk_lim_divs;                                                  // times of phase max current div current limit (default value  == 10)

    int16           pos_adj_mod;                                                    // position offset adjust method select | 0/complex method, 1/simple method,
                                                                                    // 2/high frequency injection, 3/bst search, 4/rotate damping, 5/ hall search
                                                                                    // 6/closed flux position estimate
// parameter for high frequency injection flux adjust
    tMfpaMaskFlag   mask_flag;                                                      // mask flag
    int16           curr_cmd;                                                       // high frequency inject current command | unit[15000/Imax]
    int16           rot_tim;                                                        // stator current rotate times | 2^N
    int32           kephi_to_pos;                                                   // convert coefficient form electric theta to encoder position | unit[Q15]
// parameter define for zero position capture
    int32           cap_vel_cmd;                                                    // velocity command for zero position capture | unit[2^24/Nos]
// parameter define for high frequency injection flux adjust
    int16           hfi_meas_tim_ulim;                                              // timer upper limit fo position ofst measuare | unit[hfi measuare period]
    int16           ephi_error_lim;                                                 // ephi measuare eooro limit
// servo system homing parameter define
    int16           home_type;                                                      // home type
    int16           home_sw_sch_vel_cmd;                                            // motor velocity command of home switch search | unit[2^14/Nos]
    int16           home_index_sch_vel_cmd;                                         // motor velocity command of index search  | unit[2^14/Nos]
    int16           home_start_dir;                                                 // start velocity direction for homing | 0/position, 1/negative

    int16           home_delay_tim;                                                 // home delay time | unit[scan of velocity loop]
    int32           home_pos_offset;                                                // home position offset plus home position
// parameter define for hall search
    tMfpaHallTblCfg hall_tbl_cfg;                                                   // table for hall config
    Uint32			hall_sch_tim;                                                   // delay times parameter for hall search

    int16           dphie_acc_lim;                                                  // acceleration limit of delta phie | Q12
    int16           dphie_vel_lim;                                                  // velocity limit of delta phie | Q12
    Uint16          hall_ephi_ofst;                                                 // hall ephi offset adjust
    tHallRotState   hall_rot_state_init;                                            // hall init rot state
// parameter define for home in torque saturated limit
    int16           tqr_abs_rat_init;                                               // real value of torque upper limit rate | unit[Q12]
    int16           tqr_abs_rat;                                                    // positive limit rate | unit[Q12]
    int16           stall_jdg_tim;                                                  // stop judge times | unit[ms]
    int32           force_stall_vel_ulim;                                           // the velocity limit for judge stopped | Nos[2^14]

    int32           home_fail_out_tim;                                              // home fail delay times | unit[scan/vctl]
    int32           pos_adj_tims_ex;                                                // the extend position offset adjust step times | unit[scan(cctl)]
// parameter define for closed loop flux position adjust
    int16           kpf;                                                            // proportional parameter declare for flux closed loop adjust | unit[Q0]
    int16           kif;                                                            // integral parameter declare for flux closed loop adjust | unit[Q15]
    int16           kdf;                                                            // differential parameter delcare for flux closed loop adjust | unit[Q5]

    int16           do_fp_lim;                                                      // differential output limit for flux position estimate
    int16           po_fp_lim;                                                      // proportional output limit for flux position estimate
    int32           io_fp_lim;                                                      // integral output limit for flux position estimate

    int16           dfpe_lim;                                                       // delta flux position limit
    int16           fp_err_lim;                                                     // flux position estimate error limit
    int16           klpf_dfpe;                                                      // low pass filter coefficient for differential flux position estimate | unit[Q15]
    int16           fpstop_spd_lim;                                                 // speed limit for stop judgment | unit[16384/Nos]
    int16           fpest_delay_tim;                                                // flux position estimate delay time | unit[TS]
// home offset
    int32           home_pos_offset_init;                                           // initialization parameter of home offset
// the end of parameter define
}FLUX_ADJ_PRM;

typedef		struct	flux_adj
{
// parameter define for motor flux position adjust
	FLUX_ADJ_PRM	prm;
// variable define for motor flux position adjust
    int16           curr_ref;														// position offset adjust reference
    Uint16          pos_adj_flag;													// motor initialize position adjust flag

    Uint32          pos_dp;															// d axis positive direction position
    Uint32          pos_dn;															// d axis negative direction position
    Uint32          pos_qp;															// q axis positive direction position
    Uint32          pos_qn;															// q axis negative direction position
    int32           pos_adj_cnt;													// count value in pos offset module
//-------------------------------------------------------------------------------------------------------
    Uint16          pobk_mes_flag;													// power output phase break measure flag
    Uint16          pobk_hold_flag;													// power output phase break hold flag
    Uint16          pobk_mes_cnt;													// power output phase break measure count
    Uint16          pobk_mes_ud;													// ud output for power output phase break measure

    int16           ib_pha_out;														// ib pobk measure value
    int16           ic_pha_out;														// ic pobk measure value
// variable for high frequency injection flux adjust
    int16           curr_rmp_step;                                                  // high frequency inject current ramp delta value | unit[15000/Imax]
    int16           rot_ephi_step;                                                  // stator current rotate delta angle | [65536/360deg]
    Uint16          ephi_ofst;                                                      // electric theta ofset

    int16           hfi_curr_ref[HFI_CURR_BUF_NUM];                                 // high frequency inject buffer
    int16           rot_pos_cnt;                                                    // rotate position count
    int16           hfi_inx_cnt;                                                    // high frequency inject index count

    Uint16          rot_ephi;                                                       // current rotate ephi
    Uint16          max_pos_ephi;                                                   // ephi value in maximum accumulate position value
    Uint16          min_pos_ephi;                                                   // ephi value in minimum accumulate position value
    int32           max_pos_sum;                                                    // maximum accumulate position in high frequency inject process
    int32           min_pos_sum;                                                    // minimum accumulate position in high frequency inject process
    int32           acc_pos;                                                        // accumulative position
// variable for zero position capture
    int16           zpcap_finish_flag;                                              // encoder capture finish flag | 1/finished,0/no finish
    int32           vel_cmd_out;                                                    // capture vcmd output
// extern variable define for high frequency injection flux adjust
    int32           acc_pos_perd;                                                   // the accumulate position in one period
    int32           pos_in_init;                                                    // the initialize position befor high frequency injection flux adjust
    int32           curr_drift_pos;                                                 // real-time position change between initialize position
    int16           hfi_meas_cnt;                                                   // measuare count times for high frequency injection method

    Uint16          ephi_rt;                                                        // real time ephi
    Uint16          ephi_lst;                                                       // the last ephi
    Uint16          ephi_sec;                                                       // the second ephi
    Uint16          ephi_avg;                                                       // average value of ephi
    int16           hfi_adj_flag;                                                   // high frequency injection pos adjust flag | 0/FALSE,1/TRUE
// home variable define
    tHomeSchState   home_state;                                                     // homing state
    int16           home_finish_flag;                                               // home finish flag
    int16           home_fail_flag;                                                 // home fail flag | 0/default, 1/home fail
    int16           home_search_cnt;                                                // home search count variable

    int16           neg_lim_sw_io_sts;                                              // negative limit switch IO status | 0/OFF,1/ON
    int16           pos_lim_sw_io_sts;                                              // positive limit switch IO status | 0/OFF,1/ON
    int16           home_sw_io_sts;                                                 // home switch IO status
    int16           neg_lim_sw_io_sts_lst;                                          // negative limit switch IO status | 0/OFF,1/ON
    int16           pos_lim_sw_io_sts_lst;                                          // positive limit switch IO status | 0/OFF,1/ON
    int16           home_sw_io_sts_lst;                                             // home switch IO status

    int64           home_pos;                                                       // current home position value
    int32           home_sw_vel_cmd_in;                                             // home switch velocity command input
    int32           home_inx_vel_cmd_in;                                            // home index velocity command input
// current reference tmp variable
    int16           idr_out;                                                        // d axis current reference output
    int16           iqr_out;                                                        // q axis current reference output
// variable define for hall search
    int16           dphie_vel;                                                      // current phie velocity
    int32           acc_phie;                                                       // accumulate phie for hall search

    int64           home_pos_slave;                                                 // gantry slave home position feedback
    tHallRotState   hall_rot_state_rt;                                              // the real rotate state for hall search
//  stall homing variable define
    int16           stall_flag;                                                     //
    int32           home_fail_cnt;                                                  // home fail count variable
// variable define for flux position estimate
    int16           dfpe;                                                           // delta flux position error
    int16           fperr;                                                          // flux position error

    int32           dfpe_o;                                                         // differential flux position loop output
    int32           pfpe_o;                                                         // proportional flux position loop output
    int32           ifpe_o;                                                         // integral flux position loop output
//-------------------------------------------------------------------------------------------------------
    int32           faj_quaty;                                                      // motor flux adjust quality | unit[0.1deg]
//-------------------------------------------------------------------------------------------------------
//  motor flux position adjust function pointer declare
    int16	(* pfInitFluxPosAdjModule)(struct flux_adj * m_fpj, \
                                       void * v_obj, int16 n_axis);                 // pointer to motor flux position adjust module
    int16	(* pfInitFluxPosAdjVar)(struct flux_adj * m_fpj, void * v_obj);         // pointer to motor flux position adjust variable
	int16	(* pfMotorFluxPosAdj)(struct flux_adj * m_fpj, \
                                    int16 * m_ref, void * v_obj);                   // pointer to motor flux position adjust function
}FLUX_ADJ;


//-------------------------------------------------------------------------------------
//			   SERVO SYSTEM MOTOR FLUX ADJUST FUNCTION INTERFACE DECLARE
//-------------------------------------------------------------------------------------	
int16	KpiInitFluxPosAdjModule(FLUX_ADJ * m_fpj, void * v_obj, int16 n_axis);      // initialize motor flux position adjust module
int16	KpiInitFluxPosAdjVar(FLUX_ADJ * m_fpj, void * v_obj);                       // initialize motor flux position adjust variable
int16	KpiMotorFluxPosAdj(FLUX_ADJ * m_fpj, int16 * m_ref, void * v_obj);          // motor flux position adjust function

// Zero position capture function declare
int16	KpiInitMechZeroPosCapVar(FLUX_ADJ * m_fpj);
int16   KpiMechZeroPosCap(FLUX_ADJ * m_fpj, void * m_sev);                          // mechanic zero position capture

// function declare for find home
int16   KpiSearchMechHome(FLUX_ADJ * m_fpj, void * m_sev, int32 * m_vcmd);          // search mechanic home
int16   KpiInitMechHomeSeachVar(FLUX_ADJ * m_fpj);                                  // mechanic home search variable initializaion
int16   KpiInitMechHomeTqrLimit(FLUX_ADJ * m_fpj, void * m_sev);                    // torque limit initialization for homeing

#endif

///////////////////////////////////////////// no more ///////////////////////////////////////////
