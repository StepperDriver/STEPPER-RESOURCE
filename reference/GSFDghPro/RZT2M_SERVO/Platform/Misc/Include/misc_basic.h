#ifndef __MISC_BASIC_H
#define __MISC_BASIC_H

#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdbool.h>

#include "misc_config.h"

#ifdef __cplusplus
extern "C"{
#endif // DEBUG



//public define for driver system----------------------------------------------

/*
 * Basic Flag define for all module
*/
#define SERVO_ENABLE    (1)
#define SERVO_DISABLE   (0)

#define SERVO_TRUE      (1)
#define SERVO_FALSE     (0)

#define SERVO_OK        (1)
#define SERVO_NG        (-1)


 /*--------------------------------------------------------------------------------------------------
 -------------------------------------Data type show-------------------------------------------------
 Type                Size        Representation      Minimum                 Maximum

 char, signed char   16 bits     ASCII               -32768                  32767
 unsigned char       16 bits     ASCII               0                       65535
 short               16 bits     2s complement       -32768                  32767
 unsigned short      16 bits     Binary              0                       65535
 int, signed int     16 bits     2s complement       -32768                  32767
 unsigned int        16 bits     Binary              0                       65535
 long, signed long   32 bits     2s complement       -2147483648             214783647
 unsigned long       32 bits     Binary              0                       4294967295
 long long,
 signed long long    64 bits     2s complement       -9223372036854775808    9223372036854775807
 unsigned long long  64 bits     Binary              0                       18446744073709551615
 enum                16 bits     2s complement       -32768                  32767
 pointers            16 bits     Binary              0                       0xFFFF
 far pointers        22 bits     Binary              0                       0x3FFFFF
 ----------------------------------------------------------------------------------------------------*/

/*
 *@brief: define regular data types 
*/
typedef volatile int8_t                 vint8_t;
typedef volatile int16_t                vint16_t;
typedef volatile int32_t                vint32_t;
typedef volatile int64_t                vint64_t;

typedef volatile uint8_t                vuint8_t;
typedef volatile uint16_t               vuint16_t;
typedef volatile uint32_t               vuint32_t;
typedef volatile uint64_t               vuint64_t;


typedef const int8_t                    cint8_t;
typedef const int16_t                   cint16_t;
typedef const int32_t                   cint32_t;
typedef const int64_t                   cint64_t;

typedef const uint8_t                   cuint8_t;
typedef const uint16_t                  cuint16_t;
typedef const uint32_t                  cuint32_t;
typedef const uint64_t                  cuint64_t;

/*
 *@brief : define some new data types 
*/
typedef union 
{


    uint32_t u32Val;
    int32_t  i32Val;
    uint16_t u16Val[2];
    int16_t  i16Val[2];
    uint8_t u8Val[4];
    int8_t  i8Val[4];
    
    struct
    {

        uint16_t bit_1    :   1;      //Whether all axes are available 
        uint16_t rsv      :   15;
    }ubit16Val[2];
    
}reg_all_type;

/**
 * @brief This macro function gets the number of elements in an array.
 *
 * @param array The array.
 *
 * @return The number of elements in the array.
 */
#define MISC_ARRAY_NUM(array)             (sizeof(array)/sizeof((array)[0]))



#if defined(__ARMCC_VERSION)        /* ARM Compiler */

#define misc_section(x)               __attribute__((section(x)))
#define misc_used                     __attribute__((used))
#define misc_align(n)                 __attribute__((aligned(n)))
#define misc_weak                     __attribute__((weak))
#define misc_typeof                   typeof
#define misc_noreturn
#define misc_inline                   static __inline
#define misc_always_inline            misc_inline

#elif defined (__IAR_SYSTEMS_ICC__) /* for IAR Compiler */

#define misc_section(x)               @ x
#define misc_used                     __root
#define PRAGMA(x)                   _Pragma(#x)
#define misc_align(n)                PRAGMA(data_alignment=n)
#define misc_weak                     __weak
#define misc_typeof                   __typeof
#define misc_noreturn
#define misc_inline                   static inline
#define misc_always_inline            misc_inline

#elif defined (__GNUC__)            /* GNU GCC Compiler */

#define __misc_STRINGIFY(x...)        #x
#define misc_STRINGIFY(x...)          __misc_STRINGIFY(x)
#define misc_section(x)               __attribute__((section(x)))
#define misc_used                     __attribute__((used)) 
#define misc_align(n)                 __attribute__((aligned(n)))
#define misc_weak                     __attribute__((weak))
#define misc_typeof                   __typeof__
#define misc_noreturn                 __attribute__ ((noreturn))
#define misc_inline                   static inline
#define misc_always_inline            static inline __attribute__((always_inline))

#else
    #error The compiler is not supported!  --misc_basic.h
#endif


#ifdef __cplusplus
}
#endif // DEBUG

#endif // !__MISC_BASIC_H


