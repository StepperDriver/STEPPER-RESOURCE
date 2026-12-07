#ifndef __STD_MATH_H
#define __STD_MATH_H

#include "misc_basic.h"

#ifdef __cplusplus
extern "C" {
#endif // DEBUG


/*-----------------------[PUBLIC DEFINE FOR ANGLE CALCULATE]---------------------------*/
#define MATH_PI_2  (16384)
#define MATH_2PI_3 (21845)
#define MATH_4PI_3 (43691)
#define MATH_3PI_2 (49152)
#define MATH_PI    (65536)


#define MATH_SQRT3_3 (4730)  //Q13
#define MATH_SQRT3   (14189) //Q13

//--------------------sin cos arctan--------------------------------/

/*the table & define use for cal sin&cos*/
#define DEPTH 16
#define ANG_AMP 64
#define ANG_PRECICE 100
#define ANG_MUL ((ANG_AMP) * (ANG_PRECICE))

extern const uint16_t TAN_Table[DEPTH];
extern const uint32_t TAN_ANGLE_Table[DEPTH];

/*the table use for cal sin&cos*/
extern const int16_t SinTable[];

/****************************************
    0~65535 corresponds to 0~2pi
****************************************/

/*******************************************************************************
  function:     SinCal CosCal
  parameters:   the angle Q16
  return:     
        sin value || cos value
  description:           
********************************************************************************/
int16_t std_sin(uint16_t SinIndex);
int16_t std_cos(uint16_t CosIndex); 

/*******************************************************************************
  function:   AtanCal
  parameters:   x y
  return:     angle
  description:
              1、return angle is Q12
                            256
              2、return = (------ * angle ) << 12 
                            2*pi
              3、360° = 2*pi = 65536
********************************************************************************/
uint32_t std_atan(int16_t x, int16_t y);

#ifdef __cplusplus
}
#endif // DEBUG

#endif // !__STD_LIB_H








