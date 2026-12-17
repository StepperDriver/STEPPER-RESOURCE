#pragma once
#ifndef GS_CFG_H
#define GS_CFG_H

#include <stdint.h>
#include "gs_dev_table.h"
#include "gs_props.h"
#include "gs_param_store.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Effective property getters:
 * precedence: runtime overrides (param store) > device-table TLV defaults
 */
int gs_cfg_get_u16(const gs_dev_instance_t *dev, uint16_t prop_id, uint16_t *out);
int gs_cfg_get_u32(const gs_dev_instance_t *dev, uint16_t prop_id, uint32_t *out);
int gs_cfg_get_i8 (const gs_dev_instance_t *dev, uint16_t prop_id, int8_t  *out);
int gs_cfg_get_i32(const gs_dev_instance_t *dev, uint16_t prop_id, int32_t *out);

#ifdef __cplusplus
}
#endif
#endif /* GS_CFG_H */
