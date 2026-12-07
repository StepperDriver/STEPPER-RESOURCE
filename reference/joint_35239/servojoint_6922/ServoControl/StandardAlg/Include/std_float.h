#ifndef __STD_FLOAT_H
#define __STD_FLOAT_H

#include "misc_basic.h"

#ifdef __cplusplus
extern "C" {
#endif // DEBUG




#define SIGNF(x)    (((float)x >= 0.0f)?(1.0f):(-1.0f))
#define MINF(A,B)   ((((float)A)<((float)B))? ((float)A) : ((float)B)) 
#define MAXF(A,B)   ((((float)A)>((float)B))? ((float)A) : ((float)B)) 
#define SQUAREF(x)  ((double)((double)(x) * (double)(x)))
#define CUBEF(x)    ((double)((double)(x) * (double)(x)* (double)(x)))
#define SATLIMF(A,Pos,Neg)           MAXF(MINF(A,Pos),Neg)
#define ABSF(x)     (((double)(x) >= 0.0f)?(x):(-(x)))


//square root
float std_invsqrtf(float number);
float std_sqrtf(float number);










#ifdef __cplusplus
}
#endif // DEBUG

#endif
