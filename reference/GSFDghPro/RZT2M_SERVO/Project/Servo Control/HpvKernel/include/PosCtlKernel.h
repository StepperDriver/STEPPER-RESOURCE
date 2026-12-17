//////////////////////////////////////////////////////////////////////////////////////////
//	summary				:	Servo system position control Kernel algorithm design		//
//	file				:	PosCtlKernel.h												//
//	Description			:	use for SERVO system Kernel servies							//
//	lib					:	none														//
//																						//
//======================================================================================//
//		programmer:		|	date:		|	Corporation:	|		copyright(C):		//
//--------------------------------------------------------------------------------------//
//		liu.g(1487)		|	2016/03/15	|	googoltech		|		2016 - 2020			//
//--------------------------------------------------------------------------------------//
//////////////////////////////////////////////////////////////////////////////////////////
#ifndef		__POSCTLKERNEL_H__
#define		__POSCTLKERNEL_H__


#define     TQR_FFD_MAF_BUF_NUM     32
//------------------------------------------------------------------------------------
typedef	enum
{
	KP_FST			=	0,
	KP_SEC			=	1,
	REV_POS_KP_SEL	=	0x8000
}tPosKpSel;

typedef struct	pos_ctl_opt_bits
{
    Uint16      KPSW        : 1;                                                            // kp two stages switch condition select | 0/switch by vffd,1/switch by input sw flag
    Uint16      PID         : 1;                                                            // PID control structure select | 0/only proportion control, 1/with differential and integrator control

    Uint16		rsvd        : 14;                                                           // rsvd
}POS_CTL_OPT_BITS;


typedef	union
{
    Uint16					all;
    POS_CTL_OPT_BITS		bit;
}tPosCtlCfgOpt;


//-------------------------------------------------------------------------------------
//						POSITION CONTROL PARAMETER STRUCT
//-------------------------------------------------------------------------------------
typedef		struct	pos_ctl_prm
{
	// position control module parameter define	
    tPosKpSel       kp_sel;                                                                 // kp parameter select
    int16           fn_fst_6;                                                               // position loop gain band width | unit[0.1Hz]
    int16           fn_sec_6;                                                               // the second position loop gain bandwidth | unit[0.1Hz]
    Uint16          ts;                                                                     // velocity loop sample times | unit[us]
	// velocity limit parameter define	
    int16           abs_rat_6;                                                              // max velocity limit rate | unit[Q12]
    int16           pos_rat_6;                                                              // positive limit rate | unit[Q12]
    int16           neg_rat_6;                                                              // negative limit rate | unit[Q12]
	// velocity control kp parameter
    int32           kp_fst;                                                                 // the first position loop proportional coefficient
    int32           kp_sec;                                                                 // the second position loop proportional coefficient

    int32           kp;                                                                     // position loop proportional coefficient
	// actual limit parameter
    int32           po_ulim;                                                                // position control output upper limit
    int32           po_llim;                                                                // position control output lower limit
	// position control parameter smooth switch
    int16           kp_sw_en;                                                               // position control loop kp parameter real time switch enable prm | 0/disable,,1/two segment parameter switch,2/three segment parameter switch, 3/linear three segment parameter switch
    int16           kp_sw_tim;                                                              // position control loop kp parameter switch times | unit/position loop scan times
    int32           kp_sw_spd_ulim;                                                         // position control loop PI parameter switch upper speed limit | 2^24/Nos
    int32           kp_sw_spd_llim;                                                         // position control loop PI parameter switch lower speed limit | 2^24/Nos

    tPosCtlCfgOpt   cfg_opt;                                                                // config option of position control module
    // postion control parameter with differential and integrator portion
    int32           kpd;                                                                    // differential coefficient for position loop | unit[Q15]
    int32           kpi;                                                                    // integrator coefficient for position loop | unit[Q24]
    int32           klpf_dperr;                                                             // low pass filter coefficient for differential portion output | unit[Q24]

    int32           kdperr_to_spd;                                                          // transform coefficient from delta position error to speed

    int64           pi_ulim;                                                                // position control intergral output upper limit
    int64           pi_llim;                                                                // position control intergral output lower limit
    // the three stage position control parameter define
    int16           fn_thd_6;                                                               // the third position loop gain bandwidth | unit[0.1Hz]
    int32           kp_thd;                                                                 // the third position loop proportional coefficient
    int32           kp_sw_dt_spd;                                                           // the deadtime speed for kp switch
}POS_CTL_PRM;

typedef		struct	pos_ctl
{
	// position control module parameter define	
	POS_CTL_PRM		prm;
	// position control module variable define	
    int32			err;                                                                    // position control error
    int32			xwkp;                                                                   // position proportional output
    int32			spdr;                                                                   // velocity reference

    int32			mot_pos;                                                                // current motor position
    int32			mot_pos_lst;                                                            // the last motor position
	int32			dpos;
	// position control loop parameter switch variable define
    int32			kp_deta;                                                                // delta kp value for position control KP switch
    int32			kp_cmd;                                                                 // position control loop KP switch realtime command value

    int64           acc_pos_ref;                                                            // accumulate variable of position reference
    int64           acc_pos_fb;                                                             // accumulate variable of position feedback

    int16           kp_sw_flag;                                                             // switch flag of position control kp parameter | 0/use the first group parameter, 1/use the second group parameter
    //  variable define for differential and integrator control
    int32           dperr;                                                                  // delta position control error
    int32           dpe_spdr;                                                               // delta position error transform to spd reference
    int32           itg_spdr;                                                               // integral speed output

    int32           xwkdp;                                                                  // output state of differential portion
    int64           xwkip;                                                                  // output state of integral portion
	// position control function pointer declare
	int16	(* pfInitPosLoopModule)(struct pos_ctl * m_ctl, \
                    void * m_curr, int16 n_axis);                                           // Initialize the parameter of position control loop

    int16	(* pfInitPosLoopVar)(struct pos_ctl * m_ctl, void * m_curr);                    // Initialize the variable of position control loop
	int16	(* pfPosCloseLoopCtrl)(struct pos_ctl * m_ctl, int32 * pcmd, \
                    int32 * pfbk, int32 * spdr_pre, int32 * spdr);                          // pointer to position loop control function
	int16	(* pfGetDeltaPosFb)(struct pos_ctl * m_ctl, \
                    void * m_curr, int32 * dpfb);                                           // pointer to get current delta position feedback
}POS_CTL;

// function declare

int16	KpiInitPosLoopModule(POS_CTL * m_ctl, void * m_curr, int16 n_axis);                 // initialize position loop module
int16	KpiInitPosLoopVar(POS_CTL * m_ctl, void * m_curr);                                  // initialize position loop variable
int16	KpiPosCloseLoopCtrl(POS_CTL * m_ctl, int32 * pcmd, \
                int32 * pfbk, int32 * spdr_pre, int32 * spdr);                              // position close loop control
int16	KpiGetDeltaPosFb(POS_CTL * m_ctl, void * m_curr, int32 * dpfb);                     // get delta position feedback

//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=

typedef struct	feed_fwd_bits
{
    Uint16		FFV			: 1;                                                            // velocity reference feed-forward mask bit
    Uint16		FFT			: 1;                                                            // torque reference feed-forward mask bit
    Uint16		LPFV		: 1;                                                            // velocity reference feed-forward low pass filter mask bit
    Uint16		LPFT		: 1;                                                            // torque reference feed-forward low pass filter mask bit

    Uint16		VCMD		: 1;                                                            // velocity command source select | 0/from position loop output, 1/from velocity reference input
    Uint16		PVFF        : 1;                                                            // GLINK2 position add velocity feedforward enable bit | 0/only position reference come form glink2, 1/all about position and velocity come form glink2
    Uint16      MAFT        : 1;                                                            // move average filter of torque feedforward mask bit
    Uint16      FFJ         : 1;                                                            // jerk feedforward enable bit | 1/enable, 0/disable
    Uint16      LPFJ        : 1;                                                            // jerk low pass filter enable bit | 1/enable, 0/disable

    Uint16		rsvd		: 7;                                                            // rsvd
}FEED_FWD_BITS;

typedef	union
{
	Uint16					all;
	FEED_FWD_BITS			bit; 
}tFeedFwdFlag;



//-------------------------------------------------------------------------------------
//						FEED-FORWARD PARAMETER STRUCT
//-------------------------------------------------------------------------------------
typedef		struct	feed_fwd_prm
{
	// feed-forward module parameter define	
	tFeedFwdFlag			mask_flag;
    int16					kgv_6;                                                          // velocity feed-forward gain coefficient | unit[Q12]
    int16					kga_6;                                                          // accelerate feed-forward gain coefficient | unit[Q12]

    int16					un_sel;                                                         // input select(0x0ZYX) | [X:tf/fn select，Y：us/ns select,Z:Qx/Dx select]
    int32					ts;                                                             // filter sample time | unit us/ns

    int32					tfa;                                                            // time constant for acceleration feed-forward | unit[us/ns]
    int32					tfv;                                                            // time constant for velocity feed-forward | unit[us/ns]
    int32                   tfj;                                                            // time constant for jerk feed-forward | unit[us/ns]

    int32					kfa;                                                            // accelerate feed-forward low pass filter coefficient
    int32					kfv;                                                            // velocity feed-forward low pass filter coefficient
    int32                   kfj;                                                            // jerk feed-forward low pass filter coefficient

    int32					kdp_to_spd;                                                     // transform coefficient from delta position to speed
    int32					kdv_to_tqr;                                                     // transform coefficient from delta velocity to torque
    int32                   kdtq_to_jerk;                                                   // transform coefficient from delta torque to jerk

    int16                   maf_num;                                                        // move average filter times
}FEED_FWD_PRM;


typedef		struct	feed_fwd
{
	// feed-forward control module parameter define	
	FEED_FWD_PRM			prm;
	// feed-forward control module variable define
	int32					spdr;
	int32					spdr_lst;
	int32					tqr;

    int32                   acc_tqr;
    int32                   tqr_buf[TQR_FFD_MAF_BUF_NUM];
    int16                   maf_cnt;

    int32                   tqr_lst;
    int32                   tq_jerk;
	// position control function pointer declare
	int16	(* pfInitFeedFwdModule)(struct feed_fwd * m_ffd, \
                    void * m_curr, void * m_sev, int16 n_axis);                             // Initialize the parameter of feed-forward control
    int16	(* pfInitFeedFwdVar)(struct feed_fwd * m_ffd, void * m_sev);                    // Initialize the variable of feed-forward control
	int16	(* pfVelTqrFeedFwd)(struct feed_fwd * m_ffd, int32 * pcmd, \
                    int32 * vcmd, int32 * spdr_pre, int32 * tqr_pre);                       // velocity & torque reference feed-forward
}FEED_FWD;

// function declare

int16	KpiInitFeedFwdModule(FEED_FWD * m_ffd, \
                            void * m_curr, void * m_sev, int16 n_axis);                     //  Initialize the parameter of feed-forward control
int16	KpiInitFeedFwdVar(FEED_FWD * m_ffd, void * m_sev);                                  //  Initialize the variable of feed-forward control
int16	KpiVelTqrFeedFwd(FEED_FWD * m_ffd, int32 * pcmd, int32 * vcmd, \
                            int32 * spdr_pre, int32 * tqr_pre);                             //  velocity & torque reference feed-forward




//-------------------------------------------------------------------------------------
//						ELECTRONIC GEARING PARAMETER STRUCT
//-------------------------------------------------------------------------------------
// electronic gear select
typedef	enum
{
	ELE_GEAR_ONE		=	0,
	ELE_GEAR_TWO		=	1,
	ELE_GEAR_THREE		=	2,
	RES_GEAR_SS			=	0x8000
}tEleGearSel;

// electronic gear mask bits
typedef struct	ele_gear_bits
{
    Uint16		GEAR			: 1;                                                        // electronic gear mask bit
    Uint16		ERCA			: 1;                                                        // position error calculate in reference side
    Uint16		ERCX			: 1;                                                        // position error calculate in feedback side
    Uint16		FB_DIR			: 1;                                                        // position feedback direction bit

    Uint16		rsvd			: 12;                                                       //
}ELE_GEAR_BITS;

