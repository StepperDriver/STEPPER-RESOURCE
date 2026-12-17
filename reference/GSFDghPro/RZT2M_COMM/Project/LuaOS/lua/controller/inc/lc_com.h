#ifndef __LC_COM_H__
#define __LC_COM_H__

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/
#include "lc_common.h"


/*********************
 *      DEFINES
 *********************/
#define IS_DIRECT_VISIT_ADDR 0

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  GLOBAL VARIABLES
 **********************/

/**********************
 *  GLOBAL PROTOTYPES
 **********************/
int16_t lc_com_init();
int16_t lc_com_send(int8_t *dat, uint16_t len);
int16_t lc_com_rece(int8_t *dat, uint16_t len, uint16_t *rlen);

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif
