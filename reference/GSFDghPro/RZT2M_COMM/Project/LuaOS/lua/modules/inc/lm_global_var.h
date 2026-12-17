#ifndef __LM_GLOBAL_VAR_H__
#define __LM_GLOBAL_VAR_H__

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/
#include "lm_common.h"


/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  GLOBAL VARIABLES
 **********************/

/**********************
 *  GLOBAL PROTOTYPES
 **********************/
extern int32_t global_var_int[CFG_GLOBAL_VAR_MAX_NUM];
extern double global_var_real[CFG_GLOBAL_VAR_MAX_NUM];

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif
