///////////////////////////////////////////////////////////////////////////////////
//	TITLE:			kernel algorithm function design in servo system			 //
//	file:			Kernel.h													 //
//	Description:	kernel algorithm function definitions						 //
//	lib:															             //
//																				 //
//===============================================================================//
//		Author:		|	date:		|	Corporation:	|	copyright(C):		 //
//-------------------------------------------------------------------------------//
//		liu.g		|	2016/02/21	|	googoltech		|	2016 - 2020			 //
//-------------------------------------------------------------------------------//
///////////////////////////////////////////////////////////////////////////////////
#ifndef		__KERNEL_H__
#define		__KERNEL_H__


int32	KENLpfilter1(int32 u, int32 k, int32 x);
int32	KENHpfilter1(int32 u, int32 k, int32 *z);
int32	KENLpfilter2(int32 u, int32 k[2], int32 z[3]);
int32	KENHpfilter2(int32 u, int32 k[2], int32 z[3]);

int32	KENNxfilter2(int32 u, int32 k[3], int32 z[3]);
int32	KENAdvNchfilter2(int32 u, int32 k[3], int32 z[3]);
int32	KENBpsfilter2(int32 u, int32 k[3], int32 z[3]);

int32	KENPcmdLpfil1(int32 pcmdin, int32 kf, int32 *z);
int32	KENPcmdLpfil2(int32 pcmdin, int32 kf[2], int32 z[2]);
int32	KENPcmdNxfil2(int32 pcmdin, int32 kf[3], int32 z[3]);

int32	KENPcalKf1gain(int32 tx, int32	ts, int32 insel);	
void	KENPcalKf2gain(int32 hz, int32	dx,	int32 ts, int32	kf[2],int32	insel);	
void	KENPcalKnf2gain(int32 hz, int32	qx,	int32 kn, int32	ts, int32 kf[3], int32	insel);	
void	KENPcalAdvKnf2gain(int32 hz, int32	qx,	int32 kn, int32	ts, int32 kf[3], int32	insel);	


#endif
