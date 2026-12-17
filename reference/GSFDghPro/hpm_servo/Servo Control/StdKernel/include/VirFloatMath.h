///////////////////////////////////////////////////////////////////////////////////
//	TITLE:			virtual Floating point arithmetics							 //
//	file:			VirFloatMath.h											     //
//	Description:	IQ math function definitions								 //
//	lib:															             //
//																				 //
//===============================================================================//
//		Author:		|	date:		|	Corporation:	|	copyright(C):		 //
//-------------------------------------------------------------------------------//
//		liu.g		|	2014/08/28	|	googoltech		|	2012 - 2015			 //
//-------------------------------------------------------------------------------//
///////////////////////////////////////////////////////////////////////////////////

#ifndef		__VIRFLOATMATH_H__
#define		__VIRFLOATMATH_H__

//################################################################################
// If VirFloatMath is using, the following function definitions are used

//-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*
//									BASIC MACRO DEFINITION
//-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*
#define		IQ1(A)		((int32) (((A) * 2.0L)+0.5))
#define		IQ2(A)		((int32) (((A) * 4.0L)+0.5))
#define		IQ3(A)		((int32) (((A) * 8.0L)+0.5))
#define		IQ4(A)		((int32) (((A) * 16.0L)+0.5))
#define		IQ5(A)		((int32) (((A) * 32.0L)+0.5))
#define		IQ6(A)		((int32) (((A) * 64.0L)+0.5))
#define		IQ7(A)		((int32) (((A) * 128.0L)+0.5))
#define		IQ8(A)		((int32) (((A) * 256.0L)+0.5))
#define		IQ9(A)		((int32) (((A) * 512.0L)+0.5))
#define		IQ10(A)		((int32) (((A) * 1024.0L)+0.5))
#define		IQ11(A)		((int32) (((A) * 2048.0L)+0.5))
#define		IQ12(A)		((int32) (((A) * 4096.0L)+0.5))
#define		IQ13(A)		((int32) (((A) * 8192.0L)+0.5))
#define		IQ14(A)		((int32) (((A) * 16384.0L)+0.5))
#define		IQ15(A)		((int32) (((A) * 32768.0L)+0.5))
#define		IQ16(A)		((int32) (((A) * 65536.0L)+0.5))
#define		IQ17(A)		((int32) (((A) * 131072.0L)+0.5))
#define		IQ18(A)		((int32) (((A) * 262144.0L)+0.5))
#define		IQ19(A)		((int32) (((A) * 524288.0L)+0.5))
#define		IQ20(A)		((int32) (((A) * 1048576.0L)+0.5))
#define		IQ21(A)		((int32) (((A) * 2097152.0L)+0.5))
#define		IQ22(A)		((int32) (((A) * 4194304.0L)+0.5))
#define		IQ23(A)		((int32) (((A) * 8388608.0L)+0.5))
#define		IQ24(A)		((int32) (((A) * 16777216.0L)+0.5))
//------------------------------------------------------------------------------------------------
#define		IQAbsCal(x)					(((x)>=0) ? (x) : -(x))
//------------------------------------------------------------------------------------------------
#define		IQMAX(a,b)					(((a) > (b)) ? (a) : (b))
#define		IQMIN(a,b)					(((a) < (b)) ? (a) : (b))
#define		IQMaxOfThree(A,B,C)			(((A)>(B))?(((A)>(C))?(A):(C)):(((B)>(C))?(B):(C)))
#define		IQMinOfThree(A,B,C)			(((A)<(B))?(((A)<(C))?(A):(C)):(((B)<(C))?(B):(C)))
//------------------------------------------------------------------------------------------------
#define		IQmpy(a,b,c)				((int32)(((int32)(a)*(int32)(b))>>(c)))
#define		IQdiv(A,B,C)				(((int32)(A)<<(C))/(int32)(B))
#define		IQSatLimit(A,Ulim,Llim)		(((A)>(Ulim))?(Ulim):(((A)<(Llim))?(Llim):(A)))
//------------------------------------------------------------------------------------------------
#define		MPY3232(a, b, xx)			*((int64 *)xx)	=	((int64)(a))*((int64)(b))
#define		MPYU32U32(a, b, xx)			*((int64 *)xx)	=	((int64)((Uint32)(a)))*((int64)((Uint32)(b)))
//------------------------------------------------------------------------------------------------
#define		ADD6432(a, b, xx)			*((int64 *)xx)	=	*((int64 *)(a)) + (int64)(b)
#define		ADD6464(a, b, xx)			*((int64 *)xx)	=	*((int64 *)(a)) + *((int64 *)(b))
//------------------------------------------------------------------------------------------------
#define		SUB6432(a, b, xx)			*((int64 *)xx)	=	*((int64 *)(a)) - (int64)(b)
#define		SUB6464(a, b, xx)			*((int64 *)xx)	=	*((int64 *)(a)) - *((int64 *)(b))
//------------------------------------------------------------------------------------------------

