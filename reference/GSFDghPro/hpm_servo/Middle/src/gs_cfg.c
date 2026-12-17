#include "gs_cfg.h"
#include "gs_drv_registry.h"

static uint16_t dev_cls(const gs_dev_instance_t *dev) { return (uint16_t)dev->cls; }
static uint16_t dev_inst(const gs_dev_instance_t *dev){ return (uint16_t)dev->instance; }

int gs_cfg_get_u16(const gs_dev_instance_t *dev, uint16_t prop_id, uint16_t *out)
{
    if (!dev || !out) return -10;
    if (gs_param_get_u16(dev_cls(dev), dev_inst(dev), prop_id, out) == 0) return 0;
    if (dev->props) return gs_prop_get_u16(dev->props, prop_id, out);
    return -1;
}
int gs_cfg_get_u32(const gs_dev_instance_t *dev, uint16_t prop_id, uint32_t *out)
{
    if (!dev || !out) return -10;
    if (gs_param_get_u32(dev_cls(dev), dev_inst(dev), prop_id, out) == 0) return 0;
    if (dev->props) return gs_prop_get_u32(dev->props, prop_id, out);
    return -1;
}
int gs_cfg_get_i8(const gs_dev_instance_t *dev, uint16_t prop_id, int8_t *out)
{
    if (!dev || !out) return -10;
    if (gs_param_get_i8(dev_cls(dev), dev_inst(dev), prop_id, out) == 0) return 0;
    if (dev->props) return gs_prop_get_i8(dev->props, prop_id, out);
    return -1;
}
int gs_cfg_get_i32(const gs_dev_instance_t *dev, uint16_t prop_id, int32_t *out)
{
    if (!dev || !out) return -10;
    if (gs_param_get_i32(dev_cls(dev), dev_inst(dev), prop_id, out) == 0) return 0;
    if (dev->props) return gs_prop_get_i32(dev->props, prop_id, out);
    return -1;
}