typedef	union
{
	Uint16					all;
	ELE_GEAR_BITS			bit; 
}tEleGearFlag;

// electronic gear parameter define	
typedef		struct	ele_gear_prm
{
// controller position reference to servo driver
    tEleGearSel		sel;                                                                    // electronic gear select
    tEleGearFlag	mask_flag;                                                              // mask flag in electronic parameter

    int32			anu[3];                                                                 // electronic gear numerator value in alternative

    int32			a;                                                                      // electronic gear A
    int32			b;                                                                      // electronic gear B
    int32			k1;                                                                     // Electronic gear gain: b/a top bit
    int32			k2;                                                                     // Electronic gear gain: b/a low bit
    int32			g1;                                                                     // Electronic gear gain: a/b top bit
    int32			g2;                                                                     // Electronic gear gain: a/b low bit
// servo driver encoder feedback to controller
    int32			c;                                                                      // electronic gear C
    int32			d;                                                                      // electronic gear D
    int32			f1;                                                                     // Electronic gear gain: c/d top bit
    int32			f2;                                                                     // Electronic gear gain: c/d low bit
}ELE_GEAR_PRM;



typedef		struct	ele_gear
{
// electronic gear module parameter define	
    ELE_GEAR_PRM			prm;                                                            // electronic gear parameter object
// electronic gear module variable define
    int32	pcmda;                                                                          // delta position command in source side
    int32	pcmdb;                                                                          // delta position command in second side
	
    int32	pcmd_rem;                                                                       // Position command remainder about electronic gear
    int32	pls_rem;                                                                        // Inverse transform remainder about electronic gear
    int32	pfbk_rem;                                                                       // position error calculate remainder in reference side

    int64	pera;                                                                           // position error in port A | reference side
    int32	perb;                                                                           // position error in port B | feedback side
// electronic gear module for position feedback
    int32	pfbc;                                                                           // delta position feedback in source side
    int32	pfbd;                                                                           // delta position feedback in second side
	int32	pfb_rem;
// function pointer declare
    int16	(* pfInitElecGearModule)(struct	ele_gear * m_gear, int16 n_axis);               // initialize electronic gear module
    int16	(* pfInitElecGearVar)(struct ele_gear * m_gear);                                // initialize electronic gear variable
	int16	(* pfPcmdElecGear)(struct ele_gear * m_gear, \
                                int32 * pcmda, int32 * pcmdb);                              // electronic gear calculate
	int16	(* pfElecGearRvscnv)(struct ele_gear * m_gear, \
                                int32 * inpls, int32 * outgr);                              // inverse electronic gear calculate
	int16	(* pfPerrCala)(struct ele_gear * m_gear, \
                                int32 *pcmda, int32 *pfbka);                                // position error calculate in reference side
	int16	(* pfPerrCalx)(struct ele_gear * m_gear, \
                                int32 *pcmdx, int32 *pfbkx);                                // position error calculate in feedback side
	int16	(* pfPfbElecGear)(struct ele_gear * m_gear, \
                                int32 * pfbc, int32 * pfbd);                                // position feedback electronic gear calculate
}ELE_GEAR;

// function declare
int16	KpiInitElecGearModule(ELE_GEAR * m_gear, int16 n_axis);                             // initialize electronic gear module
int16	KpiInitElecGearVar(ELE_GEAR * m_gear);                                              // initialize electronic gear variable
int16	KpiPcmdElecGear(ELE_GEAR * m_gear, int32 * pcmda, int32 * pcmdb);                   // electronic gear calculate
int16	KpiElecGearRvscnv(ELE_GEAR * m_gear, int32 * inpls, int32 * outgr);                 // inverse electronic gear calculate
int16	KpiPerrCala(ELE_GEAR * m_gear, int32 *pcmda, int32 *pfbka);                         // position error calculate in reference side
int16	KpiPerrCalx(ELE_GEAR * m_gear, int32 *pcmdx, int32 *pfbkx);                         // position error calculate in feedback side
int16	KpiPfbElecGear(ELE_GEAR * m_gear, int32 * pfbc, int32 * pfbd);                      // position feedback electronic gear calculate



#endif

///////////////////////////////////////////// no more ////////////////////////////////////////////
