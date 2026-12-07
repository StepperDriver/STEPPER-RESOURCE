#include "std_filter.h"
#include "std_vfloat.h"
#include "hal_interface.h"
#include "inter_memory_list.h"
#include "sev_fram_operate.h"
#include "app_servo_object.h"

int16_t std_slope_init(struct slope_filter *m_slope)
{

	m_slope->dz_i = 0;
	m_slope->dz_r = 0;
	m_slope->out  = 0;
	m_slope->rem  = 0;
	m_slope->shlx = 0;


	return SERVO_OK;

}

int16_t std_slope_update(uint32_t m_acc,uint32_t m_fre,struct slope_filter *m_slope)
{
	
	m_slope->dz_i = m_acc/m_fre;
	m_slope->dz_r = std_divua((m_acc%m_fre),m_fre,24);
	

	return SERVO_OK;
}

int32_t std_slope_filter(int32_t u,struct slope_filter *m_slope)
{
	int32_t ulim,llim;
	int32_t ltmp;

	if((m_slope->dz_i == 0) && (m_slope->dz_r == 0))
	{
		m_slope->out = u;
	}
	
	if(m_slope->out != u)
	{
		m_slope->rem += m_slope->dz_r;
		ltmp = ((m_slope->rem) >> 24);
		m_slope->rem -= (ltmp << 24);
		ulim = m_slope->out + m_slope->dz_i + ltmp;
		llim = m_slope->out - m_slope->dz_i - ltmp;

		m_slope->out = QSATLMT(u,ulim,llim);
	}
	else 
	{
		//clear the remainder
		m_slope->rem = 0;
		m_slope->out = u;
	}

	return m_slope->out;
	
}


/*---------------------------------[PCMD FILTER MODULE]-------------------------------------*/
//rv=z*kf, z=z+pcmdin-rv
int32_t std_pcmd_filter1(int32_t pcmdin,int32_t kf,int32_t *z)
{
	int32_t x;
	int32_t xx[2];
	//parameters check
	if(0 == kf)
	{
		*z = 0;
		return pcmdin;
	}
	
	//accumulation all pcmd
	*z = *z + pcmdin;

	QMUL3232((*z),kf,xx);
	x = (xx[1] << 8) + (((((uint32_t)xx[0]) >> 23) + 1) >> 1);

	if((x == 0) && ((*z) != 0))
	{
		x = ((*z) > 0)?(1):(-1);
	}

	//dec
	*z = *z - x;

	return (x);

}	

int32_t std_pcmd_filter2(int32_t pcmdin,int32_t kf[2],int32_t z[2])
{
	int32_t wk1;
	int32_t x;
	int32_t xx[2];
	int32_t kx,sx;

	//parameters check
	if(kf[0] == 0)
	{
		z[0] = 0;
		z[1] = 0;
		return pcmdin;
	}
	
	//add
	z[0] = z[0] + pcmdin;
	
	//lpf
	wk1 = z[0] - z[1];
	QMUL3232(wk1, kf[0], xx);
	x = (xx[1]<<8) + (((((uint32_t)xx[0])>>23)+1)>>1);
	if((x == 0) && (z[0] != z[1]))
	{
		x = (z[0]>z[1]) - (z[0]<z[1]);
	}
	z[1] = z[1] + x;
	
	//intergal dec
	kx = (kf[1] << 8);
	sx = (((uint32_t)kf[1])>>24);
	QMUL3232(z[1], kx, xx);
	x = (xx[1]<<(24-sx)) + (((((uint32_t)xx[0]>>sx)>>7)+1)>>1);
	if( (x==0) && (z[0]!=0) )
	{
		x = (z[0] > 0)? 1 : -1;
	}
	z[0] = z[0] - x;

	return( x );

}


int32_t	std_pcmd_nxfil2( int32_t pcmdin, int32_t kf[3], int32_t z[3] )
{
	int32_t	x,rv;
	int32_t	xx[2];
	int32_t	kx,sx;

	//parameters check
	if( kf[0] == 0 )
	{
		z[0] = z[1] = z[2] = 0;
		return( pcmdin );
	}

	z[0] = z[0] + pcmdin;

	QMUL3232( (z[0]-z[1]), kf[0], xx );
	x = (xx[1]<<8) + (((((uint32_t)xx[0])>>23)+1)>>1);
	if( (x==0) && (z[1]!=z[0]) )
	{
		x = (z[0]>z[1]) - (z[0]<z[1]);
	}
	z[1] = z[1] + x;


	kx = (kf[1]<<8);
	sx = (((uint32_t)kf[1])>>24);
	QMUL3232( z[1], kx, xx );
	x = (xx[1]<<(24-sx)) + (((((uint32_t)xx[0]>>sx)>>7)+1)>>1);
	if( (x==0) && (z[0]!=0) )
	{
		x = (z[0] > 0)? 1 : -1;
	}
	z[0] = z[0] - x;


	QMUL3232( z[1], kf[2], xx );
	x  = z[1] - ((xx[1]<<8) + (((((uint32_t)xx[0])>>23)+1)>>1));
	rv = pcmdin - (x - z[2]);
	z[2] = x;

	return( rv );

}


/*---------------------------------[BASIC FILTER MODULE]-------------------------------------*/
int32_t std_ramp_filter(int32_t u,int32_t z,int32_t dz)
{
    int32_t ulim ,llim;
    int32_t out;

    ulim = z + dz;
    llim = z - dz;

    out = QSATLMT(u,ulim,llim);

    return out;

}
/******************************************************************************
  function:     std_lowpass_filter1
  argument:     u: input
                k: filter coefficient[Q24] 
                x: last output
  return:       out = x + (((u - x) * k) >> 24) (zero-hold)
  description:  rounding-off     
******************************************************************************/
int32_t std_lowpass_filter1(int32_t u,int32_t k,int32_t x)
{
    int32_t ltemp;
    int32_t xx[2];
    
    //check coeddicient
    if(0 == k)
    {
        return (u);
    }

    //filter calculate
    QMUL3232((u-x),k,xx);
    ltemp = (xx[1] << 8) + (((((uint32_t)xx[0]) >> 23) + 1 ) >> 1);

    //steady-state error handle
    if(0 == ltemp)
    {
        return (x + ((u-x) > 0) - ((u-x) < 0));
    }
    else
    {
        return x + ltemp;
    }
    
}

/******************************************************************************
  function:     std_highpass_filter1
  argument:     u: input
                k: filter coefficient[Q24] 
                x: last output
  return:       temp = temp + (((u - temp) * k) >> 24) (zero-hold)
                output = u - temp;
  description:  rounding-off     
******************************************************************************/
int32_t std_highpass_filter1(int32_t u,int32_t k,int32_t *z)
{
    int32_t ltemp;
    int32_t xx[2];

    if(0 == k)
    {
        *z = 0;
        return (u);
    }

    //low pass filter calculate
    QMUL3232((u-(*z)),k,xx);
    ltemp = (xx[1] << 8) + (((((uint32_t)xx[0]) >> 23) + 1 ) >> 1);

    //steady-state error handle
    if(0 == ltemp)
    {
        *z = ((*z) + ((u-(*z)) > 0) - ((u-(*z)) < 0));
    }
    else
    {
        *z = (*z) + ltemp;
    }

    //in - lowpass
    return (u - (*z));
}

/******************************************************************************
  function:     std_lowpass_filter2
  argument:     u: input
                k: filter coefficient[Q24] 
                z: store
  return:       rv=(z[2]>>1); z[]=f(u,k[],z[]);
  description:  rounding-off     
******************************************************************************/
int32_t std_lowpass_filter2(int32_t u,int32_t k[2],int32_t z[3])
{
	int32_t wk1;
	int32_t wk2;
	int32_t xx[2];
	int32_t kx,sx;
	int32_t carry;
	
	if(k[0] == 0)
	{
		z[0] = 0;
		z[1] = 0;
		z[2] = 0;

		return u;
	}
	
	//lpf z[2] round-off
	wk1 = u - ((z[2] + 1) >> 1) - z[0];
	QMUL3232(wk1, k[0], xx);
	wk2 = (xx[1]<<8) + (((((uint32_t)xx[0])>>23)+1)>>1);
	if( wk2 == 0 )
	{
		z[0] = z[0] + (wk1>0) - (wk1<0);
	}
	else
	{
		z[0] = z[0] + wk2;
	}
	
	//intergal
	kx = (k[1]<<8);
	sx = (((uint32_t)k[1])>>24);
	QMUL3232(z[0], kx, xx);
	carry = ( (uint32_t)(z[1]+(xx[0]<<(25-sx))) < (uint32_t)z[1] );
	z[1] = z[1] + (xx[0]<<(25-sx));
	z[2] = z[2] + (xx[1]<<(25-sx)) + (((uint32_t)xx[0]>>sx)>>7) + carry;
	
	//round-off
	return ((z[2] + 1) >> 1);
}


int32_t std_notch_filter1(int32_t u,int32_t k[3],int32_t z[3])
{
	int32_t xx[2];
	int32_t wk1,wk2;
	int32_t kx;
	int32_t sx;
	int32_t carry;
	//check
	if(k[0] == 0)
	{
		z[0] = z[1] = z[2] = 0;
		return 0;
	}
	
	//1/(1+s)
	wk1 = u - ((z[2] + 1) >> 1) - z[0];
	QMUL3232(wk1, k[0],xx);
	wk2 = (xx[1]<<8) + (((((uint32_t)xx[0])>>23)+1)>>1);
	if( wk2==0 )
	{
		z[0] = z[0] + (wk1>0) - (wk1<0);
	}
	else
	{
		z[0] = z[0] + wk2;
	}
	
	//intergal
	kx = (k[1]<<8);
	sx = (((uint32_t)k[1])>>24);
	QMUL3232( z[0], kx, xx );
	carry = ( (uint32_t)(z[1]+(xx[0]<<(25-sx))) < (uint32_t)z[1] );
	z[1] = z[1] + (xx[0]<<(25-sx));//remander
	z[2] = z[2] + (xx[1]<<(25-sx)) + (((uint32_t)xx[0]>>sx)>>7) + carry; //25 = 32 -8 +1
	
/*
	//gain
	QMUL3232(z[0],k[2],xx);
	wk2 = (xx[1]<<8) + (((((uint32_t)xx[0])>>23)+1)>>1); //8 = 32-24
	
	//output = (u - (z[0] - kf*z[0])); 
	return (u - z[0] + wk2);
*/



	wk1 = ((z[2]+1) >> 1);//round-off
	QMUL3232((u-wk1-z[0]),k[2],xx);

	wk2 = (xx[1]<<8) + (((((uint32_t)xx[0])>>23)+1)>>1) + wk1; //8 = 32-24
	
	return wk2;

}

int32_t std_notch_filter2(int32_t u,int32_t k[3],int32_t z[3])
{
	int32_t xx[2];
	int32_t wk1,wk2;
	int32_t kx;
	int32_t sx;
	int32_t carry;
	//check
	if(k[0] == 0)
	{
		z[0] = z[1] = z[2] = 0;
		return 0;
	}
	
	//1/(1+s)
	wk1 = u - ((z[2] + 1) >> 1) - z[0];
	QMUL3232(wk1, k[0],xx);
	wk2 = (xx[1]<<8) + (((((uint32_t)xx[0])>>23)+1)>>1);
	if( wk2==0 )
	{
		z[0] = z[0] + (wk1>0) - (wk1<0);
	}
	else
	{
		z[0] = z[0] + wk2;
	}
	
	//intergal
	kx = (k[1]<<8);
	sx = (((uint32_t)k[1])>>24);
	QMUL3232( z[0], kx, xx );
	carry = ( (uint32_t)(z[1]+(xx[0]<<(25-sx))) < (uint32_t)z[1] );
	z[1] = z[1] + (xx[0]<<(25-sx));//remander
	z[2] = z[2] + (xx[1]<<(25-sx)) + (((uint32_t)xx[0]>>sx)>>7) + carry; //25 = 32 -8 +1
	

	//gain
	QMUL3232(z[0],k[2],xx);
	wk2 = (xx[1]<<8) + (((((uint32_t)xx[0])>>23)+1)>>1); //8 = 32-24
	
	//output = (u - (z[0] - kf*z[0])); 
	return (u - z[0] + wk2);
/*


	wk1 = ((z[2]+1) >> 1);//round-off
	QMUL3232((u-wk1-z[0]),k[2],xx);

	wk2 = (xx[1]<<8) + (((((uint32_t)xx[0])>>23)+1)>>1) + wk1; //8 = 32-24
	
	return wk2;
*/
}

int32_t std_diff_filter2(int32_t u,int32_t k[3],int32_t z[3])
{
	int32_t wk1;
	int32_t wk2;
	int32_t xx[2];
	int32_t kx,sx;
	int32_t carry;
    int32_t dFilo;
	
	if(k[0] == 0)
	{
		z[0] = 0;
		z[1] = 0;
		z[2] = 0;

		return u;
	}
	
	//lpf z[2] round-off
	wk1 = u - ((z[2] + 1) >> 1) - z[0];
	QMUL3232(wk1, k[0], xx);
	wk2 = (xx[1]<<8) + (((((uint32_t)xx[0])>>23)+1)>>1);
	if( wk2 == 0 )
	{
		z[0] = z[0] + (wk1>0) - (wk1<0);
	}
	else
	{
		z[0] = z[0] + wk2;
	}

    //gain
    dFilo = std_mulgain32(z[0],k[2]);
	
	//intergal
	kx = (k[1]<<8);
	sx = (((uint32_t)k[1])>>24);
	QMUL3232(z[0], kx, xx);
	carry = ( (uint32_t)(z[1]+(xx[0]<<(25-sx))) < (uint32_t)z[1] );
	z[1] = z[1] + (xx[0]<<(25-sx));
	z[2] = z[2] + (xx[1]<<(25-sx)) + (((uint32_t)xx[0]>>sx)>>7) + carry;
	
	//round-off
	return (dFilo);
}

#define POS_WRAP_LIMIT  (100000000)
int32_t std_posdiff_filter2(int32_t *pos_ref,int32_t pos_delta,int32_t k[3],int32_t z[3])
{

    (*pos_ref) += pos_delta;

    if ((*pos_ref) > POS_WRAP_LIMIT)
    {
        (*pos_ref) -= POS_WRAP_LIMIT;
        z[2] -= (POS_WRAP_LIMIT * 2);
    }
    else if ((*pos_ref) < -POS_WRAP_LIMIT)
    {
        (*pos_ref) += POS_WRAP_LIMIT;
        z[2] += (POS_WRAP_LIMIT * 2);
    }

    return std_diff_filter2((*pos_ref), k, z);
}


int32_t std_pcalrampdelta(int32_t tf,int32_t ts,int32_t max)
{
    int64_t lltemp;

    //ramp module coefficuent
    lltemp = (int64_t)((int64_t)tf * (int64_t)1000000);
    lltemp = (int64_t)((int64_t)ts * (int64_t)max)/lltemp;
    lltemp = QSATLMT(lltemp,max,0);

    return lltemp;

}

int32_t std_pcalklpf1gain(int32_t tf,int32_t ts,int32_t sel)
{   
    int32_t kx;
    int32_t ax;
    int32_t bx;
    uint32_t xx[2];

    if((tf == 0) || (ts == 0))
    {
        return 0;
    }
/*-------------------------------------------------------------------------------------*/
/*				  ts																   */
/*		kf =  ---------- * (2^24)													   */
/*				ts + tf																   */
/*-------------------------------------------------------------------------------------*/
	if((sel & 0x00F) == 0x00F)
	{
        ax = ts;
        bx = ts+tf;

    }
/*-------------------------------------------------------------------------------------*/
/*		unit: fre[0.1Hz] && sampling[us]					         				   */
/*-------------------------------------------------------------------------------------*/
/*																					   */
/*					(hz*ts)*(2^24)													   */
/*		kf = ---------------------------  ,  (10^7/(2*pai)) = 1591549.431			   */
/*			  (hz*ts) + (10^7/(2*pai))												   */
/*																		     		   */
/*		Ts= 125us : Max.Frequency = 2^32 /  125 / 10 = 3435973.837 Hz				   */
/*		Ts=1000us : Max.Frequency = 2^32 / 1000 / 10 =  429496.729 Hz				   */
/*		Min( kf ) = ((hz*ts) / 1591549) * 2^24 = 10.5414 * (hz*ts) = 10.5414		   */
/*																		     		   */
/*-------------------------------------------------------------------------------------*/
	else if ((sel & 0x0F0) == 0x0F0)
	{
        QMULU32U32(ts,tf,xx);
        if(xx[1] > 0) {return 0;}
        if (xx[0] > 0x10000000)
        {
            ax = xx[0] >> 2;
            bx = ax + 397887;
        }
        else
        {
            ax = xx[0] << 2;
            bx = ax + 6366198;
        }
    }
/*-------------------------------------------------------------------------------------*/
/*		unit: fre[0.1Hz] && sampling[ns]					         				   */
/*-------------------------------------------------------------------------------------*/
/*																					   */
/*					(hz*ts)*(2^24)													   */
/*		kf = ---------------------------  ,  (10^10/(2*pai)) = 1591549431			   */
/*			  (hz*ts) + (10^10/(2*pai))												   */
/*																		     		   */
/*		Ts= 125us : Max.Frequency = 2^40 /  125000 / 10 = 879609.302 Hz			       */
/*		Ts= 62.5us : Max.Frequency = 2^40 /  62500 / 10 = 1759218.604Hz			       */
/*		Min( kf ) = ((hz*ts) / 1591549431) * 2^24 = 0.0105414 * (hz*ts)      	       */
/*																		     		   */
/*-------------------------------------------------------------------------------------*/
	else if( ts >= 1000 )					/*[0.1Hz] &&[ns]					       */
	{
		QMULU32U32( ts, tf, xx );			/* xx[] = hz*ts							   */
		if( xx[1] > 0xFF ){ return( 0 );}	/* if( (hz*ts) >= 2^40 ){ kf = 0;}		   */
		bx = (1591549431 >> 2);				/* bx = (0x5EDD1DF7>>2) = 0x17B7477D	   */
		if(      xx[1] > 0x0F ){ ax = (xx[0]>>10) + (xx[1]<<22); bx = ax + (bx>>8);}
		else if( xx[1] > 0x00 ){ ax = (xx[0]>> 6) + (xx[1]<<26); bx = ax + (bx>>4);}
		else                   { ax = (xx[0]>> 2)              ; bx = ax + (bx>>0);}
	}
	else
	{
        return 0;
	}

    kx = std_divub(ax,bx,24);

    return kx;
    
}

