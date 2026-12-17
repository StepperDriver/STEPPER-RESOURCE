#include "gs_hw_inventory.h"

/* ---------------------------
 * Weak defaults (template)
 * ---------------------------
 * Replace by providing your own gs_hw_get_inventory()/gs_hw_get_caps()
 * in the board BSP layer.
 */
static const gs_hw_res_t kDefaultInvItems[] =
{
    /* Example template resources (edit per board) */
    { GS_HW_GPIO,    0, 0, 0u, -1, 0,  -1 },
    { GS_HW_GPIO,    1, 0, 0u, -1, 1,  -1 },
    { GS_HW_ADC,     0, 0, 0u, -1, -1, -1 },
    { GS_HW_ENCODER, 0, 0, 0u, -1, -1, -1 }
};

static const gs_hw_inventory_t kDefaultInv =
{
    .items = kDefaultInvItems,
    .count = sizeof(kDefaultInvItems) / sizeof(kDefaultInvItems[0])
};

static const gs_hw_caps_t kDefaultCaps =
{
    .gpio_in  = 2,
    .gpio_out = 0,
    .adc_ch   = 1,
    .enc_ch   = 1
};

#if defined(__GNUC__) || defined(__clang__)
__attribute__((weak))
#endif
const gs_hw_inventory_t* gs_hw_get_inventory(void)
{
    return &kDefaultInv;
}

#if defined(__GNUC__) || defined(__clang__)
__attribute__((weak))
#endif
const gs_hw_caps_t* gs_hw_get_caps(void)
{
    return &kDefaultCaps;
}

size_t gs_hw_count(gs_hw_type_e type)
{
    const gs_hw_inventory_t *inv = gs_hw_get_inventory();
    size_t n = 0;
    if (!inv || !inv->items) return 0;

    for (size_t i = 0; i < inv->count; ++i)
    {
        if (inv->items[i].type == type) n++;
    }
    return n;
}

const gs_hw_res_t* gs_hw_get_by_index(gs_hw_type_e type, uint16_t index)
{
    const gs_hw_inventory_t *inv = gs_hw_get_inventory();
    uint16_t k = 0;
    if (!inv || !inv->items) return (const gs_hw_res_t*)0;

    for (size_t i = 0; i < inv->count; ++i)
    {
        if (inv->items[i].type == type)
        {
            if (k == index) return &inv->items[i];
            k++;
        }
    }
    return (const gs_hw_res_t*)0;
}

const gs_hw_res_t* gs_hw_find(gs_hw_type_e type, uint16_t id)
{
    const gs_hw_inventory_t *inv = gs_hw_get_inventory();
    if (!inv || !inv->items) return (const gs_hw_res_t*)0;

    for (size_t i = 0; i < inv->count; ++i)
    {
        if (inv->items[i].type == type && inv->items[i].id == id)
        {
            return &inv->items[i];
        }
    }
    return (const gs_hw_res_t*)0;
}
