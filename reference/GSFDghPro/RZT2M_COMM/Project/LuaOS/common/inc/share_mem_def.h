#ifndef __SHARE_MEM_DEF_H__
#define __SHARE_MEM_DEF_H__

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/

/*********************
 *      DEFINES
 *********************/

// #pragma section = ".shared_noncache_buffer_start"
// #define SHARED_MEM_START ((int)__section_begin(".shared_noncache_buffer_start"))

extern int __region_SHARED_NONCACHE_BUFFER_start__;
#define SHARED_MEM_START ((char *)&__region_SHARED_NONCACHE_BUFFER_start__)

#define SHARE_MEM_SCRIPTCOM_OFFS        0x00000
#define SHARE_MEM_SCRIPTCOM_REQADDR     (SHARED_MEM_START + SHARE_MEM_SCRIPTCOM_OFFS + 0x0000)
#define SHARE_MEM_SCRIPTCOM_RESPADDR    (SHARED_MEM_START + SHARE_MEM_SCRIPTCOM_OFFS + 0x0800)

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

