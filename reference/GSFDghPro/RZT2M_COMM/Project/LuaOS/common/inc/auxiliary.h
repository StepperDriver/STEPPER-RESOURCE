#ifndef __AUXILIARY_H__
#define __AUXILIARY_H__

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/
#include <stdint.h>
#include <string.h>
/*********************
 *      DEFINES
 *********************/
#define STREAM_STR_SIZE(str) (strlen(str) + sizeof(uint16_t))

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  GLOBAL VARIABLES
 **********************/

/**********************
 *  GLOBAL PROTOTYPES
 **********************/
void stream_write_data(int8_t **dat, const void *src, int32_t len);
void stream_read_data(int8_t **dat, void *dst, int32_t len);
void stream_read_pointer(int8_t **dat, void **dst, int32_t len);
int32_t stream_write_string(int8_t **dat, const int8_t *src);
int32_t stream_read_string(int8_t **dat, int8_t **dst);

// int16_t int_to_string_len(int32_t num);

const int8_t *string_findchar(const int8_t *s, int8_t c, int32_t n);
const int8_t *string_revfindchar(const int8_t *s, int8_t c, int32_t n);
int8_t *concat_str_int(const int8_t *str, int num);

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif
