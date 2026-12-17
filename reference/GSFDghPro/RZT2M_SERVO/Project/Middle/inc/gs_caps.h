
#pragma once
#ifndef GS_CAPS_H
#define GS_CAPS_H

#include <stdint.h>
#include "gs_hw_inventory.h"
#include "gs_dev_table.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct
{
    uint16_t caps_version;

    uint32_t feature_bits0;
    uint32_t feature_bits1;

    uint16_t di_count;
    uint16_t do_count;
    uint16_t ai_count;
    uint16_t enc_count;

} gs_caps_snapshot_t;

void gs_caps_init_snapshot(void);
const gs_caps_snapshot_t* gs_caps_get(void);

#ifdef __cplusplus
}
#endif

#endif
