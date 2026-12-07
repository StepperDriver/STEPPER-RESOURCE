#include "std_float.h"

float std_invsqrtf(float number)
{
	long i;
	float x2, y;
	const float threehalfs = 1.5F;

	if(number <= 0)
	{
		return 0;
	}
 
	x2 = number * 0.5F;
	y  = number;
	i  = * ( long * ) &y;						// evil floating point bit level hacking
	//i  = 0x5f3759df - ( i >> 1 );               // what the fuck?
    i  = 0x5f375a86 - ( i >> 1 );               // what the fuck?
	y  = * ( float * ) &i;
	y  = y * ( threehalfs - ( x2 * y * y ) );   // 1st iteration
	y  = y * ( threehalfs - ( x2 * y * y ) );   // 2nd iteration, this can be removed
 
	return y;
}

float std_sqrtf(float number) 
{
    long i;
    float x, y;
    const float f = 1.5F; 

	if(number <=0 )
	{
		return 0;
	}
    
    x = number * 0.5F;
    y = number;
    i = * ( long * ) &y;
    //i = 0x5f3759df - ( i >> 1 );
	i = 0x5f375a86 - ( i >> 1 );

    y = * ( float * ) &i;
    y = y * ( f - ( x * y * y ) );
    y = y * ( f - ( x * y * y ) );
    
    return number * y; 

}





//some function square root and so on
#if 0

// float Q_sqrt(float z)
// {
// 	unsigned int b;
// 	float g;
// 	b = *(unsigned int *) &z;

// 	b = (b >> 1) + 0x1fbffb72;  //wtf
// 	g = *(float *) &b;
// 	g = (.5 * g + .5 * z / g);
// 	g = (.5 * g + .5 * z / g);
// 	return g;
// }

// float CarmSqrt(float x)
// {
// 	union{
// 		int intPart;

// 		float floatPart;

// 	} convertor;

// 	union{
// 		int intPart;

// 		float floatPart;

// 	} convertor2;

// 	convertor.floatPart = x;

// 	convertor2.floatPart = x;

// 	convertor.intPart = 0x1FBCF800 +(convertor.intPart >> 1);

// 	convertor2.intPart = 0x5f3759df -(convertor2.intPart >> 1);

// 	return 0.5f*(convertor.floatPart + (x *convertor2.floatPart));

// }

// double sqrt( double x ) {
// 	float	y;
// 	float	delta;
// 	float	maxError;

// 	if ( x <= 0 ) {
// 		return 0;
// 	}

// 	// initial guess
// 	y = x / 2;

// 	// refine
// 	maxError = x * 0.001;

// 	do {
// 		delta = ( y * y ) - x;
// 		y -= delta / ( 2 * y );
// 	} while ( delta > maxError || delta < -maxError );

// 	return y;
// }

#endif