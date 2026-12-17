//////////////////////////////////////////////////////////////////////////////////////////
//	summary				:	Servo system position command generate algorithm			//
//	file				:	PcmdMaker.h													//
//	Description			:	use for servo system position command generate				//
//	lib					:	none														//
//																						//
//======================================================================================//
//		programmer:		|	date:		|	Corporation:	|		copyright(C):		//
//--------------------------------------------------------------------------------------//
//		liu.g(1487)		|	2016/03/15	|	googoltech		|		2016 - 2020			//
//--------------------------------------------------------------------------------------//
//////////////////////////////////////////////////////////////////////////////////////////

#ifndef		__PCMDMAKER_H__
#define		__PCMDMAKER_H__


#define       PT_BUFFER_MAX_LTH         256

//-------------------------------------------------------------------------------------
//                             MASK FLAG OF POSITON MAKER MODULE
//-------------------------------------------------------------------------------------
typedef struct	pmk_mask_bits
{
    Uint16		R24P4    : 1;                                                           // rotation resolution/24bit | pshlx/4bit
    Uint16		rsvd     : 15;                                                          // rsvd
}PMK_MASK_BITS;


typedef	union
{
    Uint16					all;
    PMK_MASK_BITS			bit;
}tPmkMaskFlag;


//-------------------------------------------------------------------------------------
//						POSITION COMMAND PARAMETER STRUCT
//-------------------------------------------------------------------------------------
typedef		struct	pcmd_maker_prm
{
    Uint16          pshlx;																// position command multiplying power
    int32           rot_res;															// rotation resolution | unit[pulse number/circle]
    int32           ts;																	// position command maker sample times | unit[us]
    int32           insel;																// input select(0xYX) | [X:no use，Y：us/ns select]
	
    int32           accrate;															// acceleration of position command maker | unit[10000pulse/s/s]
    int32           decrate;															// deceleration of position command maker | unit[10000pulse/s/s]
    int32           osvpm;																// maximum velocity limit(in Nos) | unit [pulses/scan]
    int32           maxspd;																// maximum velocity set | unit[2^24/Nos]

    int32           maxvp;																// actual maximum velocity limit (position command maker) | unit[pulses/scan]
    int32           vpacc;																// position command acceleration | unit[pulses/scan/scan]
    int32           vpdec;																// position command deceleration | unit[pulses/scan/scan]

    int32           vpamx;																// quotient (vpacc/vpdec)
    int32           vparx;																// remainder (vpacc%vpdec)
    int32           vpapx;																// the amount of pulp in Acceleration deceleration stop	| unit[pulse]

    tPmkMaskFlag    mask_flag;                                                          // mask flag of postion
    Uint16          pshlx_real;                                                         // the real left shift bits
}PCMD_MAKER_PRM;


//-------------------------------------------------------------------------------------
//						POSITION COMMAND VARIABLE STRUCT
//-------------------------------------------------------------------------------------
typedef		struct	pcmd_maker_var
{
	int16		endf;																// position command maker end flag | 1/true,0/false
	int32		vpx;																// velocity of position command | unit[pulses/scan] 
	int32		vpxrem;																// remainder velocity in position command | unit[pulses/scan]
	int32		avp;																// absolute value velocity of position command | unit[pulses/scan]
	int32		n;																	// quotient (avp/vpdec)
	int32		rem;																// remainder (avp/vpdec)
	int64		pcmd_out;															// position command output | unit[pulses]
	int64		pcmd_err;															// position command maker position error
}PCMD_MAKER_VAR;


//-------------------------------------------------------------------------------------
//							POSITION COMMAND MAKER
//-------------------------------------------------------------------------------------
typedef		struct	pcmd_maker
{
// parameter define
	PCMD_MAKER_PRM		prm;
// variable define
	PCMD_MAKER_VAR		var;
// function pointer define
	int16	(* pfInitPcmdMakerModule)(struct pcmd_maker * m_make, \
							void * m_curr, int16 n_axis);							// Initialize position command maker module
	int16	(* pfInitPcmdMakerVar)(struct pcmd_maker * m_make, int64 pcmd_set);		// Initialize the variable of position command maker
	int16	(* pfCalaPcmdMakerPrm)(struct pcmd_maker * m_make, int32 max_spd, \
							int32 accrate, int32 decrate);							// parameter calculate of position command maker
	int16	(* pfPcmdMaker)(struct pcmd_maker * m_make, \
							int64 pcmd_in, int32 * dpcmd);							// do position command maker
}PCMD_MAKER;



// position command maker function declare
int16	KpiInitPcmdMakerModule(PCMD_MAKER * m_make, void * m_curr, int16 n_axis);	// initialize position command maker module
int16	KpiInitPcmdMakerVar(PCMD_MAKER * m_make, int64 pcmd_set);					// Initialize the variable of position command maker
int16	KpiCalaPcmdMakerPrm(PCMD_MAKER * m_make, int32 max_spd, \
							int32 accrate, int32 decrate);							// 	parameter calculate of position command maker
int16	KpiPcmdMaker(PCMD_MAKER * m_make, int64 pcmd_in, int32 * dpcmd);			//  do position command maker






//-------------------------------------------------------------------------------------
//						POSITION TIME PROFILE MODULE STRUCT
//-------------------------------------------------------------------------------------

// pt buffer mode define
typedef	enum
{
    REAL_TIME_BUF_PT 			=	0,
    ROUND_LOOP_BUF_PT 			=	1,
    REV_BUF_PTL                 =	0x8000
}tPtBufMode;


// pt function flag
typedef struct	pt_func_bits
{
    Uint16		EN			: 1;                                                    // pt function enable bit
    Uint16		SYNC		: 1;                                                    // pt synchronous enable bit
    Uint16      AORC        : 1;                                                    // accelerate or uniform speed state | 0/accelerate state, 1/uniform speed state
    Uint16      EMPTY       : 1;                                                    // pt buffer was empty | 0/not empty 1/was empty

    Uint16      POVMD       : 1;                                                    // change servo pov mode flag | 0/do not change ,1/change pov mode to current control
    Uint16		rsvd		: 11;                                                   // rsvd
}PT_FUNC_BITS;

typedef	union
{
    Uint16					all;
    PT_FUNC_BITS			bit;
}tPtFuncFlag;


//-------------------------------------------------------------------------------------
//						POSITION TIME PARAMETER DEFINE
//-------------------------------------------------------------------------------------
typedef		struct	pt_buf_str
{
    int32          pos;                                                             // postion in buffer | unit[2^24/rev]
    int32          tim;                                                             // time | unit[ms]
}PT_buffer_STR;




//-------------------------------------------------------------------------------------
//						POSITION TIME PARAMETER DEFINE
//-------------------------------------------------------------------------------------
typedef		struct	pt_interp_prm
{
    tPtBufMode          mode;                                                       // pt work mode
    Uint16              efect_num;                                                  // effective number
// position time buffer effective numbers
    Uint16              interp_ms_tim;                                              // interpolate sample time | 1ms/[position scan period]
    Uint16              stop_tim;                                                   // stop time | unit[ms]

    int32               round_tim;                                                  // round loop time
    int32               cspd_thd;                                                   // const speed threshold value | unit[pulse/ms]
}PT_INTERP_PRM;



typedef		struct	pt_interp
{
// pt interpolate module parameter define
    PT_INTERP_PRM			prm;
// pt interpolate module variable define
    tPtFuncFlag             flag;                                                   // pt function flag

    int16                   wt_inx;                                                 // write index
    int16                   rd_inx;                                                 // read index
    int16                   read_pt_flag;                                           // read pt data flag | 0/disable, 1/enable
    int32                   res_count;                                              // residue count variable

    PT_buffer_STR           buffer[PT_BUFFER_MAX_LTH];
//-------------------------------------------------------------------------------------
    int32                   interp_tim;                                             // interpolate time in every PT period
    int32                   interp_cnt;                                             // interpolate count variable

    int32                   pos;                                                    // position command in current PT buffer value | unit[pulse]
    int32                   tim;                                                    // current time count variable

    int32                   ddpos;                                                  // accelerate postion | [Q16]
    int32                   avg_dpos;                                               // average velocity | [Q8]
    int32                   avg_dpos_lst;                                           // the last average velocity | [Q8]

    int32                   pos_remd;                                               // position remainder | unit[pulse][Q0]
    int32					dpcmd;                                                  // delta position command | unit[pulse][Q8]

    int64                   dpcmd_acc;                                               // accelerate dpcmd
// pt interpolate function pointer declare
    int16	(* pfPtInterpolatedModule)(struct pt_interp * m_pt, int16 n_axis);      // Initialize the parameter of feed-forward control
}PT_INTERP;




// position time buffer interpolate function declare
int16	KpiInitPtInterpolatedModule(PT_INTERP * m_pt, int16 n_axis);              	// initialize position command maker module
int16	KpiInitPtInterpolatedVar(PT_INTERP * m_pt, int16 n_axis);                                 // Initialize the variable of position command maker
int16	KpiPtInterpolated(PT_INTERP * m_pt, int32 * dpcmd, int16 n_axis);                         //  do position command maker



#endif



////////////////////////////////////////////// no more ///////////////////////////////////////////
