#ifndef __BASE_DEF_H__
#define __BASE_DEF_H__

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/


/*********************
 *      DEFINES
 *********************/
#ifndef FALSE
#define FALSE 0
#endif

#ifndef TRUE
#define TRUE 1
#endif

#ifndef OFF
#define OFF 0
#endif

#ifndef ON
#define ON 1
#endif

#define BT_ENABLE			(1)
#define BT_DISABLE			(0)

///////////////////////////////////////base type//////////////////////////////////////////
#ifndef int8_t
#define int8_t			char
#endif

#ifndef int16_t
#define int16_t			short
#endif

#ifndef int32_t
#define int32_t			int
#endif

#ifndef int64_t
#define int64_t			long long
#endif

#ifndef uint8_t
#define uint8_t			unsigned char
#endif

#ifndef uint16_t
#define uint16_t		unsigned short
#endif

#ifndef uint32_t
#define uint32_t		unsigned int
#endif

#ifndef uint64_t
#define uint64_t		unsigned long long
#endif

/////////////////////////////////////////////////////////////////////////////////////////
#ifndef int8
typedef int8_t          int8;
#endif

#ifndef int16
typedef int16_t         int16;
#endif

#ifndef int32
typedef int32_t         int32;
#endif

#ifndef int64
typedef int64_t			int64;
#endif

#ifndef uint8
typedef uint8_t         uint8;
#endif

#ifndef uint16
typedef uint16_t        uint16;
#endif

#ifndef uint32
typedef uint32_t        uint32;
#endif

#ifndef uint64
typedef uint64_t        uint64;
#endif

#ifndef Uint8
typedef uint8_t         Uint8;
#endif

#ifndef Uint16
typedef uint16_t        Uint16;
#endif

#ifndef Uint32
typedef uint32_t		Uint32;
#endif

#ifndef Uint64
typedef uint64_t        Uint64;
#endif
/////////////////////////////////////////////////////////////////////////////////

#define BYTEn(x, n)			(*((uint8_t *)&(x) + n))
#define WORDn(x, n)			(*((uint16_t *)&(x) + n))
#define DWORDn(x, n)		(*((uint32_t *)&(x) + n))

#ifndef HIBYTE
#define HIBYTE(x)			BYTEn(x, 1)
#endif
#ifndef LOBYTE
#define LOBYTE(x)			BYTEn(x, 0)
#endif
#ifndef HIWORD
#define HIWORD(x)			WORDn(x, 1)
#endif
#ifndef LOWORD
#define LOWORD(x)			WORDn(x, 0)
#endif
#ifndef HIDWORD
#define HIDWORD(x)			DWORDn(x, 1)
#endif
#ifndef LODWORD
#define LODWORD(x)			DWORDn(x, 0)
#endif

#define SBYTEn(x, n)		(*((int8_t *)&(x) + n))
#define SWORDn(x, n)		(*((int16_t *)&(x) + n))
#define SDWORDn(x, n)		(*((int32_t *)&(x) + n))

#ifndef SHIBYTE
#define SHIBYTE(x)			SBYTEn(x, 1)
#endif
#ifndef SLOBYTE
#define SLOBYTE(x)			SBYTEn(x, 0)
#endif
#ifndef SHIWORD
#define SHIWORD(x)			SWORDn(x, 1)
#endif
#ifndef SLOWORD
#define SLOWORD(x)			SWORDn(x, 0)
#endif
#ifndef SHIDWORD
#define SHIDWORD(x)			SDWORDn(x, 1)
#endif
#ifndef SLODWORD
#define SLODWORD(x)			SDWORDn(x, 0)
#endif


#define WORDSWAP(h, l)		((((h) << 8) & 0xFF00) | ((l) & 0x00FF))
#define DWORDSWAP(h, l)		((((h) << 16) & 0xFFFF0000) | ((l) & 0x0000FFFF))
#define QWORDSWAP(h, l)		(((((uint64_t)h) << 32) & 0xFFFFFFFF00000000) | (((uint64_t)l) & 0x00000000FFFFFFFF))


#if !defined(UNUSED)
#define UNUSED(x)	((void)(x))
#endif

typedef void (*generic_cb_t)(void *);

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  GLOBAL VARIABLES
 **********************/

/**********************
 *  GLOBAL PROTOTYPES
 **********************/

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif
