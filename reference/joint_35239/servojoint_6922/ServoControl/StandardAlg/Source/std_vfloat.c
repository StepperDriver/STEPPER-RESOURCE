#include "std_vfloat.h"
#include "misc_log.h"
/*-------------------------------------------------------------------------------------*/
/*		SCUP31_SXINC( ) : x = (x<<sx), s = (s+sx),  0x40000000 <= x < 0x80000000	   */
/*-------------------------------------------------------------------------------------*/
#define	SCUP31_SXINC( x, s, wk )\
		wk=0x00008000; if( (uint32_t)x <  (uint32_t)wk ){ x=(x<<16); s=s+16;}\
		wk=(wk<<8)   ; if( (uint32_t)x <  (uint32_t)wk ){ x=(x<< 8); s=s+ 8;}\
		wk=(wk<<4)   ; if( (uint32_t)x <  (uint32_t)wk ){ x=(x<< 4); s=s+ 4;}\
		wk=(wk<<2)   ; if( (uint32_t)x <  (uint32_t)wk ){ x=(x<< 2); s=s+ 2;}\
		wk=(wk<<1)   ; if( (uint32_t)x <  (uint32_t)wk ){ x=(x<< 1); s=s+ 1;}
/*-------------------------------------------------------------------------------------*/
/*		SCUP31_SXDEC( ) : x = (x<<sx), s = (s-sx),  0x40000000 <= x < 0x80000000	   */
/*-------------------------------------------------------------------------------------*/
#define	SCUP31_SXDEC( x, s, wk )\
		wk=0x00008000; if( (uint32_t)x <  (uint32_t)wk ){ x=(x<<16); s=s-16;}\
		wk=(wk<<8)   ; if( (uint32_t)x <  (uint32_t)wk ){ x=(x<< 8); s=s- 8;}\
		wk=(wk<<4)   ; if( (uint32_t)x <  (uint32_t)wk ){ x=(x<< 4); s=s- 4;}\
		wk=(wk<<2)   ; if( (uint32_t)x <  (uint32_t)wk ){ x=(x<< 2); s=s- 2;}\
		wk=(wk<<1)   ; if( (uint32_t)x <  (uint32_t)wk ){ x=(x<< 1); s=s- 1;}


/*---------------------------------[Q BASIC METHOD]------------------------------------*/

uint16_t Qsqrtu32(uint32_t data)
{
//variables------------------------------------------------------------------------------
    uint16_t i    = 0;
    uint32_t root = 0;
    uint32_t rem  = 0;

//calculate------------------------------------------------------------------------------

    //sqrt
    for(i = 0;i < 16 ;i++)
    {
        //rem *4 + the higher two bits
        rem = ((rem << 2) | (data >> 30));
        //remove the higher two bits
        data = data << 2;
        //result update
        root = root << 1;

        if(rem > root)
        {
            rem = rem - root - 1;
            root = root + 2;
        }
    }
    //rounding-off
	if( (rem << 1) > root )
	{
		root = root + 2;
	}
	root = root>>1;
    //limitation
	root = (root > 0xFFFF)? 0xFFFF : root;
    return (uint16_t)root;
}


/*******************************************************************************
  function:   qsqrt64
  argument:   uint64_t number
  return:     uint32_t number
  
  description:
              1、Pay attention to the scaling factor when calculating fixed point
********************************************************************************/
uint32_t Qsqrt64(uint64_t dwNumber)
{
    uint32_t  dwSquareRoot = 0;   
	uint16_t  i;
	uint32_t  Residual;	   
	uint32_t  Temp;	        

    union 
    {
        uint32_t Bit32[2];
        uint64_t Bit64;
    }ShiftNum;

	if(dwNumber < 2)             //if the number is 1 or 0 return direct
	{
	    return(dwNumber);
	}
	
    ShiftNum.Bit64 = dwNumber;

	Residual  = ((ShiftNum.Bit32[1]) >> 30) & 0x03;
    
    ShiftNum.Bit32[1] = (ShiftNum.Bit32[1] << 2) | ((ShiftNum.Bit32[0] >> 30) & 0x03);      
    ShiftNum.Bit32[0] = ShiftNum.Bit32[0] << 2;                                             

    if(Residual > 0)
    {
        dwSquareRoot = 1;				
        Residual = Residual - dwSquareRoot;    
    }

    for(i = 0;i < 31;i++)
    { 
        Residual = Residual<<2;
        Residual += (((ShiftNum.Bit32[1]) >> 30) & 0x03);    
        dwSquareRoot = dwSquareRoot<<1;      
        Temp = (dwSquareRoot<<1) + 1;        

        if(Residual >= Temp)     
        {
            dwSquareRoot++;
            Residual -= Temp;
        }

        ShiftNum.Bit32[1] = (ShiftNum.Bit32[1] << 2) | ((ShiftNum.Bit32[0] >> 30) & 0x03);     
        ShiftNum.Bit32[0] = ShiftNum.Bit32[0] << 2;
    } 
	
	return(dwSquareRoot);
}


/*--------------------------------[DIVISION METHOD]------------------------------------*/
/******************************************************************************
  function:   std_divua
  argument:   0 < ax < bx < 0x7FFF_FFFF
  return:     (ax / bx) << rep
  description: cut off (no rounding-off)     
******************************************************************************/
int32_t std_divua(int32_t ax, int32_t bx,int32_t rep)
{
	int32_t	i,kx;
	ax = (ax<<1);
	for( kx=0,i=0; i<(rep-1); i++ )
	{
		if( (uint32_t)ax >= (uint32_t)bx )
		{
			kx = kx + 1;
			ax = (uint32_t)ax - (uint32_t)bx;
		}
		kx = (kx<<1); ax = (ax<<1);
	}
	if( (uint32_t)ax >= (uint32_t)bx ){ kx = kx + 1;}
	return( kx );

}



/******************************************************************************
  function:   std_divub
  argument:   0 < ax < bx < 0x7FFF_FFFF
  return:     (ax / bx) << rep
  description: rounding off     
******************************************************************************/
int32_t std_divub(int32_t ax, int32_t bx,int32_t rep)
{
	int32_t	i,kx;
	ax = (ax<<1);
	for( kx=0,i=0; i<rep; i++ )
	{
		kx = (kx<<1);
		if( (uint32_t)ax >= (uint32_t)bx )
		{
			kx = kx + 1;
			ax = (uint32_t)ax - (uint32_t)bx;
		}
		ax = (ax<<1);
	}
	if( (uint32_t)ax >= (uint32_t)bx ){ kx = kx + 1;}
	return( kx );
}

/******************************************************************************
  function:     std_divuxa
  argument:     0 < ax  < 0x7FFF_FFFF
                0 < bx  < 0x7FFF_FFFF
                ax/2 < bx < 2*ax
  return:       (ax / bx) << rep -0/1  sx = sx + rep -0/1
  description:  cut off     
******************************************************************************/
int32_t std_divuxa(int32_t ax, int32_t bx,int32_t *sx,int32_t rep)
{
	int32_t	i,kx;

	if( (uint32_t)ax < (uint32_t)bx )
	{
		ax = (ax<<1); *sx = *sx + 1;
	}
	for( kx=0,i=0; i<(rep-1); i++ )
	{
		if( (uint32_t)ax >= (uint32_t)bx )
		{
			kx = kx + 1;
			ax = (uint32_t)ax - (uint32_t)bx;
		}
		kx = (kx<<1); ax = (ax<<1);
	}
	if( (uint32_t)ax >= (uint32_t)bx ){ kx = kx + 1;}
	*sx = *sx + rep - 1;

	return( kx );
}

/******************************************************************************
  function:     std_divuxb
  argument:     0 < ax  < 0x7FFF_FFFF
                0 < bx  < 0x7FFF_FFFF
                ax/2 < bx < 2*ax
  return:       (ax / bx) << rep -0/1  sx = sx + rep -0/1
  description:  rounding off     
******************************************************************************/
int32_t std_divuxb(int32_t ax, int32_t bx,int32_t *sx,int32_t rep)
{

	int32_t	i,kx;
	if( (uint32_t)ax < (uint32_t)bx )
	{
		ax = (ax<<1); *sx = *sx + 1;
	}
	for( kx=0,i=0; i<rep; i++ )
	{
		kx = (kx<<1);
		if( (uint32_t)ax >= (uint32_t)bx )
		{
			kx = kx + 1;
			ax = (uint32_t)ax - (uint32_t)bx;
		}
		ax = (ax<<1);
	}
	if( (uint32_t)ax >= (uint32_t)bx ){ kx = kx + 1;}
	*sx = *sx + rep - 1;
	return( kx );

}