/* [0.1Hz]						*/
/* [0.001]						*/
/* [us/ns] (Y=0:us, Y=F:ns)		*/
/* [X:not used, Y=us/ns sel.]	*/
int32_t std_pcalklpf2gain(int32_t hz,int32_t dx,int32_t ts,int32_t kf[2],int32_t sel)
{
	int32_t sx;
	int32_t ax,as;
	int32_t bx,bs;
	int32_t kx[2];
	//us/ns
	int32_t kunit = ((sel & 0xF0) == 0)?1:1000;

	//param check
	if((hz == 0) || (ts == 0))
	{
		kf[0] = kf[1] = 0;

		return SERVO_NG;
	}

	//check
	if(dx < 50) {dx = 50;}
	if(dx > 10000) {dx = 10000;}
/*----------------------------------------------------------------------------------*/
/*		first lpf : ts:[us], hz:[0.1Hz]												*/
/*----------------------------------------------------------------------------------*/
/*					  ts	                        ts*hz							*/
/*		  kf[0] = --------- * 2^24 = ---------------------------- * 2^24			*/
/*				 	ts + tx            ts*hz + (10^10/(4*pai*dx))					*/
/*----------------------------------------------------------------------------------*/
	as = bs = 0;
	ax = std_pcalkxmulx(ts,hz,dx,&as) >> 1;
	bx = std_pcalkxmulx(kunit,795774715,1,&bs) >> 1;
	if(as > bs) {ax = ax >> (as - bs);}
	if(bs > as) {bx = bx >> (bs - as);}
	kx[0] = std_divub(ax,(ax + bx),24);

/*----------------------------------------------------------------------------------*/
/*		intergal : ts:[us], hz:[0.1Hz],												*/
/*----------------------------------------------------------------------------------*/
/*				 		2*pai*hz*ts		  2*pai*hz*ts		  hz*ts					*/
/*		 kf[1] = --------------------- = -------------- = ----------------			*/
/*					2*(dx/1000)*(10^7)	   2*dx*10^4	   dx*3183.09886			*/
/*----------------------------------------------------------------------------------*/
	as = bs = 0;
	ax = std_pcalkxmulx(ts,hz,100000,&as);
	bx = std_pcalkxmulx(kunit,dx,318309886,&bs);
	sx = as - bs;
	kx[1] = std_divuxb(ax, bx,&sx,23);

	if( (sx-24) > 31 ){ kx[1] = 0; sx = 24;}
	else if( sx > 24 ){ kx[1] = (kx[1]>>(sx-24)); sx = 24;}
	if( kx[1] == 0   ){ kx[1] = 1;}	/* Min(kx)= 0.527 = 0 --> 1 (ts>1us)	*/
	kx[1] = kx[1] + (sx<<24);		/* kx[1] = {kx,sx}						*/

	kf[0] = kx[0];
	kf[1] = kx[1];


	return SERVO_OK;
}


int32_t std_pcalkdiffgain(int32_t hz,int32_t dx,int32_t ts,int32_t kf[3],int32_t sel)
{
    int32_t kkf[2] = {0};
    int32_t kkf3 = 0;
    int32_t scal = (sel & 0xF0)?1000000000:1000000;

    //lpf2
    std_pcalklpf2gain( hz, dx, ts, kkf, sel);

    kkf3 = std_scalkskxkx(kkf[1],scal,ts, NULL,24);


    kf[0] = kkf[0];
    kf[1] = kkf[1];
    kf[2] = kkf3;


    return SERVO_OK;
}

//hz:0.1hz
//qx:0.001 = normal is 1/(2*kesi) || kesi
//qx:qx bigger wide smaller,
//gm:0.001 = 10^(Mdb/20)
//ts:us/ns
int32_t std_pcalknf2gain(int32_t hz,int32_t qx,int32_t gm,int32_t ts,int32_t kf[3],int32_t sel)
{
	
	int32_t xx[2];
	int32_t kx[3];
	int32_t sx;
	int32_t ax,as;
	int32_t bx,bs;
	int32_t qxshl = 0;
	int32_t kunit = ((sel&0xF0) == 0)?1:1000;

	if((ts == 0) || (hz == 0) || ((sel & 0xF0)&&(ts < 1000)))
	{
		kf[0] = kf[1] = kf[2] = 0;

		return SERVO_NG;
	}
	
	//get Qx
	if((sel&0x0F) == 0x00)
	{
		//QX
		if(qx < 50){qx = 50;}
		if(qx > 10000) {qx = 10000;}

		qxshl = 0;
	}
	else 
	{
		//kesi
		if(qx < 50){qx = 50;}
		if(qx > 10000) {qx = 10000;}
		
		//(500000 << 12) / (2 * kesi)
		qx = (uint32_t)0x7A120000/qx;
		qxshl = 12;
	}

	if(gm > 10000) {gm = 10000;}//max = 10
	

	//calculate k        *: qx = 1/(2*kesi)
/*--------------------------------------------------------------------------------------------------*/
/*		 ts:[us], hz:[0.1Hz]												*/
/*--------------------------------------------------------------------------------------------------*/
/*							ts*hz							 ts*hz							*/
/*		  kf[0] = -------------------------- * 2^24 = ------------------------ * 2^24		*/
/*				 	ts*hz + qx*10^4/(2*pai)			  ts*hz + qx*1591.549431				*/
/*--------------------------------------------------------------------------------------------------*/
	as = 0;bs = qxshl;
	ax = std_pcalkxmulx(ts,hz,100000,&as) >> 1;
	bx = std_pcalkxmulx(kunit,qx,159154943,&bs) >> 1;
	if( as > bs ){ ax = ax >> (as - bs);}		/* Min(ax) = 1us * 1[0.1Hz] * 100000 = 100000	*/
	if( bs > as ){ bx = bx >> (bs - as);}		/* Max(bx) = 159154943*10000 = 1591549430000	*/
	kx[0] = std_divub(ax, (ax + bx), 24);

/*--------------------------------------------------------------------------------------------------*/
/*		ts[us], hz:[0.1Hz]																			*/
/*--------------------------------------------------------------------------------------------------*/
/*				 qx*2*pai*ts*hz	  qx*ts*hz															*/
/*		kf[1] = ---------------- = ------------														*/
/*				1000*10^6*10      1591549431														*/
/*--------------------------------------------------------------------------------------------------*/
	as = qxshl;bs = 0;
	ax = std_pcalkxmulx(ts, hz, qx,&as);
	bx = std_pcalkxmulx(kunit, 1, 1591549431, &bs);
	sx = as-bs;										/* kx[1] = (ax/bx)*2^sx							*/
	kx[1] = std_divuxb(ax,bx, &sx, 23);				/* Min(kx[1]) = 50/(1591549431)*2^24 = 0.527 	*/		

	if( (sx-24) > 31 ){ kx[1] = 0; sx = 24;}
	else if( sx > 24 ){ kx[1] = (kx[1]>>(sx-24)); sx = 24;}
	if( kx[1] == 0   ){ kx[1] = 1;}	/* Min(kx)= 0.527 = 0 --> 1 (ts>1us)	*/
	kx[1] = kx[1] + (sx<<24);		/* kx[1] = {kx,sx}						*/

/*--------------------------------------------------------------------------------------------------*/
/*				    (gm)			kn*(2^16)*(2^40)/1000	 kn*(2^16)*1099511628					*/
/*		  kf[2] = ------ * 2^24 = ----------------------- = ----------------------					*/
/*					1000				2^32						2^32							*/
/*--------------------------------------------------------------------------------------------------*/
	QMUL3232((gm<<16), 1099511628, (uint32_t*)xx );
	kx[2] = xx[1];

	kf[0] = kx[0];
	kf[1] = kx[1];
	kf[2] = kx[2];

	return SERVO_OK;

}


int32_t move_average_filter(mafilter_t *m_fil,int32_t *m_in,int32_t *m_buf,int32_t *m_num)
{
    int32_t subx;
    int32_t outx;
    int32_t allx;

    //num check
    if(*m_num <= 1)
    {
        m_fil->zcntx = ((*m_in) != 0)?(1):(0);
        return (*m_in);
    }

    //moving average filter
    subx = m_fil->ksub * m_buf[m_fil->index];
    m_buf[m_fil->index++] = *m_in;

    //reset coefficient
    if(m_fil->index >= (*m_num))
    {
        m_fil->ksub  = 1;
        m_fil->index = 0;
    }

    //moving average
    m_fil->sumx = m_fil->sumx - subx + (*m_in);
    allx = m_fil->sumx + m_fil->remx;
    outx = allx/(*m_num);
    m_fil->remx = allx - outx * (*m_num);
    
    if((*m_in) != 0)
    {
        m_fil->zcntx = (uint16_t)(*m_num);
    }
    else if (m_fil->zcntx > 0)
    {
        --m_fil->zcntx;
    }

    return (outx);
}


/**
 * @brief This function initialize the ringbuffer.
 *
 * @param m_param pointer of filter paramter structure 
 * @param m_ns tf[ns]
 */
int16_t std_filter_param_cal(filter_param_t *m_param,int32_t m_ns)
{
	switch (m_param->fil_sel)
	{
		case FIRST_ORDER_LPF:
			m_param->kf1 = std_pcalklpf1gain(m_param->fn1,m_ns,m_param->sel_lpf1);
			break;
		case SECOND_ORDER_LPF:

			std_pcalklpf2gain(m_param->fn2,m_param->qx2,m_ns,m_param->kf2,m_param->sel_lpf2);

			break;
		case NOTCH_FILTER_1:
		case NOTCH_FILTER_2:
			std_pcalknf2gain(m_param->fn_nch,m_param->qx_nch,m_param->gm_nch,m_ns, m_param->knf, m_param->sel_nf);
			break;
		case SHORT_CIRCUIT:
		default:
			break;
		}

		return SERVO_OK;
}

/*-------------------------[POSITION COMMAND FILTER MODULE]----------------------------*/
int16_t posref_filter_module_init(struct posr_filter *m_fil,void* m_pos,int16_t m_axis)
{
	pos_ctrl_t *p_pos = (pos_ctrl_t *)m_pos;
//parameters-----------------------------------------------------------------------------
    if(SERVO_ENABLE == SERVO_PARAMS_EX_MEM_EN)
    {
        //DONE:get parameters
		sev_param_read16(OBJ_MEM_2013_01_ADDR, (uint16_t *)&m_fil->param.mask.all,  m_axis);
		sev_param_read32(OBJ_MEM_2013_02_ADDR, (uint32_t *)&m_fil->param.TS,  m_axis);
		sev_param_read32(OBJ_MEM_2013_03_ADDR, (uint32_t *)&m_fil->param.smooth_time,  m_axis);
		sev_param_read32(OBJ_MEM_2013_04_ADDR, (uint32_t *)&m_fil->param.smooth_ulim,  m_axis);
		sev_param_read32(OBJ_MEM_2013_05_ADDR, (uint32_t *)&m_fil->param.maf_num,  m_axis);
		
		sev_param_read16(OBJ_MEM_2013_06_ADDR, (uint16_t *)&m_fil->param.iir_prm[0].fil_sel,  m_axis);
		sev_param_read16(OBJ_MEM_2013_07_ADDR, (uint16_t *)&m_fil->param.iir_prm[0].sel_lpf1,  m_axis);
		sev_param_read16(OBJ_MEM_2013_08_ADDR, (uint16_t *)&m_fil->param.iir_prm[0].sel_lpf2,  m_axis);
		sev_param_read16(OBJ_MEM_2013_09_ADDR, (uint16_t *)&m_fil->param.iir_prm[0].sel_nf,  m_axis);
		sev_param_read32(OBJ_MEM_2013_0A_ADDR, (uint32_t *)&m_fil->param.iir_prm[0].fn1,  m_axis);
		sev_param_read32(OBJ_MEM_2013_0B_ADDR, (uint32_t *)&m_fil->param.iir_prm[0].fn2,  m_axis);
		sev_param_read32(OBJ_MEM_2013_0C_ADDR, (uint32_t *)&m_fil->param.iir_prm[0].qx2,  m_axis);
		sev_param_read32(OBJ_MEM_2013_0D_ADDR, (uint32_t *)&m_fil->param.iir_prm[0].fn_nch,  m_axis);
		sev_param_read32(OBJ_MEM_2013_0E_ADDR, (uint32_t *)&m_fil->param.iir_prm[0].qx_nch,  m_axis);
		sev_param_read32(OBJ_MEM_2013_0F_ADDR, (uint32_t *)&m_fil->param.iir_prm[0].gm_nch,  m_axis);

		sev_param_read16(OBJ_MEM_2013_10_ADDR, (uint16_t *)&m_fil->param.iir_prm[1].fil_sel,  m_axis);
		sev_param_read16(OBJ_MEM_2013_11_ADDR, (uint16_t *)&m_fil->param.iir_prm[1].sel_lpf1,  m_axis);
		sev_param_read16(OBJ_MEM_2013_12_ADDR, (uint16_t *)&m_fil->param.iir_prm[1].sel_lpf2,  m_axis);
		sev_param_read16(OBJ_MEM_2013_13_ADDR, (uint16_t *)&m_fil->param.iir_prm[1].sel_nf,  m_axis);
		sev_param_read32(OBJ_MEM_2013_14_ADDR, (uint32_t *)&m_fil->param.iir_prm[1].fn1,  m_axis);
		sev_param_read32(OBJ_MEM_2013_15_ADDR, (uint32_t *)&m_fil->param.iir_prm[1].fn2,  m_axis);
		sev_param_read32(OBJ_MEM_2013_16_ADDR, (uint32_t *)&m_fil->param.iir_prm[1].qx2,  m_axis);
		sev_param_read32(OBJ_MEM_2013_17_ADDR, (uint32_t *)&m_fil->param.iir_prm[1].fn_nch,  m_axis);
		sev_param_read32(OBJ_MEM_2013_18_ADDR, (uint32_t *)&m_fil->param.iir_prm[1].qx_nch,  m_axis);
		sev_param_read32(OBJ_MEM_2013_19_ADDR, (uint32_t *)&m_fil->param.iir_prm[1].gm_nch,  m_axis);

		sev_param_read16(OBJ_MEM_2013_1A_ADDR, (uint16_t *)&m_fil->param.iir_prm[2].fil_sel,  m_axis);
		sev_param_read16(OBJ_MEM_2013_1B_ADDR, (uint16_t *)&m_fil->param.iir_prm[2].sel_lpf1,  m_axis);
		sev_param_read16(OBJ_MEM_2013_1C_ADDR, (uint16_t *)&m_fil->param.iir_prm[2].sel_lpf2,  m_axis);
		sev_param_read16(OBJ_MEM_2013_1D_ADDR, (uint16_t *)&m_fil->param.iir_prm[2].sel_nf,  m_axis);
		sev_param_read32(OBJ_MEM_2013_1E_ADDR, (uint32_t *)&m_fil->param.iir_prm[2].fn1,  m_axis);
		sev_param_read32(OBJ_MEM_2013_1F_ADDR, (uint32_t *)&m_fil->param.iir_prm[2].fn2,  m_axis);
		sev_param_read32(OBJ_MEM_2013_20_ADDR, (uint32_t *)&m_fil->param.iir_prm[2].qx2,  m_axis);
		sev_param_read32(OBJ_MEM_2013_21_ADDR, (uint32_t *)&m_fil->param.iir_prm[2].fn_nch,  m_axis);
		sev_param_read32(OBJ_MEM_2013_22_ADDR, (uint32_t *)&m_fil->param.iir_prm[2].qx_nch,  m_axis);
		sev_param_read32(OBJ_MEM_2013_23_ADDR, (uint32_t *)&m_fil->param.iir_prm[2].gm_nch,  m_axis);

    }
    else
    {
        //FIR
        m_fil->param.mask.all = 0;
        m_fil->param.smooth_time = 640;   //64ms
        m_fil->param.TS = 625;           //62.5us
        
        //IIR
        //filter1 initial value
        m_fil->param.iir_prm[0].fil_sel = SHORT_CIRCUIT;
		m_fil->param.iir_prm[0].sel_lpf1 = 0xF00;
		m_fil->param.iir_prm[0].sel_lpf2 = 0xF0;
		m_fil->param.iir_prm[0].sel_nf  = 0xF0;
        m_fil->param.iir_prm[0].fn1     = 2000;//200Hz
        m_fil->param.iir_prm[0].fn2     = 100;//100Hz
        m_fil->param.iir_prm[0].qx2     = 707;//0.707
        //filter2 initial value
        m_fil->param.iir_prm[1].fil_sel = SHORT_CIRCUIT;
		m_fil->param.iir_prm[1].sel_lpf1 = 0xF00;
		m_fil->param.iir_prm[1].sel_lpf2 = 0xF0;
		m_fil->param.iir_prm[1].sel_nf  = 0xF0;
        m_fil->param.iir_prm[1].fn1     = 2000;//200Hz
        m_fil->param.iir_prm[1].fn2     = 100;//100Hz
        m_fil->param.iir_prm[1].qx2     = 707;//0.707
        //filter3 initial value
        m_fil->param.iir_prm[2].fil_sel = SHORT_CIRCUIT;
		m_fil->param.iir_prm[2].sel_lpf1 = 0xF00;
		m_fil->param.iir_prm[2].sel_lpf2 = 0xF0;
		m_fil->param.iir_prm[2].sel_nf  = 0xF0;
        m_fil->param.iir_prm[2].fn1     = 2000;//200Hz
        m_fil->param.iir_prm[2].fn2     = 100;//100Hz
        m_fil->param.iir_prm[2].qx2     = 707;//0.707

    }
//calculate-----------------------------------------------------------------------------
    
	//set pos
	m_fil->param.TS = p_pos->param.TS;
	
	//fir filter
    m_fil->param.smooth_ulim = (int32_t)(((uint64_t)SERVO_PCMD_MAF_NUM * m_fil->param.TS) / 1000);
	m_fil->param.smooth_time = QSATLMT(m_fil->param.smooth_time, m_fil->param.smooth_ulim,0);
    m_fil->param.maf_num = m_fil->param.smooth_time * 1000 / m_fil->param.TS;
    if(m_fil->param.maf_num < 1)
    {
        m_fil->param.maf_num = 1;
    }


    //iir filter module coefficent
    for(uint16_t i = 0; i < SERVO_PCMD_FILTER_LEVELS;i++)
    {
        switch (m_fil->param.iir_prm[i].fil_sel)
        {
	        case FIRST_ORDER_LPF:
	            m_fil->param.iir_prm[i].kf1 = std_pcalklpf1gain(m_fil->param.iir_prm[i].fn1,\
	                                                            (m_fil->param.TS * 100),
	                                                            m_fil->param.iir_prm[i].sel_lpf1);
	            break;
	        case SECOND_ORDER_LPF:

	            std_pcalklpf2gain(m_fil->param.iir_prm[i].fn2,m_fil->param.iir_prm[i].qx2,\
	                             (m_fil->param.TS *100),m_fil->param.iir_prm[i].kf2,m_fil->param.iir_prm[i].sel_lpf2);

	            break;
			case NOTCH_FILTER_1:
			case NOTCH_FILTER_2:
				std_pcalknf2gain(m_fil->param.iir_prm[i].fn_nch,m_fil->param.iir_prm[i].qx_nch,m_fil->param.iir_prm[i].gm_nch,\
										(m_fil->param.TS * 100), m_fil->param.iir_prm[i].knf, m_fil->param.iir_prm[i].sel_nf);
				break;
	        case SHORT_CIRCUIT:
	        default:
	            break;
		}
    }
//variables------------------------------------------------------------------------------
    //FIR
    for(uint16_t i = 0;i < SERVO_PCMD_MAF_NUM;i++)
    {
        m_fil->maf_buf[i] = 0;
    }

    m_fil->maf_var.index = 0;
    m_fil->maf_var.ksub  = 0;
    m_fil->maf_var.remx  = 0;
    m_fil->maf_var.sumx  = 0;
    m_fil->maf_var.zcntx = 0;

    //IIR
    for(uint16_t i = 0;i < SERVO_PCMD_FILTER_LEVELS;i++)
    {
        m_fil->iir_var[i].in    = 0;
        m_fil->iir_var[i].out   = 0;
        m_fil->iir_var[i].x1    = 0;
        m_fil->iir_var[i].x2[0] = 0;
        m_fil->iir_var[i].x2[1] = 0;
		m_fil->iir_var[i].x2[2] = 0;
        m_fil->iir_var[i].xnch[0] = 0;
        m_fil->iir_var[i].xnch[1] = 0;
		m_fil->iir_var[i].xnch[2] = 0;
    }

//functions------------------------------------------------------------------------------

    m_fil->func.fp_posref_filter_module_init = posref_filter_module_init;
    m_fil->func.fp_posref_filter_var_init    = posref_filter_var_init;
    m_fil->func.fp_posref_filter             = posref_filter;
	m_fil->func.fp_posref_smooth             = posref_smooth;

    return SERVO_OK;
}

