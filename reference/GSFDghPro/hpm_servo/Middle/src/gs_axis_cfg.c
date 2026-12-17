#include "gs_axis_cfg.h"

#include <stddef.h>
#include <string.h>

#include "gs_param_store.h"

/* --------------------------------------------------------------------------
 * Internal helpers
 * -------------------------------------------------------------------------- */

static int gs_axis_cfg_field_supported(uint8_t field_id)
{
    switch (field_id)
    {
   
        return 1;
    default:
        return 0;
    }
}

int gs_axis_cfg_is_valid_axis(uint8_t axis_id)
{
    return (axis_id < (uint8_t)DEVICE_AXIS_NUM) ? 1 : 0;
}

void gs_axis_cfg_init_default(gs_axis_cfg_t *cfg)
{
    if (cfg == (gs_axis_cfg_t*)0)
    {
        return;
    }

    (void)memset(cfg, 0, sizeof(*cfg));

    cfg->motSpdLimitDeno = (uint8_t)GS_AXIS_CFG_DEFAULT_MOT_SPD_LIMIT_DENO;
    cfg->motSpdLimitMole = (uint8_t)GS_AXIS_CFG_DEFAULT_MOT_SPD_LIMIT_MOLE;

    cfg->press.enable_static_mode = (uint16_t)GS_PRESS_STATIC_MODE_ENABLE_DEFAULT;
    cfg->press.craft_type = (uint16_t)GS_PRESS_CRAFT_TYPE_DEFAULT;
    cfg->press.flexible_reset_step = (uint16_t)GS_PRESS_FLEXIBLE_RESET_STEP_DEFAULT;

    cfg->press.eact_src.psrc_sel    = (uint16_t)GS_PRESS_EACT_PSRC_SEL_DEFAULT;
    cfg->press.eact_src.vsrc_sel    = (uint16_t)GS_PRESS_EACT_VSRC_SEL_DEFAULT;
    cfg->press.eact_src.csrc_sel    = (uint16_t)GS_PRESS_EACT_CSRC_SEL_DEFAULT;
    cfg->press.eact_src.cmd_src_sel = (uint16_t)GS_PRESS_EACT_CMD_SRC_SEL_DEFAULT;

    cfg->press.force_src.psrc_sel    = (uint16_t)GS_PRESS_FORCE_PSRC_SEL_DEFAULT;
    cfg->press.force_src.vsrc_sel    = (uint16_t)GS_PRESS_FORCE_VSRC_SEL_DEFAULT;
    cfg->press.force_src.csrc_sel    = (uint16_t)GS_PRESS_FORCE_CSRC_SEL_DEFAULT;
    cfg->press.force_src.cmd_src_sel = (uint16_t)GS_PRESS_FORCE_CMD_SRC_SEL_DEFAULT;
}

void gs_axis_api_init(gs_axis_api_t *api)
{
    if (api == (gs_axis_api_t *)0)
    {
        return;
    }

    (void)memset(api, 0, sizeof(*api));
}

void gs_axis_cfg_init(gs_axis_cfg_t *cfg, uint8_t axis_id)
{
    if (cfg == (gs_axis_cfg_t*)0)
    {
        return;
    }

    gs_axis_cfg_init_default(cfg);
    cfg->axis_id = axis_id;
}

int gs_axis_cfg_validate(const gs_axis_cfg_t *cfg)
{
    if (cfg == (const gs_axis_cfg_t*)0)
    {
        return GS_AXIS_CFG_EINVAL;
    }

    if (!gs_axis_cfg_is_valid_axis(cfg->axis_id))
    {
        return GS_AXIS_CFG_ERANGE;
    }

    return GS_AXIS_CFG_OK;
}