/*------------------------------[PARAMETER CALCULATED]---------------------------------*/
int32_t std_pcalkxgain(int32_t a,int32_t b, int32_t c , int32_t *psx , int32_t smax)
{
    int32_t kx;
    int32_t wk;
    int32_t sy;
    int32_t sx;
    int32_t sign;
    int32_t x ,xx[2];
    
    //scale handle
    sx = (psx != NULL) ? (*psx) : 0;

    //parameters checkout
    if((0 == a) || (0 == b) || (0 ==c))
    {
        if (psx != NULL)
        {
            *psx = 0;
        }
        return 0;
    }

    //get sign
    sign = 0;
    if (a < 0){a = -a; sign = sign ^ 0x01;}
    if (b < 0){b = -b; sign = sign ^ 0x01;}
    if (c < 0){c = -c; sign = sign ^ 0x01;}
    
    //multiplication
    QMULU32U32((uint32_t)a , (uint32_t)b , (uint32_t*)xx);

    //limitation a * b 0x40000000 <= x < 0x80000000
    if (xx[1] > 0)
    {
        sy = 32;
        x  = xx[1];
        SCUP31_SXDEC(x,sy,wk);
        x  = x + (((uint32_t)xx[0]) >> (sy));

        sx = sx - sy;
    }
    else if (xx[0] > 0)
    {
        x = xx[0];
        SCUP31_SXINC(x,sx,wk);
    }
    else
    {
        sx = sx - 1;
        x  = (((uint32_t)xx[0]) >> 1);
    }
    
    //limitation c 0x40000000 <= x < 0x80000000
    SCUP31_SXDEC(c,sx,wk);
    
    //division x/c 32bits / 32bits -->24bits
    kx = std_divuxa(x,c,&sx,24);
    
    //smax handle
    if (smax == 0)
    {
        if(sign) {kx = -kx;}
    }
    else if (smax > 0)
    {
        kx = kx >> 1; sx = sx - 1;                      //kx:24bits --> 23bits
        if((sx -smax) > 31) {kx = 0;}                   //small small value 
        if( sx < 0        ) {kx = 0x007FFFFF;sx = 0;}   //max
        if( sx > smax     ) {kx = (kx >> (sx - smax)); sx = smax;}
        if( sign != 0     ) {kx = -kx;}
        kx = (sx << 24) + (kx & 0xFFFFFF);
    }
    else if (smax == -1)
    {
        kx = kx >> 1; sx = sx - 1;                      //kx:24bits --> 23bits
        if((sx > 127) || (sx < -128))                   //sx [-128,127]
        {
            kx = 0;                                     //exception handling
            sx = 0;
        }
        if( sign != 0 ) {kx = -kx;} 
        kx = (sx << 24) + (kx & 0xFFFFFF);  
    }
    else if (smax == -2)
    {
        //TODO:16bits.16bits
    }
    else if (smax == -24)
    {
        if(sx < 0)        {kx = 0x1000000;}                         //max
        else if (sx > 32) {kx = 0;}                                 //small small value
        else if (sx == 0) {kx = kx;}                                //scale = 0
        else              {kx = (((kx >> (sx - 1)) + 1 ) >> 1);}    //rounding off
        sx = 0;
        if( sign != 0 )   {kx = -kx;} 
    }
    else
    {
        kx = kx << 6;sx = sx + 6;
        if(sx < 0)        {kx = 0x40000000;}                        //max 2^30
        else if (sx > 32) {kx = 0;}                                 //small small value
        else if (sx == 0) {kx = kx;}                                //scale = 0
        else   { kx = (((kx>>(sx-1))+1)>>1);}                       //rounding off
        sx = 0;
        if( sign != 0 )   {kx = -kx;} 
    }
    if(psx != NULL) {*psx = sx;}

    return (kx);

}


int32_t std_pcalkskxkx(int32_t ksa,int32_t b,   int32_t c ,   int32_t *psx , int32_t smax)
{
    int32_t a;
    int32_t kx , sx;

    a  = ((ksa << 8) >> 8);
    sx = (ksa >> 24);

    if(psx != NULL)
    {
        *psx += sx;
        kx = std_pcalkxgain(a,b,c,psx,smax);
    } 
    else
    {
        kx = std_pcalkxgain(a,b,c,&sx,smax);
    }
    
    return kx;

}

int32_t std_pcalkxkskx(int32_t a,  int32_t ksb, int32_t c ,   int32_t *psx , int32_t smax)
{
    int32_t b;
    int32_t kx , sx;

    b  = ((ksb << 8) >> 8);
    sx = (ksb >> 24);

    if(psx != NULL)
    {
        *psx += sx;
        kx = std_pcalkxgain(a,b,c,psx,smax);
    } 
    else
    {
        kx = std_pcalkxgain(a,b,c,&sx,smax);
    }
    
    return kx;

}

int32_t std_pcalkxkxks(int32_t a,  int32_t b,   int32_t ksc , int32_t *psx , int32_t smax)
{
    int32_t c;
    int32_t kx , sx;

    c  = ((ksc << 8) >> 8);
    sx = -(ksc >> 24);

    if(psx != NULL)
    {
        *psx += sx;
        kx = std_pcalkxgain(a,b,c,psx,smax);
    } 
    else
    {
        kx = std_pcalkxgain(a,b,c,&sx,smax);
    }
    
    return kx;

}

int32_t std_pcalkskskx(int32_t ksa,int32_t ksb, int32_t c ,   int32_t *psx , int32_t smax)
{
    int32_t a,b;
    int32_t kx , sx;

    a  = ((ksa << 8) >> 8);
    b  = ((ksb << 8) >> 8);
    sx = (ksa >> 24) + (ksb >> 24);

    if(psx != NULL)
    {
        *psx += sx;
        kx = std_pcalkxgain(a,b,c,psx,smax);
    } 
    else
    {
        kx = std_pcalkxgain(a,b,c,&sx,smax);
    }
    
    return kx;

}

int32_t std_pcalkxksks(int32_t a,  int32_t ksb, int32_t ksc , int32_t *psx , int32_t smax)
{
    int32_t b,c;
    int32_t kx , sx;

    b  = ((ksb << 8) >> 8);
    c  = ((ksc << 8) >> 8);
    sx = (ksb >> 24) - (ksc >> 24);

    if(psx != NULL)
    {
        *psx += sx;
        kx = std_pcalkxgain(a,b,c,psx,smax);
    } 
    else
    {
        kx = std_pcalkxgain(a,b,c,&sx,smax);
    }
    
    return kx;

}

int32_t std_pcalksksks(int32_t ksa,int32_t ksb, int32_t ksc , int32_t *psx , int32_t smax)
{
    int32_t a,b,c;
    int32_t kx , sx;

    a  = ((ksa << 8) >> 8);
    b  = ((ksb << 8) >> 8);
    c  = ((ksc << 8) >> 8);
    sx = (ksa >> 24) + (ksb >> 24) - (ksc >> 24);

    if(psx != NULL)
    {
        *psx += sx;
        kx = std_pcalkxgain(a,b,c,psx,smax);
    } 
    else
    {
        kx = std_pcalkxgain(a,b,c,&sx,smax);
    }
    
    return kx;

}

int32_t std_scalkxgain(int32_t a,  int32_t b,   int32_t c ,   int32_t *psx , int32_t smax)
{
    int32_t kx;

    if(psx != NULL)
    {
        *psx = 0;
    }
    kx = std_pcalkxgain(a,b,c,psx,smax);

    return kx;
}

int32_t std_scalkskxkx(int32_t ksa,int32_t b,   int32_t c ,   int32_t *psx , int32_t smax)
{
    int32_t a;
    int32_t kx , sx;

    a  = ((ksa << 8) >> 8);
    sx = (ksa >> 24);

    if(psx != NULL)
    {
        *psx = sx;
        kx = std_pcalkxgain(a,b,c,psx,smax);
    } 
    else
    {
        kx = std_pcalkxgain(a,b,c,&sx,smax);
    }
    
    return kx;

}

int32_t std_scalkxkskx(int32_t a,  int32_t ksb, int32_t c ,   int32_t *psx , int32_t smax)
{
    int32_t b;
    int32_t kx , sx;

    b  = ((ksb << 8) >> 8);
    sx = (ksb >> 24);

    if(psx != NULL)
    {
        *psx = sx;
        kx = std_pcalkxgain(a,b,c,psx,smax);
    } 
    else
    {
        kx = std_pcalkxgain(a,b,c,&sx,smax);
    }
    
    return kx;


}

int32_t std_scalkxkxks(int32_t a,  int32_t b,   int32_t ksc , int32_t *psx , int32_t smax)
{
    int32_t c;
    int32_t kx , sx;

    c  = ((ksc << 8) >> 8);
    sx = -(ksc >> 24);

    if(psx != NULL)
    {
        *psx = sx;
        kx = std_pcalkxgain(a,b,c,psx,smax);
    } 
    else
    {
        kx = std_pcalkxgain(a,b,c,&sx,smax);
    }
    
    return kx;

}

int32_t std_scalkskskx(int32_t ksa,int32_t ksb, int32_t c ,   int32_t *psx , int32_t smax)
{
    int32_t a,b;
    int32_t kx , sx;

    a  = ((ksa << 8) >> 8);
    b  = ((ksb << 8) >> 8);
    sx = (ksa >> 24) + (ksb >> 24);

    if(psx != NULL)
    {
        *psx = sx;
        kx = std_pcalkxgain(a,b,c,psx,smax);
    } 
    else
    {
        kx = std_pcalkxgain(a,b,c,&sx,smax);
    }
    
    return kx;

}


int32_t std_scalkxksks(int32_t a,  int32_t ksb, int32_t ksc , int32_t *psx , int32_t smax)
{
    int32_t b,c;
    int32_t kx , sx;

    b  = ((ksb << 8) >> 8);
    c  = ((ksc << 8) >> 8);
    sx = (ksb >> 24) - (ksc >> 24);

    if(psx != NULL)
    {
        *psx = sx;
        kx = std_pcalkxgain(a,b,c,psx,smax);
    } 
    else
    {
        kx = std_pcalkxgain(a,b,c,&sx,smax);
    }
    
    return kx;

}

int32_t std_scalksksks(int32_t ksa,int32_t ksb, int32_t ksc , int32_t *psx , int32_t smax)
{

    int32_t a,b,c;
    int32_t kx , sx;

    a  = ((ksa << 8) >> 8);
    b  = ((ksb << 8) >> 8);
    c  = ((ksc << 8) >> 8);
    sx = (ksa >> 24) + (ksb >> 24) - (ksc >> 24);

    if(psx != NULL)
    {
        *psx = sx;
        kx = std_pcalkxgain(a,b,c,psx,smax);
    } 
    else
    {
        kx = std_pcalkxgain(a,b,c,&sx,smax);
    }
    
    return kx;

}

int32_t std_pcalkxaddx(int32_t ka ,int32_t sa , int32_t kb ,  int32_t sb ,   int32_t *psx)
{
    int32_t kx;
    int32_t ds;

    ds = sa - sb;
    
    //abnormal handle
    if(0 == ka)  {*psx = sb;return kb;}
    if(0 == kb)  {*psx = sa;return ka;}
    if(ds >= 32) {*psx = sb;return kb;}
    if(ds <= -32){*psx = sa;return ka;}

    //normal handle
    if(ds < 0)   {kb = (kb >> (-ds));}          //sa < sb
    if(ds > 0)   {ka = (ka >> (ds)); sa = sb;}  //sa > sb

    //add
    kx = ka + kb;

    //check overflow
    if(((ka > 0) && (kb > 0) && (kx <= 0)) || ((ka < 0) && (kb < 0) && (kx >= 0)))
    {
        kx = (ka >> 1) + (kb >> 1);
        sa--;
    }

    if(0 == kx)
    {
        sa = 0;
    }
    *psx = sa;

    return kx;

}

int32_t std_pcalkxsubx(int32_t ka ,int32_t sa , int32_t kb ,  int32_t sb ,   int32_t *psx)
{
    int32_t kx;
    int32_t ds;

    ds = sa - sb;

    //abnormal
    //ka == 0 or ka very very small
    if((ka == 0) || (ds >= 32))
    {
        if(kb == 0x80000000)
        {
            kb = kb >> 1;
            sb--;
        }
        *psx = sb;
        return (-kb);
    }

    //kb == 0 or kb very very small
    if((kb == 0) || (ds <= -32))
    {
        *psx = sa;
        return ka;
    }

    //normal
    if(ds < 0) { kb = (kb >> (-ds));}       //sa < sb
    if(ds > 0) { ka = (ka >> ds);sa = sb;}  //sa > sb

    kx = ka - kb;

    //check overflow
    if(((ka > 0) && (kb < 0) && (kx <= 0)) || ((ka < 0) && (kb > 0) && (kx >= 0)))
    {
        kx = (ka >> 1) - (kb >> 1);
        sa--;
    }

    if(0 == kx)
    {
        sa = 0;
    }
    *psx = sa;

    return kx;
}


int32_t std_scalkxaddx(int32_t ksa , int32_t ksb , int32_t *psx )
{   
    int32_t sa = ksa >> 24;
    int32_t ka = (ksa << 8) >> 8;
    int32_t sb = ksb >> 24;
    int32_t kb = (ksb << 8) >> 8;
    int32_t sx = 0,kx = 0;


    kx = std_pcalkxaddx(ka ,sa ,kb ,sb , &sx);

    if(*psx != NULL) *psx = sx;

    return (kx + (sx << 24));
   
}

int32_t std_scalkxsubx(int32_t ksa , int32_t ksb , int32_t *psx )
{   
    int32_t sa = ksa >> 24;
    int32_t ka = (ksa << 8) >> 8;
    int32_t sb = ksb >> 24;
    int32_t kb = (ksb << 8) >> 8;
    int32_t sx = 0,kx = 0;


    kx = std_pcalkxsubx(ka ,sa ,kb ,sb , &sx);

    if(*psx != NULL) *psx = sx;

    return (kx + (sx << 24));
}

int32_t std_pcalkxdivx(int32_t ka ,int32_t sa , int32_t kb ,  int32_t sb ,   int32_t smax)
{

    int32_t sign;
    int32_t sx;
    int32_t wk;
    int32_t kx;

    if((ka == 0) || (kb == 0))
    {
        return 0;
    }

    //sign
    sign = 0;
    if(ka < 0) {ka = -ka; sign ^= 0x01;}
    if(kb < 0) {kb = -kb; sign ^= 0x01;}

    sx = sa - sb;
    SCUP31_SXINC(ka , sx , wk);
    SCUP31_SXDEC(kb , sx , wk);

    kx = std_divuxa(ka,kb,&sx,23);

	if( (sx-smax)>31 ){ kx = 0;}
	if( sx > smax    ){ kx=(kx>>(sx-smax)); sx=smax;}
	if( sx < 0       ){ kx=0x007FFFFF;      sx=0;   }
	if( sign         ){ kx = -kx;}
    

	kx = (sx<<24) + (kx&0x00FFFFFF); 


    return kx;
}