int16_t posref_filter_var_init(struct posr_filter *m_fil)
{

//variables------------------------------------------------------------------------------
    //FIR
    for(uint16_t i = 0;i < SERVO_PCMD_MAF_NUM;i++)
    {
        m_fil->maf_buf[i] = 0;
    }

    m_fil->maf_var.index   = 0;
    m_fil->maf_var.ksub    = 0;
    m_fil->maf_var.remx    = 0;
    m_fil->maf_var.sumx    = 0;
    m_fil->maf_var.zcntx   = 0;
    m_fil->maf_var.maf_in  = 0;					//input
	m_fil->maf_var.maf_out = 0;				//output

    //IIR
    for(uint16_t i = 0;i < SERVO_PCMD_FILTER_LEVELS;i++)
    {
        m_fil->iir_var[i].in    = 0;
        m_fil->iir_var[i].out   = 0;
        m_fil->iir_var[i].x1    = 0;
        m_fil->iir_var[i].x2[0] = 0;
        m_fil->iir_var[i].x2[1] = 0;
		m_fil->iir_var[i].x2[2] = 0;
        m_fil->iir_var[i].xnch[0] = 0;
        m_fil->iir_var[i].xnch[1] = 0;
		m_fil->iir_var[i].xnch[2] = 0;
    }
    return SERVO_OK;
}

int16_t posref_filter(struct posr_filter *m_fil , int32_t *m_in,int32_t *m_out)
{
    int32_t ltemp;

    if(0 == m_fil->param.mask.bit.IIR)
    {
        m_fil->iir_var[0].in = *m_in;

        for (uint16_t i = 0; i < SERVO_PCMD_FILTER_LEVELS; i++)
        {
            switch (m_fil->param.iir_prm[i].fil_sel)
            {
	            case SHORT_CIRCUIT:
	                m_fil->iir_var[i].out = m_fil->iir_var[i].in;
	                break;
	            case FIRST_ORDER_LPF:
	                //m_fil->iir_var[i].out = std_lowpass_filter1(m_fil->iir_var[i].in,\
	                //                                        m_fil->param.iir_prm[i].kf1,\
	                //                                        m_fil->iir_var[i].x1);
	                //m_fil->iir_var[i].x1 = m_fil->iir_var[i].out;
					m_fil->iir_var[i].out = std_pcmd_filter1(m_fil->iir_var[i].in,\
	                                                        m_fil->param.iir_prm[i].kf1,\
	                                                        &m_fil->iir_var[i].x1);
	                break;
	            case SECOND_ORDER_LPF:
	                //m_fil->iir_var[i].out = std_lowpass_filter2(m_fil->iir_var[i].in,\
	                //                                        m_fil->param.iir_prm[i].kf2,\
	                //                                        m_fil->iir_var[i].x2);
					m_fil->iir_var[i].out = std_pcmd_filter2(m_fil->iir_var[i].in,\
	                                                        m_fil->param.iir_prm[i].kf2,\
	                                                        m_fil->iir_var[i].x2);
					break;
				case NOTCH_FILTER_1:
					//m_fil->iir_var[i].out = std_notch_filter1(m_fil->iir_var[i].in,\
					//											m_fil->param.iir_prm[i].knf, 
					//											m_fil->iir_var[i].xnch);
					//break;
				case NOTCH_FILTER_2:
					//m_fil->iir_var[i].out = std_notch_filter2(m_fil->iir_var[i].in,\
					//											m_fil->param.iir_prm[i].knf, 
					//											m_fil->iir_var[i].xnch);
					m_fil->iir_var[i].out = std_pcmd_nxfil2(m_fil->iir_var[i].in,\
																m_fil->param.iir_prm[i].knf, 
																m_fil->iir_var[i].xnch);
	                break;
	            default:
	                break;
            }

            //next level filter input set
            if(i < SERVO_PCMD_FILTER_LEVELS -1)
            {
                m_fil->iir_var[i+1].in = m_fil->iir_var[i].out;
            }
        }

        ltemp =  m_fil->iir_var[(SERVO_PCMD_FILTER_LEVELS-1)].out;  
    }
    else
    {
        ltemp = *m_in;
    }
    
    *m_out = ltemp;

    return SERVO_OK;
}

int16_t posref_smooth(struct posr_filter *m_fil , int32_t *m_in,int32_t *m_out)
{

	m_fil->maf_var.maf_in = *m_in;

	if(0 == m_fil->param.mask.bit.FIR)
    {
        m_fil->maf_var.maf_out = move_average_filter(&m_fil->maf_var,&m_fil->maf_var.maf_in,\
														m_fil->maf_buf,&m_fil->param.maf_num);
    }
	else 
	{
		m_fil->maf_var.maf_out = m_fil->maf_var.maf_in;
	}

	*m_out = m_fil->maf_var.maf_out;

	return SERVO_OK;
}

