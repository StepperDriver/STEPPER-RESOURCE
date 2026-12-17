#pragma once
#ifndef GS_PROPS_H
#define GS_PROPS_H

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum
{
    GS_PROP_ENC_TYPE  = 0x0001, /* U16 */
    GS_PROP_CPR       = 0x0002, /* U32 counts-per-rev */
    GS_PROP_DIR       = 0x0003, /* I8  (+1 / -1) */
    GS_PROP_ZERO      = 0x0004, /* I32 */

    /* Example serial-encoder properties */
    GS_PROP_SSI_BITS  = 0x0101, /* U16 */
    GS_PROP_SSI_MODE  = 0x0102, /* U8  */
    GS_PROP_BISS_CRC  = 0x0201, /* U8  */
} gs_prop_id_e;

typedef struct
{
    uint16_t id;
    uint16_t len;
    const void *val;
} gs_prop_t;

typedef struct
{
    const gs_prop_t *items;
    size_t count;
} gs_prop_list_t;

/* Find raw property entry; returns NULL if not found. */
const gs_prop_t* gs_prop_find(const gs_prop_list_t *list, uint16_t id);

/* Typed getters (return 0 on success, negative on not found / bad len) */
int gs_prop_get_u8 (const gs_prop_list_t *list, uint16_t id, uint8_t  *out);
int gs_prop_get_u16(const gs_prop_list_t *list, uint16_t id, uint16_t *out);
int gs_prop_get_u32(const gs_prop_list_t *list, uint16_t id, uint32_t *out);
int gs_prop_get_i8 (const gs_prop_list_t *list, uint16_t id, int8_t   *out);
int gs_prop_get_i32(const gs_prop_list_t *list, uint16_t id, int32_t  *out);

#ifdef __cplusplus
}
#endif
#endif /* GS_PROPS_H */