/***************************************************************************************/
/*										                        				       */
/*		{kx,sx} = (a*b*c)<<sx;	0x40000000 <= kx < 0x80000000						   */
/*													        						   */
/***************************************************************************************/
int32_t std_pcalkxmulx(int32_t  a ,int32_t  b , int32_t  c ,  int32_t *psx)
{
    int32_t sign;
    int32_t wk;
    int32_t sx;
    int32_t kx;
    int32_t xx[2];
    int32_t yy[2];
    int32_t zz[2];
    int32_t xxx[3];

    if((a == 0) || (b == 0) || (c == 0))
    {
        *psx = 0;
        return 0;
    }

    //sign
    sign = 0;
    if(a < 0) {a = -a; sign ^= 0x01;}
    if(b < 0) {b = -b; sign ^= 0x01;}
    if(c < 0) {c = -c; sign ^= 0x01;}

    //multiplication
    QMULU32U32((uint32_t)a,(uint32_t)b,(uint32_t*)xx);
    QMULU32U32((uint32_t)xx[0],(uint32_t)c,(uint32_t*)yy);
    QMULU32U32((uint32_t)xx[1],(uint32_t)c,(uint32_t*)zz);

    //result
    xxx[0] = yy[0];
    xxx[1] = yy[1] + zz[0];
    xxx[2] = zz[1];


    //carry bit
    if(((uint32_t)xxx[1] < (uint32_t)yy[1]) || ((uint32_t)xxx[1] < (uint32_t)zz[0]))
    {
        xxx[2] = xxx[2] + 1;
    }

    //result 
    if(xxx[2] != 0)
    {
        if(xxx[2] < 0)
        {
            sx = -65;
            kx = ((uint32_t)xxx[2] >> 1);
        }
        else
        {
            sx = 0;
            kx = xxx[2];
            SCUP31_SXINC(kx,sx,wk);

            kx = kx + (((uint32_t)xxx[1]) >> (32-sx));

            sx = sx -64;
        }

    }
    else if (xxx[1] != 0)
    {
        if(xxx[1] < 0)
        {
            sx = -33;
            kx = ((uint32_t)xxx[1] >> 1);
        }
        else
        {
            sx = 0;
            kx = xxx[1];
            SCUP31_SXINC(kx ,sx ,wk);
            kx = kx + ((((uint32_t)xxx[0] >> (31 -sx)) + 1) >> 1);

            sx = sx -32;
        }
        
    }
    else
    {
        if(xxx[0] < 0)
        {
            sx = -1;
            kx = ((uint32_t)xxx[0] >> 1);
        }
        else
        {
            sx = 0;
            kx = xxx[0];
            SCUP31_SXINC(kx ,sx ,wk);
        }

    }
    //
    *psx = *psx + sx;
    //sign
    if(sign)
    {
        kx = -kx;
    }

    return kx;

}



/*--------------------------------[GAIN CALCULATED]------------------------------------*/

/******************************************************************************
  function:     std_mulgain24
  argument:     u
                k(gain)          
  return:       (u * k) >> sx
  description:  rounding off     
******************************************************************************/
int32_t std_mulgain(int32_t u,int32_t k)
{
//varibales------------------------------------------------------------------------------
    int32_t ltemp = 0;
    int32_t xx[2] = {0};
    int32_t sx = 0;
    int32_t kx = 0;

//get value and scale--------------------------------------------------------------------
    kx = (k << 8);
    sx = (((uint32_t)k)>>24);

    QMUL3232(u,kx,&xx);

    ltemp = xx[1] >> sx;
//limitation-----------------------------------------------------------------------------
    if(ltemp > 0)
    {
        return 0x01000000;
    }
    else if(ltemp < -1)
    {
        return (-0x01000000);
    }
//output---------------------------------------------------------------------------------
    else
    {
        return ( (xx[1]<<(24-sx)) + (((((uint32_t)xx[0]>>sx)>>7)+1)>>1) );
    }
    
}


/******************************************************************************
  function:     std_mulgain29
  argument:     u
                k(gain)          
  return:       (u * k) >> sx
  description:  rounding off     
******************************************************************************/
int32_t std_mulgain29(int32_t u,int32_t k)
{
//varibales------------------------------------------------------------------------------
    int32_t ltemp = 0;
    int32_t xx[2] = {0};
    int32_t sx = 0;
    int32_t kx = 0;

//get value and scale--------------------------------------------------------------------
    kx = (k << 8);
    sx = (((uint32_t)k)>>24);

    QMUL3232(u,kx,&xx);

    ltemp = ((xx[1] >> sx) >> 4);
//limitation-----------------------------------------------------------------------------
    if(ltemp > 0)
    {
        return 0xFFFFFFF;
    }
    else if(ltemp < -1)
    {
        return (-0x10000000);
    }
//output---------------------------------------------------------------------------------
    else
    {
        ltemp = ( (xx[1]<<(24-sx)) + (((((uint32_t)xx[0]>>sx)>>7)+1)>>1) );
        if(ltemp > 0xFFFFFFF) {ltemp = 0xFFFFFFF;}
        return ltemp;
    }
    
}


/******************************************************************************
  function:     std_mulgain30
  argument:     u
                k(gain)          
  return:       (u * k) >> sx
  description:  rounding off     
******************************************************************************/
int32_t std_mulgain30(int32_t u,int32_t k)
{
//varibales------------------------------------------------------------------------------
    int32_t ltemp = 0;
    int32_t xx[2] = {0};
    int32_t sx = 0;
    int32_t kx = 0;

//get value and scale--------------------------------------------------------------------
    kx = (k << 8);
    sx = (((uint32_t)k)>>24);

    QMUL3232(u,kx,&xx);

    ltemp = ((xx[1] >> sx) >> 5);
//limitation-----------------------------------------------------------------------------
    if(ltemp > 0)
    {
        return 0x1FFFFFFF;
    }
    else if(ltemp < -1)
    {
        return (-0x20000000);
    }
//output---------------------------------------------------------------------------------
    else
    {
        ltemp = ( (xx[1]<<(24-sx)) + (((((uint32_t)xx[0]>>sx)>>7)+1)>>1) );
        if(ltemp > 0x1FFFFFFF) {ltemp = 0x1FFFFFFF;}
        return ltemp;
    }
    
}

/******************************************************************************
  function:     std_mulgain32
  argument:     u
                k(gain)          
  return:       (u * k) >> sx
  description:  rounding off     
******************************************************************************/
int32_t std_mulgain32(int32_t u,int32_t k)
{
//varibales------------------------------------------------------------------------------
    int32_t ltemp = 0;
    int32_t xx[2] = {0};
    int32_t sx = 0;
    int32_t kx = 0;

//get value and scale--------------------------------------------------------------------
    kx = (k << 8);
    sx = (((uint32_t)k)>>24);

    QMUL3232(u,kx,&xx);

    ltemp = ((xx[1] >> sx) >> 7);
//limitation-----------------------------------------------------------------------------
    if(ltemp > 0)
    {
        return 0x7FFFFFFF;
    }
    else if(ltemp < -1)
    {
        return (0x80000000);
    }
//output---------------------------------------------------------------------------------
    else
    {
        ltemp = ( (xx[1]<<(24-sx)) + (((((uint32_t)xx[0]>>sx)>>7)+1)>>1) );
        if((xx[1] > 0) && (ltemp < 0)) {ltemp = 0x7FFFFFFF;}
        return ltemp;
    }
    
}

/******************************************************************************
  function:     std_mulgain_nolim
  argument:     u
                k(gain)          
  return:       (u * k) >> sx
  description:  rounding off     
******************************************************************************/
int32_t std_mulgain_nolim(int32_t u,int32_t k)
{

//varibales------------------------------------------------------------------------------
    int32_t xx[2] = {0};
    int32_t sx = 0;
    int32_t kx = 0;

//get value and scale--------------------------------------------------------------------
    kx = (k << 8);
    sx = (((uint32_t)k)>>24);

    QMUL3232(u,kx,&xx);

    return( (xx[1]<<(24-sx)) + (((((uint32_t)xx[0]>>sx)>>7)+1)>>1) );

}

/******************************************************************************
  function:     std_integral
  argument:     u
                k(gain)  
                output iu=iu+(kx*u)
  return:       iu=iu+(kx*u); rv=((iu[1]+1)>>1)
  description:  rounding off      
******************************************************************************/
int32_t std_integral(int32_t u , int32_t k , int32_t iu[2])
{
    int32_t x;
    int32_t xx[2]= {0};
    int32_t sx;
    int32_t kx;
    int32_t carry;

    //multiplication
    kx = (k << 8);
    sx = (((uint32_t)k >> 24));
    QMUL3232(u , kx , xx);
    x = xx[1] >> sx;

    //limitation
    if(x > 0)
    {
        iu[1] = iu[1] + (int32_t)0x02000000;
    }
    else if (x < -1)
    {
        iu[1] = iu[1] - (int32_t)0x02000000;
    }
    else
    {
        //xx[0] SAL(32 - sx -7) to calculate carry bit
        //iu[0]:decimal part
        //iu[1]:integer part
        carry = ((uint32_t)(iu[0] + (xx[0] << (25 - sx))) < ((uint32_t)iu[0]));
        iu[0] = iu[0] + (xx[0] << (25 - sx));
        iu[1] = iu[1] + (xx[1] << (25 - sx)) + (((uint32_t)xx[0]>>sx)>>7) + carry;
    }

    //limitation for integral
    if(iu[1] >= (int32_t)0x02000000)
    {
        iu[0] = 0;
        iu[1] = 0x02000000;
    }
    else if (iu[1] < (int32_t)-0x02000000)
    {
        iu[0] = 0;
        iu[1] = -0x02000000; 
    }

    //rounding-off
    return ((iu[1] + 1) >> 1);

}

/******************************************************************************
  function:     std_integral_lim
  argument:     u
                k(gain)  
                output iu=iu+(kx*u)
  return:       iu=iu+(kx*u); rv=((iu[1]+1)>>1)
  description:  rounding off     
******************************************************************************/
int32_t std_integral_lim(int32_t u , int32_t k , int32_t iu[2],int32_t ulim,int32_t llim)
{
    int32_t x;
    int32_t xx[2] = {0};
    int32_t sx;
    int32_t kx;
    int32_t carry;

    //multiplication
    kx = (k << 8);
    sx = (((uint32_t)k >> 24));
    QMUL3232(u , kx , xx);
    x = xx[1] >> sx;

    //limitation
    if(x > 0)
    {
        iu[1] = iu[1] + (uint32_t)0x2000000;
    }
    else if (x < -1)
    {
        iu[1] = iu[1] - (uint32_t)0x2000000;
    }
    else
    {
        //xx[0] SAL(32 - sx -7) to calculate carry bit
        //iu[0]:decimal part
        //iu[1]:integer part
        carry = ((uint32_t)(iu[0] + (xx[0] << (25 - x))) < ((uint32_t)iu[0]));
        iu[0] = iu[0] + (xx[0] << (25 - x));
        iu[1] = iu[1] + (xx[1]<<(25-sx)) + (((uint32_t)xx[0]>>sx)>>7) + carry;
    }

    //limitation for integral
    if(iu[1] >= (int32_t)ulim)
    {
        iu[0] = 0;
        iu[1] = ulim;
    }
    else if (iu[1] < (int32_t)llim)
    {
        iu[0] = 0;
        iu[1] = llim; 
    }

    //rounding-off
    return ((iu[1] + 1) >> 1);
}


int32_t std_ksgain2u32(int32_t input)
{
	int32_t kx;
	int32_t sx;

	kx = (((int32_t)input << 8) >> 8);
	sx = ((int32_t)input >> 24);
	
	return kx >> sx;
}


int32_t std_pfbkxremnolim(int32_t u,int32_t k,int32_t *pfbrem)
{

    int32_t	x;
    int32_t	xx[2];
    int32_t	kx = (k<<8);
    int32_t	sx = ((int32_t)k)>>24;
    int32_t	remx = *pfbrem;


    QMUL3232( u, kx, xx );

    if( sx <= 24 )//sx <= 24
    {
        x = (xx[1]<<(24-sx)) + ((((uint32_t)xx[0])>>sx)>>8);
        remx = remx + (((uint32_t)xx[0]<<(24-sx))>>8);
    }
    else //sx > 24
    {
        x = xx[1]>>(sx-24);
        //56 = 32 + 32 - 8
        remx = remx + (((uint32_t)xx[1]<<(56-sx))>>8) + (((((uint32_t)xx[0]>>(sx-24))>>7)+1)>>1);
    }

    if( remx >= (int32_t)0x00800000 )
    {
        x = x + 1;
        remx = remx - (int32_t)0x00800000;
        remx = remx - (int32_t)0x00800000;
    }

    *pfbrem = remx;
    return( x );

}


/*-----------------------------------[GAIN SWITCH]-------------------------------------*/

int32_t std_gsgaindelta(int32_t prev_gn , int32_t next_gn , uint16_t sm_time , int32_t sys_ns)
{

    int32_t s;
    int32_t sft;
    int32_t wrk;

    //get delta sx
    sft = ((prev_gn >> 24) - (next_gn >> 24));

    //transfer into same scale(small)
    if(sft < 0)
    {
        s = (prev_gn >> 24); //get primitive scale
        wrk = QABS((prev_gn & 0x00FFFFFF) - ((next_gn & 0x00FFFFFF) >> (-sft)));
    }
    else 
    {
        s = (next_gn >> 24);//get primitive scale
        wrk = QABS(((prev_gn & 0x00FFFFFF) >> sft) - (next_gn & 0x00FFFFFF));
    }


    if(sm_time == 0)
    {

        wrk = std_pcalkxgain(wrk, 1, 1, &s,24);
    }
    else 
    {
        wrk = std_pcalkxgain(wrk, sys_ns, sm_time*1000000, &s,24);
    }

    return wrk;

}

int32_t std_gslaufilter(int32_t src_gn , int32_t dst_gn , int32_t delta_gn)
{
    int32_t sft = 0 , sx = 0 , sdx = 0;
    int32_t wrk = 0 , wrk_src = 0 , kx = 0;
    int32_t rt_gain = 0;


    if((src_gn == dst_gn) || (delta_gn == 0))
    {
        rt_gain = dst_gn;
    }
    else 
    {
        sx  = src_gn >> 24;
        sdx = dst_gn >> 24;
        sft = ((src_gn >> 24) - (delta_gn >> 24));

        //get small scale
        if(sft <= 0)
        {
            wrk = ((delta_gn & 0x00FFFFFF) >> (-sft));
        }
        else 
        {
            wrk_src = ((src_gn & 0x00FFFFFF) >> sft);
            sx = (delta_gn >> 24);
            src_gn = ((sx << 24) | wrk_src);
            wrk = delta_gn & 0x00FFFFFF;
        }

        if(wrk == 0) wrk = 1;

        if((sx < sdx) || ((sx == sdx) && (src_gn > dst_gn)))
        {

            kx = ((src_gn & 0x00FFFFFF) - wrk);
            
            if((kx < 0x400000) && (sx < sdx))
            {
                kx <<= 1;
                sx += 1;
            }

            rt_gain = ((sx << 24) | kx);
            
            if( ((sx == sdx) && (rt_gain <= dst_gn)) || (kx <= 0))
            {
                rt_gain = dst_gn;
            }

        }
        else 
        {
            kx = ((src_gn & 0x00FFFFFF) + wrk);

            if(kx > 0x7FFFFF)
            {
                kx >>= 1;
                sx -= 1;
            }

            rt_gain = ((sx << 24) | kx);

            if( ((sx == sdx) && (rt_gain >= dst_gn)) || (sx < sdx))
            {
                rt_gain = dst_gn;
            }

        }

    }

    return rt_gain;

}


