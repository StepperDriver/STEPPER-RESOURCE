#ifndef __GT_DEFINE_H
#define __GT_DEFINE_H

#ifdef __cplusplus
extern "C" {
#endif
 
 /*----------------------------------------------------------------------
 ---------------------------Data type show-------------------------------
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
 -----------------------------------------------------------------------*/
/************************************
 * New type of variables for project*
************************************/

#include <stdint.h>
#include <string.h>
#include <stdbool.h>
  
//hash list
  
//#define HASH
  
/************************************
 *  Compiler Related Definitions    *
************************************/ 
#if defined(__CC_ARM) || defined(__CLANG_ARM) /* ARM Compiler */
    #include <stdarg.h>
    #define GT_SECTION(x)             __attribute__((section(x)))
    #define GT_USED                   __attribute__((used))
    #define GT_ALIGN(n)               __attribute__((aligned(n)))
    #define GT_WEAK                   __attribute__((weak))
    #define GT_INLINE                 static __inline

#elif defined (__IAR_SYSTEMS_ICC__)           /* for IAR Compiler */
    #include <stdarg.h>
    #define GT_SECTION(x)             @ x
    #define GT_USED                   __root
    #define GT_PRAGMA(x)              _Pragma(#x)
    #define GT_ALIGN(n)               ELAB_PRAGMA(data_alignment=n)
    #define GT_WEAK                   __weak
    #define GT_INLINE                 static inline

#elif defined (__GNUC__)                      /* GNU GCC Compiler */
    #include <stdarg.h>
    #define GT_SECTION(x)             __attribute__((section(x)))
    #define GT_USED                   __attribute__((used))
    #define GT_ALIGN(n)               __attribute__((aligned(n)))
    #define GT_WEAK                   __attribute__((weak))
    #define GT_INLINE                 static __inline
#else
    #error The compiler is not supported!
#endif
  
  
  #ifdef __cplusplus
    }
#endif

#endif