/*-------------------------[VELOCITY COMMAND FILTER MODULE]----------------------------*/
int16_t velref_filter_module_init(struct  velr_filter *m_fil,const void *m_spd,int16_t m_axis)
{
//variables------------------------------------------------------------------------------
    int16_t i;
	
	vel_ctrl_t *p_spd = (vel_ctrl_t *)m_spd;
	
//parameters-----------------------------------------------------------------------------
    if(SERVO_ENABLE == SERVO_PARAMS_EX_MEM_EN)
    {
		
		sev_param_read16(OBJ_MEM_200D_01_ADDR, (uint16_t *)&m_fil->param.maskflag.all,  m_axis);
		sev_param_read32(OBJ_MEM_200D_02_ADDR, (uint32_t *)&m_fil->param.TS,  m_axis);
		sev_param_read32(OBJ_MEM_200D_03_ADDR, (uint32_t *)&m_fil->param.ramp_tf,  m_axis);
		sev_param_read32(OBJ_MEM_200D_04_ADDR, (uint32_t *)&m_fil->param.ramp_delta,  m_axis);

		sev_param_read16(OBJ_MEM_200D_05_ADDR, (uint16_t *)&m_fil->param.fil_prm[0].fil_sel,  m_axis);
		sev_param_read16(OBJ_MEM_200D_06_ADDR, (uint16_t *)&m_fil->param.fil_prm[0].sel_lpf1,  m_axis);
		sev_param_read16(OBJ_MEM_200D_07_ADDR, (uint16_t *)&m_fil->param.fil_prm[0].sel_lpf2,  m_axis);
		sev_param_read16(OBJ_MEM_200D_08_ADDR, (uint16_t *)&m_fil->param.fil_prm[0].sel_nf,  m_axis);
		sev_param_read32(OBJ_MEM_200D_09_ADDR, (uint32_t *)&m_fil->param.fil_prm[0].fn1,  m_axis);
		sev_param_read32(OBJ_MEM_200D_0A_ADDR, (uint32_t *)&m_fil->param.fil_prm[0].fn2,  m_axis);
		sev_param_read32(OBJ_MEM_200D_0B_ADDR, (uint32_t *)&m_fil->param.fil_prm[0].qx2,  m_axis);
		sev_param_read32(OBJ_MEM_200D_0C_ADDR, (uint32_t *)&m_fil->param.fil_prm[0].fn_nch,  m_axis);
		sev_param_read32(OBJ_MEM_200D_0D_ADDR, (uint32_t *)&m_fil->param.fil_prm[0].qx_nch,  m_axis);
		sev_param_read32(OBJ_MEM_200D_0E_ADDR, (uint32_t *)&m_fil->param.fil_prm[0].gm_nch,  m_axis);

		sev_param_read16(OBJ_MEM_200D_0F_ADDR, (uint16_t *)&m_fil->param.fil_prm[1].fil_sel,  m_axis);
		sev_param_read16(OBJ_MEM_200D_10_ADDR, (uint16_t *)&m_fil->param.fil_prm[1].sel_lpf1,  m_axis);
		sev_param_read16(OBJ_MEM_200D_11_ADDR, (uint16_t *)&m_fil->param.fil_prm[1].sel_lpf2,  m_axis);
		sev_param_read16(OBJ_MEM_200D_12_ADDR, (uint16_t *)&m_fil->param.fil_prm[1].sel_nf,  m_axis);
		sev_param_read32(OBJ_MEM_200D_13_ADDR, (uint32_t *)&m_fil->param.fil_prm[1].fn1,  m_axis);
		sev_param_read32(OBJ_MEM_200D_14_ADDR, (uint32_t *)&m_fil->param.fil_prm[1].fn2,  m_axis);
		sev_param_read32(OBJ_MEM_200D_15_ADDR, (uint32_t *)&m_fil->param.fil_prm[1].qx2,  m_axis);
		sev_param_read32(OBJ_MEM_200D_16_ADDR, (uint32_t *)&m_fil->param.fil_prm[1].fn_nch,  m_axis);
		sev_param_read32(OBJ_MEM_200D_17_ADDR, (uint32_t *)&m_fil->param.fil_prm[1].qx_nch,  m_axis);
		sev_param_read32(OBJ_MEM_200D_18_ADDR, (uint32_t *)&m_fil->param.fil_prm[1].gm_nch,  m_axis);
	}
    else
    {
        //basic sampling time
        m_fil->param.TS = 625;              //62.5us
        //ramp module
        m_fil->param.ramp_tf = 3000;         //3000ms
        //filter1 initial value
        m_fil->param.fil_prm[0].fil_sel = SHORT_CIRCUIT;
		m_fil->param.fil_prm[0].sel_lpf1 = 0xF00;
		m_fil->param.fil_prm[0].sel_lpf2 = 0xF0;
		m_fil->param.fil_prm[0].sel_nf  = 0xF0;
        m_fil->param.fil_prm[0].fn1     = 1500;//200Hz
        m_fil->param.fil_prm[0].fn2     = 1000;//100Hz
        m_fil->param.fil_prm[0].qx2     = 707;//0.707
		m_fil->param.fil_prm[0].fn_nch  = 5000;//500Hz
		m_fil->param.fil_prm[0].qx_nch  = 10000;//10
		m_fil->param.fil_prm[0].gm_nch  = 316;//Mdb = 10
        //filter2 initial value
        m_fil->param.fil_prm[1].fil_sel = SHORT_CIRCUIT;
		m_fil->param.fil_prm[1].sel_lpf1 = 0xF00;
		m_fil->param.fil_prm[1].sel_lpf2 = 0xF0;
		m_fil->param.fil_prm[1].sel_nf  = 0xF0;
        m_fil->param.fil_prm[1].fn1     = 2000;//200Hz
        m_fil->param.fil_prm[1].fn2     = 1000;//100Hz
        m_fil->param.fil_prm[1].qx2     = 707;//0.707
		m_fil->param.fil_prm[1].fn_nch  = 5000;
		m_fil->param.fil_prm[1].qx_nch  = 10000;
		m_fil->param.fil_prm[1].gm_nch  = 316;


    }
	//set as same as velocity control system
	m_fil->param.TS = p_spd->param.TS;
//calculate------------------------------------------------------------------------------
    //ramp module coefficuent
    m_fil->param.ramp_delta = std_pcalrampdelta((m_fil->param.ramp_tf),(m_fil->param.TS * 100),Q24(1));

    //filter module coefficuent
    for(i = 0; i < SERVO_VCMD_FILTER_LEVELS;i++)
    {
        switch (m_fil->param.fil_prm[i].fil_sel)
        {
	        case FIRST_ORDER_LPF:
	            m_fil->param.fil_prm[i].kf1 = std_pcalklpf1gain(m_fil->param.fil_prm[i].fn1,\
	                                                            (m_fil->param.TS * 100),
	                                                            m_fil->param.fil_prm[i].sel_lpf1);
	            break;
	        case SECOND_ORDER_LPF:

	            std_pcalklpf2gain(m_fil->param.fil_prm[i].fn2,m_fil->param.fil_prm[i].qx2,\
	                             (m_fil->param.TS *100),m_fil->param.fil_prm[i].kf2,m_fil->param.fil_prm[i].sel_lpf2);

	            break;
			case NOTCH_FILTER_1:
			case NOTCH_FILTER_2:
				std_pcalknf2gain(m_fil->param.fil_prm[i].fn_nch,m_fil->param.fil_prm[i].qx_nch,m_fil->param.fil_prm[i].gm_nch,\
									(m_fil->param.TS * 100), m_fil->param.fil_prm[i].knf, m_fil->param.fil_prm[i].sel_nf);
				break;
	        default:
	            break;
		}
    }

//variable-------------------------------------------------------------------------------
	m_fil->ramp_out = 0;
    for(int16_t i = 0;i < SERVO_TCMD_FILTER_LEVELS;i++)
    {
        m_fil->var[i].in    = 0;
        m_fil->var[i].out   = 0;
        m_fil->var[i].x1    = 0;
        m_fil->var[i].x2[0] = 0;
        m_fil->var[i].x2[1] = 0;
		m_fil->var[i].x2[2] = 0;
		m_fil->var[i].xnch[0] = 0;
		m_fil->var[i].xnch[1] = 0;
		m_fil->var[i].xnch[2] = 0;
    }

//function-------------------------------------------------------------------------------
    m_fil->func.fp_velref_filter_module_init = velref_filter_module_init;
    m_fil->func.fp_velref_filter_var_init    = velref_filter_var_init;
    m_fil->func.fp_velref_filter             = velref_filter;

    return SERVO_OK;
}


int16_t velref_filter_var_init(struct  velr_filter *m_fil)
{

//variable-------------------------------------------------------------------------------
    m_fil->ramp_out     = 0;

    for(int16_t i = 0;i < SERVO_VCMD_FILTER_LEVELS;i++)
    {
        m_fil->var[i].in    = 0;
        m_fil->var[i].out   = 0;
        m_fil->var[i].x1    = 0;
        m_fil->var[i].x2[0] = 0;
        m_fil->var[i].x2[1] = 0;
		m_fil->var[i].x2[2] = 0;
		m_fil->var[i].xnch[0] = 0;
		m_fil->var[i].xnch[1] = 0;
		m_fil->var[i].xnch[2] = 0;

    }

    return SERVO_OK;
}


int16_t velref_filter(struct  velr_filter *m_fil,int32_t *m_in,int32_t *m_out)
{
//variables declare----------------------------------------------------------------------
    int16_t i;

//calculate------------------------------------------------------------------------------
	if(0 == m_fil->param.maskflag.bit.RAMP)
    {
        m_fil->ramp_out = std_ramp_filter((*m_in),m_fil->ramp_out,m_fil->param.ramp_delta);
        *m_out = m_fil->ramp_out;
    }
	else 
	{
		m_fil->ramp_out = *m_in;
	}

    if (0 == m_fil->param.maskflag.bit.FILTER)
    {
        //input
        m_fil->var[0].in = m_fil->ramp_out;

        //cascade filters
        for(i = 0; i < SERVO_VCMD_FILTER_LEVELS;i++)
        {
            switch (m_fil->param.fil_prm[i].fil_sel)
            {
	            case SHORT_CIRCUIT:
	                m_fil->var[i].out = m_fil->var[i].in;
	                break;
	            case FIRST_ORDER_LPF:
	                m_fil->var[i].out = std_lowpass_filter1(m_fil->var[i].in,\
	                                                        m_fil->param.fil_prm[i].kf1,\
	                                                        m_fil->var[i].x1);
	                m_fil->var[i].x1 = m_fil->var[i].out;
	                break;
	            case SECOND_ORDER_LPF:
                
	               
	                m_fil->var[i].out = std_lowpass_filter2(m_fil->var[i].in,\
	                                                        m_fil->param.fil_prm[i].kf2,\
	                                                        m_fil->var[i].x2);
	                break;
				case NOTCH_FILTER_1:
					m_fil->var[i].out = std_notch_filter1(m_fil->var[i].in,\
															m_fil->param.fil_prm[i].knf, 
															m_fil->var[i].xnch);
					break;
				case NOTCH_FILTER_2:
					m_fil->var[i].out = std_notch_filter2(m_fil->var[i].in,\
															m_fil->param.fil_prm[i].knf, 
															m_fil->var[i].xnch);
					break;
	            default:
	                break;
            }

            //next level filter input set
            if(i < SERVO_VCMD_FILTER_LEVELS -1)
            {
                m_fil->var[i+1].in = m_fil->var[i].out;
            }
        }
        //output set(the last filter out)
        *m_out = m_fil->var[(SERVO_VCMD_FILTER_LEVELS-1)].out;
    }
    else
    {
        *m_out = m_fil->ramp_out;
    }

    return SERVO_OK;
}



/*--------------------------[TORQUE COMMAND FILTER MODULE]-----------------------------*/
int16_t trqref_filter_module_init(struct trqr_filter *m_fil,void *m_spd,int16_t m_axis)
{
//variables------------------------------------------------------------------------------
    int16_t i;

	vel_ctrl_t *p_spd = (vel_ctrl_t *)m_spd;
//parameters-----------------------------------------------------------------------------
    if(SERVO_ENABLE == SERVO_PARAMS_EX_MEM_EN)
    {
		
		sev_param_read32(OBJ_MEM_2010_01_ADDR, (uint32_t *)&m_fil->param.TS,  m_axis);

		sev_param_read16(OBJ_MEM_2010_02_ADDR, (uint16_t *)&m_fil->param.fil_prm[0].fil_sel,  m_axis);
		sev_param_read16(OBJ_MEM_2010_03_ADDR, (uint16_t *)&m_fil->param.fil_prm[0].sel_lpf1,  m_axis);
		sev_param_read16(OBJ_MEM_2010_04_ADDR, (uint16_t *)&m_fil->param.fil_prm[0].sel_lpf2,  m_axis);
		sev_param_read16(OBJ_MEM_2010_05_ADDR, (uint16_t *)&m_fil->param.fil_prm[0].sel_nf,  m_axis);
		sev_param_read32(OBJ_MEM_2010_06_ADDR, (uint32_t *)&m_fil->param.fil_prm[0].fn1,  m_axis);
		sev_param_read32(OBJ_MEM_2010_07_ADDR, (uint32_t *)&m_fil->param.fil_prm[0].fn2,  m_axis);
		sev_param_read32(OBJ_MEM_2010_08_ADDR, (uint32_t *)&m_fil->param.fil_prm[0].qx2,  m_axis);
		sev_param_read32(OBJ_MEM_2010_09_ADDR, (uint32_t *)&m_fil->param.fil_prm[0].fn_nch,  m_axis);
		sev_param_read32(OBJ_MEM_2010_0A_ADDR, (uint32_t *)&m_fil->param.fil_prm[0].qx_nch,  m_axis);
		sev_param_read32(OBJ_MEM_2010_0B_ADDR, (uint32_t *)&m_fil->param.fil_prm[0].gm_nch,  m_axis);

		sev_param_read16(OBJ_MEM_2010_0C_ADDR, (uint16_t *)&m_fil->param.fil_prm[1].fil_sel,  m_axis);
		sev_param_read16(OBJ_MEM_2010_0D_ADDR, (uint16_t *)&m_fil->param.fil_prm[1].sel_lpf1,  m_axis);
		sev_param_read16(OBJ_MEM_2010_0E_ADDR, (uint16_t *)&m_fil->param.fil_prm[1].sel_lpf2,  m_axis);
		sev_param_read16(OBJ_MEM_2010_0F_ADDR, (uint16_t *)&m_fil->param.fil_prm[1].sel_nf,  m_axis);
		sev_param_read32(OBJ_MEM_2010_10_ADDR, (uint32_t *)&m_fil->param.fil_prm[1].fn1,  m_axis);
		sev_param_read32(OBJ_MEM_2010_11_ADDR, (uint32_t *)&m_fil->param.fil_prm[1].fn2,  m_axis);
		sev_param_read32(OBJ_MEM_2010_12_ADDR, (uint32_t *)&m_fil->param.fil_prm[1].qx2,  m_axis);
		sev_param_read32(OBJ_MEM_2010_13_ADDR, (uint32_t *)&m_fil->param.fil_prm[1].fn_nch,  m_axis);
		sev_param_read32(OBJ_MEM_2010_14_ADDR, (uint32_t *)&m_fil->param.fil_prm[1].qx_nch,  m_axis);
		sev_param_read32(OBJ_MEM_2010_15_ADDR, (uint32_t *)&m_fil->param.fil_prm[1].gm_nch,  m_axis);

		sev_param_read16(OBJ_MEM_2010_16_ADDR, (uint16_t *)&m_fil->param.fil_prm[2].fil_sel,  m_axis);
		sev_param_read16(OBJ_MEM_2010_17_ADDR, (uint16_t *)&m_fil->param.fil_prm[2].sel_lpf1,  m_axis);
		sev_param_read16(OBJ_MEM_2010_18_ADDR, (uint16_t *)&m_fil->param.fil_prm[2].sel_lpf2,  m_axis);
		sev_param_read16(OBJ_MEM_2010_19_ADDR, (uint16_t *)&m_fil->param.fil_prm[2].sel_nf,  m_axis);
		sev_param_read32(OBJ_MEM_2010_1A_ADDR, (uint32_t *)&m_fil->param.fil_prm[2].fn1,  m_axis);
		sev_param_read32(OBJ_MEM_2010_1B_ADDR, (uint32_t *)&m_fil->param.fil_prm[2].fn2,  m_axis);
		sev_param_read32(OBJ_MEM_2010_1C_ADDR, (uint32_t *)&m_fil->param.fil_prm[2].qx2,  m_axis);
		sev_param_read32(OBJ_MEM_2010_1D_ADDR, (uint32_t *)&m_fil->param.fil_prm[2].fn_nch,  m_axis);
		sev_param_read32(OBJ_MEM_2010_1E_ADDR, (uint32_t *)&m_fil->param.fil_prm[2].qx_nch,  m_axis);
		sev_param_read32(OBJ_MEM_2010_1F_ADDR, (uint32_t *)&m_fil->param.fil_prm[2].gm_nch,  m_axis);

		sev_param_read16(OBJ_MEM_2010_20_ADDR, (uint16_t *)&m_fil->param.fil_prm[3].fil_sel,  m_axis);
		sev_param_read16(OBJ_MEM_2010_21_ADDR, (uint16_t *)&m_fil->param.fil_prm[3].sel_lpf1,  m_axis);
		sev_param_read16(OBJ_MEM_2010_22_ADDR, (uint16_t *)&m_fil->param.fil_prm[3].sel_lpf2,  m_axis);
		sev_param_read16(OBJ_MEM_2010_23_ADDR, (uint16_t *)&m_fil->param.fil_prm[3].sel_nf,  m_axis);
		sev_param_read32(OBJ_MEM_2010_24_ADDR, (uint32_t *)&m_fil->param.fil_prm[3].fn1,  m_axis);
		sev_param_read32(OBJ_MEM_2010_25_ADDR, (uint32_t *)&m_fil->param.fil_prm[3].fn2,  m_axis);
		sev_param_read32(OBJ_MEM_2010_26_ADDR, (uint32_t *)&m_fil->param.fil_prm[3].qx2,  m_axis);
		sev_param_read32(OBJ_MEM_2010_27_ADDR, (uint32_t *)&m_fil->param.fil_prm[3].fn_nch,  m_axis);
		sev_param_read32(OBJ_MEM_2010_28_ADDR, (uint32_t *)&m_fil->param.fil_prm[3].qx_nch,  m_axis);
		sev_param_read32(OBJ_MEM_2010_29_ADDR, (uint32_t *)&m_fil->param.fil_prm[3].gm_nch,  m_axis);

		sev_param_read16(OBJ_MEM_2010_2A_ADDR, (uint16_t *)&m_fil->param.fil_prm[4].fil_sel,  m_axis);
		sev_param_read16(OBJ_MEM_2010_2B_ADDR, (uint16_t *)&m_fil->param.fil_prm[4].sel_lpf1,  m_axis);
		sev_param_read16(OBJ_MEM_2010_2C_ADDR, (uint16_t *)&m_fil->param.fil_prm[4].sel_lpf2,  m_axis);
		sev_param_read16(OBJ_MEM_2010_2D_ADDR, (uint16_t *)&m_fil->param.fil_prm[4].sel_nf,  m_axis);
		sev_param_read32(OBJ_MEM_2010_2E_ADDR, (uint32_t *)&m_fil->param.fil_prm[4].fn1,  m_axis);
		sev_param_read32(OBJ_MEM_2010_2F_ADDR, (uint32_t *)&m_fil->param.fil_prm[4].fn2,  m_axis);
		sev_param_read32(OBJ_MEM_2010_30_ADDR, (uint32_t *)&m_fil->param.fil_prm[4].qx2,  m_axis);
		sev_param_read32(OBJ_MEM_2010_31_ADDR, (uint32_t *)&m_fil->param.fil_prm[4].fn_nch,  m_axis);
		sev_param_read32(OBJ_MEM_2010_32_ADDR, (uint32_t *)&m_fil->param.fil_prm[4].qx_nch,  m_axis);
		sev_param_read32(OBJ_MEM_2010_33_ADDR, (uint32_t *)&m_fil->param.fil_prm[4].gm_nch,  m_axis);

		sev_param_read16(OBJ_MEM_2010_34_ADDR, (uint16_t *)&m_fil->param.fil_prm[5].fil_sel,  m_axis);
		sev_param_read16(OBJ_MEM_2010_35_ADDR, (uint16_t *)&m_fil->param.fil_prm[5].sel_lpf1,  m_axis);
		sev_param_read16(OBJ_MEM_2010_36_ADDR, (uint16_t *)&m_fil->param.fil_prm[5].sel_lpf2,  m_axis);
		sev_param_read16(OBJ_MEM_2010_37_ADDR, (uint16_t *)&m_fil->param.fil_prm[5].sel_nf,  m_axis);
		sev_param_read32(OBJ_MEM_2010_38_ADDR, (uint32_t *)&m_fil->param.fil_prm[5].fn1,  m_axis);
		sev_param_read32(OBJ_MEM_2010_39_ADDR, (uint32_t *)&m_fil->param.fil_prm[5].fn2,  m_axis);
		sev_param_read32(OBJ_MEM_2010_3A_ADDR, (uint32_t *)&m_fil->param.fil_prm[5].qx2,  m_axis);
		sev_param_read32(OBJ_MEM_2010_3B_ADDR, (uint32_t *)&m_fil->param.fil_prm[5].fn_nch,  m_axis);
		sev_param_read32(OBJ_MEM_2010_3C_ADDR, (uint32_t *)&m_fil->param.fil_prm[5].qx_nch,  m_axis);
		sev_param_read32(OBJ_MEM_2010_3D_ADDR, (uint32_t *)&m_fil->param.fil_prm[5].gm_nch,  m_axis);

    }
    else
    {
        //basic sampling time
        m_fil->param.TS = 625;              //62.5us

        //filter1 initial value
        m_fil->param.fil_prm[0].fil_sel = SHORT_CIRCUIT;
		m_fil->param.fil_prm[0].sel_lpf1 = 0xF00;
		m_fil->param.fil_prm[0].sel_lpf2 = 0xF0;
		m_fil->param.fil_prm[0].sel_nf   = 0xF0;
        m_fil->param.fil_prm[0].fn1     = 200;	//200Hz
        m_fil->param.fil_prm[0].fn2     = 5000;	//100Hz
        m_fil->param.fil_prm[0].qx2     = 707;//0.707
		m_fil->param.fil_prm[0].fn_nch  = 2000; //0.1Hz
		m_fil->param.fil_prm[0].qx_nch  = 1000;//Q=10
		m_fil->param.fil_prm[0].gm_nch  = 200;   //Mdb = 10db


        //filter2 initial value
        m_fil->param.fil_prm[1].fil_sel = SHORT_CIRCUIT;
		m_fil->param.fil_prm[1].sel_lpf1 = 0xF00;
		m_fil->param.fil_prm[1].sel_lpf2 = 0xF0;
		m_fil->param.fil_prm[1].sel_nf   = 0xF0;
        m_fil->param.fil_prm[1].fn1     = 300;//30Hz
        m_fil->param.fil_prm[1].fn2     = 100;//100Hz
        m_fil->param.fil_prm[1].qx2     = 707;//0.707
		m_fil->param.fil_prm[1].fn_nch  = 1250;//500Hz
		m_fil->param.fil_prm[1].qx_nch  = 10000;//Q=2
		m_fil->param.fil_prm[1].gm_nch  = 316;   //Mdb = 10db

        //filter3 initial value
        m_fil->param.fil_prm[2].fil_sel = SHORT_CIRCUIT;
		m_fil->param.fil_prm[2].sel_lpf1 = 0xF00;
		m_fil->param.fil_prm[2].sel_lpf2 = 0xF0;
		m_fil->param.fil_prm[2].sel_nf   = 0xF0;
        m_fil->param.fil_prm[2].fn1     = 1000;
        m_fil->param.fil_prm[2].fn2     = 1000;
        m_fil->param.fil_prm[2].qx2     = 707;//0.707
		m_fil->param.fil_prm[2].fn_nch  = 100;//500Hz
		m_fil->param.fil_prm[2].qx_nch  = 10000;//Q=2
		m_fil->param.fil_prm[2].gm_nch  = 316;   //Mdb = 10db

        //filter4 initial value
        m_fil->param.fil_prm[3].fil_sel = SHORT_CIRCUIT;
		m_fil->param.fil_prm[3].sel_lpf1 = 0xF00;
		m_fil->param.fil_prm[3].sel_lpf2 = 0xF0;
		m_fil->param.fil_prm[3].sel_nf   = 0xF0;
        m_fil->param.fil_prm[3].fn1     = 1000;
        m_fil->param.fil_prm[3].fn2     = 1000;
        m_fil->param.fil_prm[3].qx2     = 707;//0.707
		m_fil->param.fil_prm[3].fn_nch  = 5000;//500Hz
		m_fil->param.fil_prm[3].qx_nch  = 10000;//Q=2
		m_fil->param.fil_prm[3].gm_nch  = 316;   //Mdb = 10db

        //filter5 initial value
        m_fil->param.fil_prm[4].fil_sel = SHORT_CIRCUIT;
		m_fil->param.fil_prm[4].sel_lpf1 = 0xF00;
		m_fil->param.fil_prm[4].sel_lpf2 = 0xF0;
		m_fil->param.fil_prm[4].sel_nf   = 0xF0;
        m_fil->param.fil_prm[4].fn1     = 1000;
        m_fil->param.fil_prm[4].fn2     = 1000;
        m_fil->param.fil_prm[4].qx2     = 707;//0.707
		m_fil->param.fil_prm[4].fn_nch  = 5000;//500Hz
		m_fil->param.fil_prm[4].qx_nch  = 10000;//Q=2
		m_fil->param.fil_prm[4].gm_nch  = 316;   //Mdb = 10db

        //filter6 initial value
        m_fil->param.fil_prm[5].fil_sel = SHORT_CIRCUIT;
		m_fil->param.fil_prm[5].sel_lpf1 = 0xF00;
		m_fil->param.fil_prm[5].sel_lpf2 = 0xF0;
		m_fil->param.fil_prm[5].sel_nf   = 0xF0;
        m_fil->param.fil_prm[5].fn1     = 1000;
        m_fil->param.fil_prm[5].fn2     = 1000;
        m_fil->param.fil_prm[5].qx2     = 707;//0.707
		m_fil->param.fil_prm[5].fn_nch  = 5000;//500Hz
		m_fil->param.fil_prm[5].qx_nch  = 10000;//Q=2
		m_fil->param.fil_prm[5].gm_nch  = 316;   //Mdb = 10db

        //0.1Hz / ns

    }
	//set diff time
	m_fil->param.TS = p_spd->param.TS;
//calculate------------------------------------------------------------------------------
    //filter module coefficuent
    for(i = 0; i < SERVO_TCMD_FILTER_LEVELS;i++)
    {
        switch (m_fil->param.fil_prm[i].fil_sel)
        {
	        case FIRST_ORDER_LPF:

	            m_fil->param.fil_prm[i].kf1 = std_pcalklpf1gain(m_fil->param.fil_prm[i].fn1,\
	                                                            (m_fil->param.TS * 100),
	                                                            m_fil->param.fil_prm[i].sel_lpf1);
	            break;
	        case SECOND_ORDER_LPF:

	            std_pcalklpf2gain(m_fil->param.fil_prm[i].fn2,m_fil->param.fil_prm[i].qx2,\
	                             (m_fil->param.TS *100),m_fil->param.fil_prm[i].kf2,m_fil->param.fil_prm[i].sel_lpf2);

	            break;
			case NOTCH_FILTER_1:
			case NOTCH_FILTER_2:

				std_pcalknf2gain(m_fil->param.fil_prm[i].fn_nch,m_fil->param.fil_prm[i].qx_nch,m_fil->param.fil_prm[i].gm_nch,\
									(m_fil->param.TS * 100), m_fil->param.fil_prm[i].knf, m_fil->param.fil_prm[i].sel_nf);
				
				break;
	        default:
	            break;
		}
    }

//variable-------------------------------------------------------------------------------

    for(int16_t i = 0;i < SERVO_TCMD_FILTER_LEVELS;i++)
    {
        m_fil->var[i].in    = 0;
        m_fil->var[i].out   = 0;
        m_fil->var[i].x1    = 0;
        m_fil->var[i].x2[0] = 0;
        m_fil->var[i].x2[1] = 0;
		m_fil->var[i].x2[2] = 0;
		m_fil->var[i].xnch[0] = 0;
		m_fil->var[i].xnch[1] = 0;
		m_fil->var[i].xnch[2] = 0;
    }

//function-------------------------------------------------------------------------------
    m_fil->func.fp_trqref_filter_module_init = trqref_filter_module_init;
    m_fil->func.fp_trqref_filter_var_init    = trqref_filter_var_init;
    m_fil->func.fp_trqref_filter             = trqref_filter;

    return SERVO_OK;
}

int16_t trqref_filter_var_init(struct  trqr_filter *m_fil)
{

    for(int16_t i = 0;i < SERVO_TCMD_FILTER_LEVELS;i++)
    {
        m_fil->var[i].in    = 0;
        m_fil->var[i].out   = 0;
        m_fil->var[i].x1    = 0;
        m_fil->var[i].x2[0] = 0;
        m_fil->var[i].x2[1] = 0;
		m_fil->var[i].x2[2] = 0;
		m_fil->var[i].xnch[0] = 0;
		m_fil->var[i].xnch[1] = 0;
		m_fil->var[i].xnch[2] = 0;
    }

    return SERVO_OK;

}

int16_t trqref_filter(struct  trqr_filter *m_fil,int32_t *m_in,int32_t *m_out)
{
//variables declare----------------------------------------------------------------------
    int16_t i;

//calculate------------------------------------------------------------------------------
    //input
    m_fil->var[0].in = *m_in;

    //cascade filters
    for(i = 0; i < SERVO_TCMD_FILTER_LEVELS;i++)
    {
        switch (m_fil->param.fil_prm[i].fil_sel)
        {
	        case SHORT_CIRCUIT:
	            m_fil->var[i].out = m_fil->var[i].in;
	            break;
	        case FIRST_ORDER_LPF:
	            m_fil->var[i].out = std_lowpass_filter1(m_fil->var[i].in,\
	                                                    m_fil->param.fil_prm[i].kf1,\
	                                                    m_fil->var[i].x1);
	            m_fil->var[i].x1 = m_fil->var[i].out;
	            break;
	        case SECOND_ORDER_LPF:
            
	            m_fil->var[i].out = std_lowpass_filter2(m_fil->var[i].in,\
	                                                        m_fil->param.fil_prm[i].kf2,\
	                                                        m_fil->var[i].x2);
	            break;
			case NOTCH_FILTER_1:
				m_fil->var[i].out = std_notch_filter1(m_fil->var[i].in,\
														m_fil->param.fil_prm[i].knf, 
														m_fil->var[i].xnch);
				break;
			case NOTCH_FILTER_2:
				m_fil->var[i].out = std_notch_filter2(m_fil->var[i].in,\
														m_fil->param.fil_prm[i].knf, 
														m_fil->var[i].xnch);
				break;
            default:
                break;
        }

        //next level filter input set
        if(i < SERVO_TCMD_FILTER_LEVELS -1)
        {
            m_fil->var[i+1].in = m_fil->var[i].out;
        }
    }
    
    //output set(the last filter out)
    *m_out = m_fil->var[(SERVO_TCMD_FILTER_LEVELS-1)].out;

    return SERVO_OK;

}

