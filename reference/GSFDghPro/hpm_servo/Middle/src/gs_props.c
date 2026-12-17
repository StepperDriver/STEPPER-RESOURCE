#include "gs_props.h"
#include <string.h>

const gs_prop_t* gs_prop_find(const gs_prop_list_t *list, uint16_t id)
{
    if (!list || !list->items) return (const gs_prop_t*)0;
    for (size_t i = 0; i < list->count; ++i)
    {
        if (list->items[i].id == id)
            return &list->items[i];
    }
    return (const gs_prop_t*)0;
}

static int gs_prop__copy(const gs_prop_list_t *list, uint16_t id, void *out, size_t sz)
{
    const gs_prop_t *p = gs_prop_find(list, id);
    if (!p) return -1;
    if (!p->val) return -2;
    if ((size_t)p->len != sz) return -3;
    memcpy(out, p->val, sz);
    return 0;
}

int gs_prop_get_u8(const gs_prop_list_t *list, uint16_t id, uint8_t *out)
{
    if (!out) return -10;
    return gs_prop__copy(list, id, out, sizeof(uint8_t));
}
int gs_prop_get_u16(const gs_prop_list_t *list, uint16_t id, uint16_t *out)
{
    if (!out) return -10;
    return gs_prop__copy(list, id, out, sizeof(uint16_t));
}
int gs_prop_get_u32(const gs_prop_list_t *list, uint16_t id, uint32_t *out)
{
    if (!out) return -10;
    return gs_prop__copy(list, id, out, sizeof(uint32_t));
}
int gs_prop_get_i8(const gs_prop_list_t *list, uint16_t id, int8_t *out)
{
    if (!out) return -10;
    return gs_prop__copy(list, id, out, sizeof(int8_t));
}
int gs_prop_get_i32(const gs_prop_list_t *list, uint16_t id, int32_t *out)
{
    if (!out) return -10;
    return gs_prop__copy(list, id, out, sizeof(int32_t));
}
