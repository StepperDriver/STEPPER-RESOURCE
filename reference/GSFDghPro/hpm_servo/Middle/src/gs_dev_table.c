#include "gs_dev_table.h"

/* ---------------------------
 * Weak default device table
 * ---------------------------
 * Override gs_dev_get_table() in BSP to define your real devices.
 */
static const gs_dev_res_ref_t kEnc0Res[] =
{
    { GS_HW_ENCODER, 0, GS_ROLE_ENC_CAPTURE }, /* encoder channel 0 */
    { GS_HW_GPIO, 0, GS_ROLE_ENC_A }, /* example: A */
    { GS_HW_GPIO, 1, GS_ROLE_ENC_B }  /* example: B */
};

static const gs_dev_instance_t kDefaultDevices[] =
{
    { GS_DRV_CLASS_AXIS1_FIRST_ENCODER, 0u, 0 /* dev_type=enc_type */, 0u, kEnc0Res, sizeof(kEnc0Res)/sizeof(kEnc0Res[0]), (const gs_prop_list_t*)0 }
};

static const gs_dev_table_t kDefaultTable =
{
    .items = kDefaultDevices,
    .count = sizeof(kDefaultDevices)/sizeof(kDefaultDevices[0])
};

#if defined(__GNUC__) || defined(__clang__)
__attribute__((weak))
#endif
const gs_dev_table_t* gs_dev_get_table(void)
{
    return &kDefaultTable;
}

const gs_dev_instance_t* gs_dev_find(gs_drv_class_e cls, uint16_t instance)
{
    const gs_dev_table_t *t = gs_dev_get_table();
    if (!t || !t->items) return (const gs_dev_instance_t*)0;

    for (size_t i = 0; i < t->count; ++i)
    {
        if (t->items[i].cls == cls && t->items[i].instance == instance)
        {
            return &t->items[i];
        }
    }
    return (const gs_dev_instance_t*)0;
}

size_t gs_dev_resolve_resources(const gs_dev_instance_t *dev,
                                gs_hw_res_t *out_buf,
                                size_t out_cap)
{
    size_t n = 0;
    if (!dev || !out_buf || out_cap == 0u) return 0u;

    for (size_t i = 0; i < dev->res_count; ++i)
    {
        const gs_dev_res_ref_t *rr = &dev->res[i];
        const gs_hw_res_t *full = gs_hw_find(rr->type, rr->id);
        if (full)
        {
            if (n < out_cap)
            {
                out_buf[n] = *full;
            out_buf[n].flags |= rr->role;
            n++;
            }
        }
    }
    return n;
}
