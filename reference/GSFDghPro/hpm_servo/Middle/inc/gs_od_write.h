#pragma once
#ifndef GS_OD_WRITE_H
#define GS_OD_WRITE_H

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Minimal "OD write" helper:
 * Use this from CoE/CANopen OD write callbacks to persist parameters and apply.
 *
 * cls/instance identifies which device instance is being configured.
 * prop_id identifies which TLV property is being set (GS_PROP_*).
 * value points to the raw typed payload.
 */
int gs_od_write_u16(uint16_t cls, uint16_t instance, int16_t n_enc_chl,uint16_t prop_id, uint16_t v);
int gs_od_write_u32(uint16_t cls, uint16_t instance, int16_t n_enc_chl,uint16_t prop_id, uint32_t v);
int gs_od_write_i8 (uint16_t cls, uint16_t instance, int16_t n_enc_chl,uint16_t prop_id, int8_t  v);
int gs_od_write_i32(uint16_t cls, uint16_t instance, int16_t n_enc_chl,uint16_t prop_id, int32_t v);

#ifdef __cplusplus
}
#endif
#endif
