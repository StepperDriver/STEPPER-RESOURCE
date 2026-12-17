#ifndef __RELAY_PACHET_H__
#define __RELAY_PACHET_H__

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/
#include <stdint.h>
#include <stdbool.h>

#include "rqueue.h"
#include "share_mem_def.h"


/*********************
 *      DEFINES
 *********************/
#define RELAY_PACKET_DATA_LEN  600
#define RELAY_PACKET_BUFF_SIZE 2

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  GLOBAL VARIABLES
 **********************/

/**********************
 *  GLOBAL PROTOTYPES
 **********************/
void relay_packet_init();
int16_t relay_packet_req_wr(int8_t *dat, uint16_t len);
int16_t relay_packet_req_rd(int8_t *dat, uint16_t len, uint16_t *rlen);
int16_t relay_packet_resp_wr(int8_t *dat, uint16_t len);
int16_t relay_packet_resp_rd(int8_t *dat, uint16_t len, uint16_t *rlen);

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif
