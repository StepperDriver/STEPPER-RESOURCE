#ifndef GS_POS_CMP_H
#define GS_POS_CMP_H

#include <stdint.h>
#include "gs_axis_cfg.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Module 0 = FPGA compare output 1; module 1 = output 2. */
enum {
    GS_POS_CMP_OK = 0,
    GS_POS_CMP_ERR_PARAM = -1,
    GS_POS_CMP_ERR_MODE = -2,
    GS_POS_CMP_ERR_DUP = -3,
    GS_POS_CMP_ERR_FPGA = -4,
};

/* Call after gs_axis_ctl_t has been zero-initialized and FPGA is accessible. */
void gs_pos_cmp_init(int16_t axis);

int gs_pos_cmp_set_count(int16_t axis, uint8_t module, uint16_t count);
int gs_pos_cmp_set_point(int16_t axis, uint8_t module, uint8_t point_index, int32_t value);
int gs_pos_cmp_get_count(int16_t axis, uint8_t module, uint16_t *count);
int gs_pos_cmp_get_point(int16_t axis, uint8_t module, uint8_t point_index, int32_t *value);

/* FRAM commands are explicit, preserving the project's RAM/FRAM SDO semantics. */
int gs_pos_cmp_fram_read_count(int16_t axis, uint8_t module, uint16_t *count);
int gs_pos_cmp_fram_read_point(int16_t axis, uint8_t module, uint8_t point_index, int32_t *value);
int gs_pos_cmp_fram_save_count(int16_t axis, uint8_t module);
int gs_pos_cmp_fram_save_point(int16_t axis, uint8_t module, uint8_t point_index);

#ifdef __cplusplus
}
#endif
#endif /* GS_POS_CMP_H */
