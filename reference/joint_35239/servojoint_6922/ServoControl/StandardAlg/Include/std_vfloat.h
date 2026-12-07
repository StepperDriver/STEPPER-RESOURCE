#ifndef __STD_VFLOAT_H
#define __STD_VFLOAT_H

#include "misc_basic.h"

#ifdef __cplusplus
extern "C" {
#endif // DEBUG



/*-------------------------------[IQ MATH BASIC]---------------------------------------*/
#define     Q1(A)      ((int32_t) (((A) * 2.0L) + 0.5))
#define     Q2(A)      ((int32_t) (((A) * 4.0L) + 0.5))
#define     Q3(A)      ((int32_t) (((A) * 8.0L) + 0.5))
#define     Q4(A)      ((int32_t) (((A) * 16.0L) + 0.5))
#define     Q5(A)      ((int32_t) (((A) * 32.0L) + 0.5))
#define     Q6(A)      ((int32_t) (((A) * 64.0L) + 0.5))
#define     Q7(A)      ((int32_t) (((A) * 128.0L) + 0.5))
#define     Q8(A)      ((int32_t) (((A) * 256.0L) + 0.5))
#define     Q9(A)      ((int32_t) (((A) * 512.0L) + 0.5))
#define     Q10(A)     ((int32_t) (((A) * 1024.0L) + 0.5))
#define     Q11(A)     ((int32_t) (((A) * 2048.0L) + 0.5))
#define     Q12(A)     ((int32_t) (((A) * 4096.0L) + 0.5))
#define     Q13(A)     ((int32_t) (((A) * 8192.0L) + 0.5))
#define     Q14(A)     ((int32_t) (((A) * 16384.0L) + 0.5))
#define     Q15(A)     ((int32_t) (((A) * 32768.0L) + 0.5))
#define     Q16(A)     ((int32_t) (((A) * 65535.0L) + 0.5))
#define     Q17(A)     ((int32_t) (((A) * 131072.0L) + 0.5))
#define     Q18(A)     ((int32_t) (((A) * 262144.0L) + 0.5))
#define     Q19(A)     ((int32_t) (((A) * 524288.0L) + 0.5))
#define     Q20(A)     ((int32_t) (((A) * 1048576.0L) + 0.5))
#define     Q21(A)     ((int32_t) (((A) * 2097152.0L) + 0.5))
#define     Q22(A)     ((int32_t) (((A) * 4194304.0L) + 0.5))
#define     Q23(A)     ((int32_t) (((A) * 8388608.0L) + 0.5))
#define     Q24(A)     ((int32_t) (((A) * 16777216.0L) + 0.5))
#define     Q27(A)     ((int32_t) (((A) * 134217728.0L) + 0.5))

#define     QABS(A)                      (((A)>=0) ? (A) : (-(A)))
#define     QMIN(A,B)                    (((A)<(B))? (A) : (B))
#define     QMAX(A,B)                    (((A)>(B))? (A) : (B))
#define     QMINLMT(A,Min)               (((A)<(Min))? (Min) : (A))
#define     QMAXLMT(A,Max)               (((A)>(Max))? (Max) : (A))
#define     QSATLMT(A,Pos,Neg)           QMAX(QMIN(A,Pos),Neg)

#define     QMPY(A,B,C)                  ((int32_t) (((int32_t)(A) * (int32_t)(B)) >> (C))) 
#define     QMPY64(A,B,C)                ((int64_t) (((int64_t)(A) * (int64_t)(B)) >> (C)))  
#define     QDIV(A,B,C)                  (((int32_t)(A) << (C)) / (int32_t)(B))
#define     QDIV64(A,B,C)                (((int64_t)(A) << (C)) / (int64_t)(B))

#define     QMUL3232(A,B,XX)             *((int64_t*)XX) = ((int64_t)(A) ) *  ((int64_t)(B) )
#define     QMULU32U32(A,B,XX)           *((int64_t*)XX) = ((int64_t)(uint32_t)(A) ) *  ((int64_t)(uint32_t)(B) )

#define	    QADD6432(A, B, XX)			*((int64_t *)XX)	=	*((int64_t *)(A)) + (int64_t)(B)
#define		QADD6464(A, B, XX)			*((int64_t *)XX)	=	*((int64_t *)(A)) + *((int64_t *)(B))

#define		QSUB6432(A, B, XX)			*((int64_t *)XX)	=	*((int64_t *)(A)) - (int64_t)(B)
#define		QSUB6464(A, B, XX)			*((int64_t *)XX)	=	*((int64_t *)(A)) - *((int64_t *)(B))



/*--------------------------------[PUBLIC FUNCTION]------------------------------------*/

uint16_t Qsqrtu32(uint32_t data);
uint32_t Qsqrt64(uint64_t dwNumber);


misc_inline int32_t std_mulhigh32(int32_t a, int32_t b)
{
	int32_t xx[2];
	QMUL3232(a,b,xx);
	return( xx[1] + ((uint32_t)xx[0]>>31));
}


/*------------------------[VIRTUAL FLOATING POINT CALCULATE]---------------------------*/

//TAG: the define of Virtual floating calculate
/*-------------------------------------------------------------------------------------*/
/*|-------------int32_t-----------------|                                              */
/*|--1bit--|--7bits--|------24bit-------|                                              */
/*|--sign-----scale--|------value-------|                                              */
/*-------------------------------------------------------------------------------------*/
/*ks = (sign*scale << 24) + (((float * 2^scale)) & 0xFFFFFF)                           */
/*-------------------------------------------------------------------------------------*/


/*--------------------------------[DIVISION METHOD]------------------------------------*/
int32_t std_divua(int32_t ax, int32_t bx,int32_t rep);
int32_t std_divub(int32_t ax, int32_t bx,int32_t rep);

int32_t std_divuxa(int32_t ax, int32_t bx,int32_t *sx,int32_t rep);
int32_t std_divuxb(int32_t ax, int32_t bx,int32_t *sx,int32_t rep);

/*------------------------------[PARAMETER CALCULATED]---------------------------------*/
/*-------------------------------------------------------------------------------------*/
/*smax explain                                                                         */
/*smax = 0  : scale not include in ks                                                  */
/*smax > 0  : Specifies the scaling value(smax) and include in ks                      */
/*smax =-1  : auto scaling value and include in ks (max 127 min -128)                  */
/*smax =-2  : scale 16bits                                                             */
/*smax =-24 : not scale the kx  max 2^24                                               */
/*others    : not scale the kx  max 2^30                                               */
/*-------------------------------------------------------------------------------------*/
int32_t std_pcalkxgain(int32_t a,  int32_t b,   int32_t c ,   int32_t *psx , int32_t smax);
int32_t std_pcalkskxkx(int32_t ksa,int32_t b,   int32_t c ,   int32_t *psx , int32_t smax);
int32_t std_pcalkxkskx(int32_t a,  int32_t ksb, int32_t c ,   int32_t *psx , int32_t smax);
int32_t std_pcalkxkxks(int32_t a,  int32_t b,   int32_t ksc , int32_t *psx , int32_t smax);
int32_t std_pcalkskskx(int32_t ksa,int32_t ksb, int32_t c ,   int32_t *psx , int32_t smax);
int32_t std_pcalkxksks(int32_t a,  int32_t ksb, int32_t ksc , int32_t *psx , int32_t smax);
int32_t std_pcalksksks(int32_t ksa,int32_t ksb, int32_t ksc , int32_t *psx , int32_t smax);

int32_t std_scalkxgain(int32_t a,  int32_t b,   int32_t c ,   int32_t *psx , int32_t smax);
int32_t std_scalkskxkx(int32_t ksa,int32_t b,   int32_t c ,   int32_t *psx , int32_t smax);
int32_t std_scalkxkskx(int32_t a,  int32_t ksb, int32_t c ,   int32_t *psx , int32_t smax);
int32_t std_scalkxkxks(int32_t a,  int32_t b,   int32_t ksc , int32_t *psx , int32_t smax);
int32_t std_scalkskskx(int32_t ksa,int32_t ksb, int32_t c ,   int32_t *psx , int32_t smax);
int32_t std_scalkxksks(int32_t a,  int32_t ksb, int32_t ksc , int32_t *psx , int32_t smax);
int32_t std_scalksksks(int32_t ksa,int32_t ksb, int32_t ksc , int32_t *psx , int32_t smax);

int32_t std_pcalkxaddx(int32_t ka ,int32_t sa , int32_t kb ,  int32_t sb ,   int32_t *psx);
int32_t std_pcalkxsubx(int32_t ka ,int32_t sa , int32_t kb ,  int32_t sb ,   int32_t *psx);
int32_t std_pcalkxdivx(int32_t ka ,int32_t sa , int32_t kb ,  int32_t sb ,   int32_t smax);
int32_t std_pcalkxmulx(int32_t  a ,int32_t  b , int32_t  c ,  int32_t *psx               );

int32_t std_scalkxaddx(int32_t ksa , int32_t ksb , int32_t *psx );
int32_t std_scalkxsubx(int32_t ksa , int32_t ksb , int32_t *psx );

int32_t std_ksgain2u32(int32_t input);
int32_t std_pfbkxremnolim(int32_t u,int32_t k,int32_t *pfbrem);


/*--------------------------------[GAIN CALCULATED]------------------------------------*/

int32_t std_mulgain(int32_t u,int32_t k);     //limitation 2^24 rv=(kx*u)>>sx; 0<=sx<=24
int32_t std_mulgain29(int32_t u,int32_t k);   //limitation 2^28 rv=(kx*u)>>sx; 0<=sx<=24  
int32_t std_mulgain30(int32_t u,int32_t k);   //limitation 2^29 rv=(kx*u)>>sx; 0<=sx<=24 
int32_t std_mulgain32(int32_t u,int32_t k);   //limitation 2^31 rv=(kx*u)>>sx; 0<=sx<=24 
int32_t std_mulgain_nolim(int32_t u,int32_t k);   
int32_t std_integral(int32_t u , int32_t k , int32_t iu[2]); //limitation 2^24
int32_t std_integral_lim(int32_t u , int32_t k , int32_t iu[2],int32_t ulim,int32_t llim);


/*-----------------------------------[GAIN SWITCH]-------------------------------------*/

int32_t std_gsgaindelta(int32_t prev_gn , int32_t next_gn , uint16_t sm_time , int32_t sys_us);
int32_t std_gslaufilter(int32_t src_gn , int32_t dst_gn , int32_t delta_gn);


#ifdef __cplusplus
}
#endif // DEBUG

#endif