//-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*
//								BASE CONTROL CALCULUS FUNCITON DECLARATION
//-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*
int32	IQMpyGain(int32 u, int32 k);
int32	IQMpyGain27(int32 u, int32 k);
int32	IQMpyGain29(int32 u, int32 k);
int32	IQMpyGain30(int32 u, int32 k);
int32	IQMpyGain32(int32 u, int32 k);
int32	IQMpyGainNoLim(int32 u, int32 k);
int32	IQIntegral( int32 u, int32 k, int32 iu[2] , int32 ulim, int32 llim);
//------------------------------------------------------------------------------------------------
int32	IQKrMpyGain(int32 u, int32 k, int32 r);
int32	IQKrIntegral(int32 u, int32 k, int32 r, int32 iu[2]);
int32	IQRmpFilter(int32 u, int32 z, int32 dz);
//------------------------------------------------------------------------------------------------
int32	IQasmDIVUA(int32 ax, int32 bx, int32 rep);
int32	IQasmDIVUB(int32 ax, int32 bx, int32 rep);
int32	IQasmDIVUXA(int32 ax, int32 bx, int32 *sx, int32 rep);
int32	IQasmDIVUXB(int32 ax, int32 bx, int32 *sx, int32 rep);
int32	IQasmMulhigh32down(int32 a, int32 b);
//------------------------------------------------------------------------------------------------
int32	IQPcalKxgain(int32 a, int32 b, int32 c, int32 *psx, int32 smax);
int32	IQPcalKskxkx(int32 ksa, int32 b, int32 c, int32 *psx, int32 smax);
int32	IQPcalKxkskx(int32 a, int32 ksb, int32 c, int32 *psx, int32 smax);
int32	IQPcalKxkxks(int32 a, int32 b, int32 ksc, int32 *psx, int32 smax);
int32	IQPcalKskskx(int32 ksa, int32 ksb, int32 c, int32 *psx, int32 smax);
int32	IQPcalKxksks(int32 a, int32 ksb, int32 ksc, int32 *psx, int32 smax);
int32	IQPcalKsksks(int32 ksa, int32 ksb, int32 ksc, int32 *psx, int32 smax);
//------------------------------------------------------------------------------------------------
int32	IQScalKxgain(int32 a, int32 b, int32 c, int32 *psx, int32 smax);
int32	IQScalKskxkx(int32 ksa, int32 b, int32 c, int32 *psx, int32 smax);
int32	IQScalKxkskx(int32 a, int32 ksb, int32 c, int32 *psx, int32 smax);
int32	IQScalKxkxks(int32 a, int32 b, int32 ksc, int32 *psx, int32 smax);
int32	IQScalKskskx(int32 ksa, int32 ksb, int32 c, int32 *psx, int32 smax);
int32	IQScalKxksks(int32 a, int32 ksb, int32 ksc, int32 *psx, int32 smax);
int32	IQScalKsksks(int32 ksa, int32 ksb, int32 ksc, int32 *psx, int32 smax);
//------------------------------------------------------------------------------------------------
int32	IQPcalKxaddx(int32 ka, int32 sa, int32 kb, int32 sb, int32 *psx);
int32	IQPcalKxsubx(int32 ka, int32 sa, int32 kb, int32 sb, int32 *psx);
int32	IQPcalKxmulx(int32 a, int32 b, int32 c, int32 *psx);
int32	IQPcalKxdivx(int32 ka, int32 sa, int32 kb, int32 sb, int32 smax);
//------------------------------------------------------------------------------------------------
Uint16	IQSqrtCal(Uint32 dat);
Uint16	IQatanCal(int16 xq, int16 xd);


#endif


///////////////////////////////////////// no more /////////////////////////////////////////////
