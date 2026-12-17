#include "gs_hw_roles.h"
#pragma once
#ifndef GS_DEV_TABLE_H
#define GS_DEV_TABLE_H

#include <stdint.h>
#include <stddef.h>
#include "gs_drv_registry.h"
#include "gs_hw_inventory.h"
#include "gs_props.h"

#ifdef __cplusplus
extern "C" {
#endif

/* A lightweight "device-tree like" instance record. */

/* Resource reference (points into the board inventory by (type,id)). */
typedef struct
{
    gs_hw_type_e type;
    uint16_t     id;
    uint32_t     role;   /* GS_ROLE_* flags */
} gs_dev_res_ref_t;

/* Device instance record. */
typedef struct
{
    gs_drv_class_e         cls;        /* peripheral class: encoder/uart/... */
    uint16_t               instance;   /* 0..N-1 within that class */

    int16_t                dev_type;   /* class-specific type (e.g., encoder enc_type) */
    uint16_t               flags;      /* reserved */

    const gs_dev_res_ref_t *res;       /* resource references */
    size_t                 res_count;

    const gs_prop_list_t   *props;     /* optional TLV properties */
} gs_dev_instance_t;

typedef struct
{
    const gs_dev_instance_t *items;
    size_t count;
} gs_dev_table_t;

/* Board provides static device table (weak default exists). */
const gs_dev_table_t* gs_dev_get_table(void);

/* Query helpers */
const gs_dev_instance_t* gs_dev_find(gs_drv_class_e cls, uint16_t instance);

/* Resolve a device's resource references into full inventory descriptors.
 * The returned list is written into out_buf (caller-owned).
 * @return number of resolved resources written.
 */
size_t gs_dev_resolve_resources(const gs_dev_instance_t *dev,
                                gs_hw_res_t *out_buf,
                                size_t out_cap);

#ifdef __cplusplus
}
#endif
#endif /* GS_DEV_TABLE_H */
