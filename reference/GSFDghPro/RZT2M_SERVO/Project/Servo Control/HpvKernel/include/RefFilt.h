///////////////////////////////////////////////////////////////////////////////////
//	TITLE:			position & velocity & torque reference filter design		 //
//					in servo system												 //
//	file:			RefFilt.h													 //
//	Description:	reference filter module design								 //
//	lib:															             //
//																				 //
//===============================================================================//
//		Author:		|	date:		|	Corporation:	|	copyright(C):		 //
//-------------------------------------------------------------------------------//
//		liu.g		|	2016/02/21	|	googoltech		|	2016 - 2020			 //
//-------------------------------------------------------------------------------//
///////////////////////////////////////////////////////////////////////////////////
#ifndef		__REFFILT_H__
#define		__REFFILT_H__

#define		TQR_FIT_LEVELS				6											// total torque reference filter series
//-------------------------------------------------------------------------------------------------------------
#define		VELR_FIT_LEVELS				2											// total velocity reference filter series
//-------------------------------------------------------------------------------------------------------------
#define		PCMD_FIT_LEVELS				3											// total position command filter series
#define		PCMD_BUF_NUM				1024										// position command move average filter number
//-------------------------------------------------------------------------------------------------------------

typedef	enum
{
	SHORT_CIRCUIT		=	0,
	ONE_ORDER_LPF		=	1,
	TWO_ORDER_LPF		=	2,
	NOTCH_FIT			=	3,
	NOTCH_FIT_AD		=	4,
	REV_FIT_SEL			=	0x8000
}tFitSel;

typedef		struct	fit_prm
{	
	tFitSel		fit_sel;															// filter select

	int32		fn1;																// first low pass filter corner frequency | unit[0.1Hz]
	int32		tf1;																// first low pass filter time constant | unit[us/ns]

	int32		fn2;																// second low pass filter corner frequency | unit[0.1Hz]
	int32		qx2;																// second low pass filter Attenuation coefficient | unit[0.001]
	
	int32		fn_nch;																// notch filter core frequency | unit[0.1Hz]
	int32		qx_nch;																// notch filter Attenuation coefficient | unit[0.001]
	int32		kn_nch;																// notch filter depth | unit [0.001]

	int32		kf1;																// first order low pass filter coefficient
	int32		kf2[2];																// second order low pass filter coefficient					
	int32		kfn[3];																// notch filter coefficient			
	int32		kfn_ad[3];															// coefficient for advanced notch filter method
}FIT_PRM;

typedef		struct	fit_var
{	
	int32		x1;																	// first order low pass filter variable
	int32		x2[3];																// second order low pass filter variable					
	int32		xnch[3];															// notch filter variable
	int32		in;																	// input of current filter 
	int32		out;																// output of current filter
}FIT_VAR;

//---------------------------------------------------------------------------------------------------------
typedef		struct	tqr_fit_prm
{	
	int16		un_sel;																// input select(0x0ZYX) | [X:tf/fn select，Y：us/ns select,Z:Qx/Dx select]	
	int32		ts;																	// filter sample time | unit us/ns
	FIT_PRM		prmf[TQR_FIT_LEVELS];												// filter parameter array
}TQR_FIT_PRM;


typedef		struct	tqr_fit
{	
// parameter define
	TQR_FIT_PRM		prm;															// parameter for torque reference filter 
// variable define	
	FIT_VAR			var[TQR_FIT_LEVELS];											// filter variable define
// function pointer declare															// function pointer define
	int16		(* pfInitTqrFiltModule)(struct	tqr_fit * m_fit, int16 n_axis);		// initialize of torque filter module
	int16		(* pfInitTqrFiltVar)(struct	tqr_fit * m_fit);						// initialize of torque filter variable
	int16		(* pfTqrFilt)(struct tqr_fit * m_fit, int32 *m_in, int32 *m_out);	// torque reference filter
}TQR_FIT;

// function declare
int16	KpiInitTqrFiltModule(TQR_FIT * m_fit, int16 n_axis);						// initialization of torque filter module
int16	KpiInitTqrFiltVar(TQR_FIT * m_fit);											// initialization of torque filter module variable
int16	KpiTqrFilt(TQR_FIT * m_fit, int32 *m_in, int32 *m_out);						// do torque filt
//---------------------------------------------------------------------------------------------------------
	
typedef struct	velr_fit_bits
{
	Uint16		RMP			: 1;													// velocity reference ramp filtering mask bit
	Uint16		FIT			: 1;													// velocity reference filtering mask bit		

	Uint16		rsvd		: 14;													// rsvd
}VELR_FIT_BITS;

typedef	union
{
	Uint16					all;
	VELR_FIT_BITS			bit; 
}tVelrFitFlag;


typedef		struct	velr_fit_prm
{
// unit select parameter
	int16			un_sel;															// input select(0x0ZYX) | [X:tf/fn select，Y：us/ns select,Z:Qx/Dx select]	
	tVelrFitFlag	mask_flag;														// velocity reference filter mask flag
// sample time parameter
	int32			ts;																// filter sample time | unit us/ns
// velocity reference ramp parameter
	int32			tf_rmp;															// total ramp time | unit [ms]
	int32			delt_rmp;														// ramp step
// velocity reference filter parameter
	FIT_PRM			prmf[VELR_FIT_LEVELS];											// filter parameter array
}VELR_FIT_PRM;


typedef		struct	velr_fit
{	
// parameter define
	VELR_FIT_PRM		prm;														// parameter for torque reference filter 
// variable define	
	FIT_VAR				var[VELR_FIT_LEVELS];										// filter variable define
	int32				rmp_out;													// velocity reference ramp output value
	// function pointer declare														// function pointer define
	int16		(* pfInitVelRefFiltModule)(struct	velr_fit * m_fit, int16 n_axis);// initialize of velocity reference filter module
	int16		(* pfInitVelRefFiltVar)(struct	velr_fit * m_fit);					// initialize of velocity reference variable
	int16		(* pfVelRefFilt)(struct velr_fit * m_fit, \
							int32 *m_in, int32 *m_out);								// velocity reference filter
}VELR_FIT;

// function declare
int16	KpiInitVelRefFiltModule(VELR_FIT * m_fit, int16 n_axis);					// initialize velocity reference filter module
int16	KpiInitVelRefFiltVar(VELR_FIT * m_fit);										// initialize velocity reference filter variable
int16	KpiVelRefFilt(VELR_FIT * m_fit,int32 *m_in, int32 *m_out);					// do velocity reference filter 
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=

typedef struct	pcmd_fit_bits
{
	Uint16		FIR			: 1;													// position command FIR filtering mask bit
	Uint16		IIR			: 1;													// position command IIR filtering mask bit		

	Uint16		rsvd		: 14;													// rsvd
}PCMD_FIT_BITS;

typedef	union
{
	Uint16					all;
	PCMD_FIT_BITS			bit; 
}tPcmdFitFlag;


typedef		struct	pcmd_fit_prm
{
	// unit select parameter
	int16			un_sel;															// input select(0x0ZYX) | [X:tf/fn select，Y：us/ns select,Z:Qx/Dx select]	
	tPcmdFitFlag	mask_flag;														// position command filter mask flag
	// sample time parameter
	int32			ts;																// filter sample time | unit us/ns
	// position command moving average filter parameter
	int32			maf_num;														// FIR filter window number
	// velocity reference filter parameter
	FIT_PRM			prmf[PCMD_FIT_LEVELS];											// IIR filter parameter array
}PCMD_FIT_PRM;



typedef		struct	pcmd_fit
{	
// parameter define
	PCMD_FIT_PRM		prm;														// parameter for position command filter 
// variable define	
// moving average filter variable
	int16				idx;														// index
	int16				ksub;														// subtraction weight gain
	int32				sumx;														// sum variable
	int32				remx;														// remainder variable
	Uint16				zcntx;														// finish flag(0:finished)

	int32				maf_buf[PCMD_BUF_NUM];										// move average filter buffer
// IIR filter variable
	FIT_VAR				var[PCMD_FIT_LEVELS];										// filter variable define
// function pointer declare															// function pointer define
	int16		(* pfInitPcmdFiltModule)(struct	pcmd_fit * m_fit, int16 n_axis);	// initialize of position command filter module
	int16		(* pfInitPcmdFiltVar)(struct	pcmd_fit * m_fit);					// initialize of position command variable
	int16		(* pfPcmdFilt)(struct pcmd_fit * m_fit, \
								int32 *m_in, int32 *m_out);							// position command IIR filter
	int16		(* pfPcmdMafil)(struct pcmd_fit * m_fit, \
								int32 *m_in, int32 *m_out);							// position command FIR filter										
}PCMD_FIT;

//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
int16	KpiInitPcmdFiltModule(PCMD_FIT * m_fit, int16 n_axis);
int16	KpiInitPcmdFiltVar(PCMD_FIT * m_fit);
int16	KpiPcmdFilt(PCMD_FIT * m_fit, int32 *m_in, int32 *m_out);
int16	KpiPcmdMafil(PCMD_FIT * m_fit, int32 *m_in, int32 *m_out);




///////////////////////////////////////////////// no more //////////////////////////////////////////////
#endif
