/* Axis-specific position comparison: FRAM, ARM ordering, FPGA register write.
 * Hardware addresses are resolved exclusively through g_fpga_map.
 * SDO dispatch remains in inter_opfunction.c, not in this module.
 */
#include "gs_pos_cmp.h"
#include "gs_device_manager.h"
#include "gs_param_store.h"
#include "PrmMacroDef.h"
#include "spiFramOpt.h"
#include "shm_io.h"
#include <string.h>

/* Bind the two fixed FRAM parameter blocks to the axis-owned compare state.
 * FPGA register pointers remain exclusively in g_fpga_map.
 */
static void gs_pos_cmp_fram_addr_init(gs_pos_cmp_t *state, uint8_t module)
{
    gs_pos_cmp_fram_addr_t *addr = &state->fram_addr;

    if (module == 0U)
    {
        addr->ctrl_low  = PRM_CMP1_REG_CTRL_LOW;
        addr->ctrl_high = PRM_CMP1_REG_CTRL_HIGH;
        addr->pos_num   = PRM_CMP1_POS_NUM;
        addr->pulse_ctrl = PRM_CMP1_PULSE_CTRL;
        addr->start_low = PRM_CMP1_POS_START_LOW;
        addr->start_high = PRM_CMP1_POS_START_HIGH;
        addr->init_low = PRM_CMP1_POS_INIT_LOW;
        addr->init_high = PRM_CMP1_POS_INIT_HIGH;
    }
    else
    {
        addr->ctrl_low  = PRM_CMP2_REG_CTRL_LOW;
        addr->ctrl_high = PRM_CMP2_REG_CTRL_HIGH;
        addr->pos_num   = PRM_CMP2_POS_NUM;
        addr->pulse_ctrl = PRM_CMP2_PULSE_CTRL;
        addr->start_low = PRM_CMP2_POS_START_LOW;
        addr->start_high = PRM_CMP2_POS_START_HIGH;
        addr->init_low = PRM_CMP2_POS_INIT_LOW;
        addr->init_high = PRM_CMP2_POS_INIT_HIGH;
    }
}

/* The original FRAM position table is indexed by 16-bit words; each entry is 32 bits. */
static uint32_t gs_pos_cmp_fram_address(uint8_t module, uint8_t point_index)
{
    return (uint32_t)SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255
         - (((uint32_t)module * GS_POS_CMP_MAX_POINTS + point_index) * 2U);
}

static int gs_pos_cmp_lookup(int16_t axis, uint8_t module,
                             gs_pos_cmp_t **state, volatile FpgaPosCmpMap **hw)
{
    AxisFpgaMap *axis_map;
    if ((axis < 0) || (axis >= DEVICE_AXIS_NUM) || (module >= GS_POS_CMP_MODULES))
        return GS_POS_CMP_ERR_PARAM;
    /* Explicitly reject unmapped axes before the mapping accessor indexes. */
    if ((g_fpga_map.axis[axis].n_axis < 0) ||
        (g_fpga_map.axis[axis].n_axis >= DEVICE_AXIS_NUM))
        return GS_POS_CMP_ERR_FPGA;
    axis_map = gs_fpga_axis_map_get(axis);
    if ((axis_map == NULL) || (axis_map->pos_cmp[module].pos_data == NULL) ||
        (axis_map->pos_cmp[module].pos_num == NULL) )
        return GS_POS_CMP_ERR_FPGA;
    if (state != NULL)
        *state = &get_axis_ctl(axis)->pos_cmp[module];
    if (hw != NULL)
        *hw = &axis_map->pos_cmp[module];
    return GS_POS_CMP_OK;
}

/* Validate and sort BEFORE any FPGA RAM write so failed SDO writes are atomic
 * with respect to the active comparison table.  All ordering is signed int32.
 * D4: 0 increment, 1 absolute. D5: 1 equal-interval (use configured order).
 */
static int gs_pos_cmp_prepare(const gs_pos_cmp_t *state, uint16_t ctrl,
                               int32_t sorted[GS_POS_CMP_MAX_POINTS])
{
    uint16_t i;
    if (state->point_num > GS_POS_CMP_MAX_POINTS)
        return GS_POS_CMP_ERR_PARAM;
    if (((ctrl & 0x0010U) == 0U) && (state->point_num > 1U))
        return GS_POS_CMP_ERR_MODE;

    memcpy(sorted, state->sdo_point, sizeof(state->sdo_point));
    if ((ctrl & 0x0030U) != 0x0010U) /* not absolute-position table */
        return GS_POS_CMP_OK;

    for (i = 1; i < state->point_num; ++i)
    {
        int32_t insert = sorted[i];
        uint16_t j = i;
        while ((j > 0U) && (sorted[j - 1U] > insert))
        {
            sorted[j] = sorted[j - 1U];
            --j;
        }
        sorted[j] = insert;
    }
    for (i = 1; i < state->point_num; ++i)
        if (sorted[i] == sorted[i - 1U])
            return GS_POS_CMP_ERR_DUP;
    return GS_POS_CMP_OK;
}

static int gs_pos_cmp_apply(int16_t axis, uint8_t module, uint16_t ctrl)
{
    gs_pos_cmp_t *state;
    volatile FpgaPosCmpMap *hw;
    int32_t sorted[GS_POS_CMP_MAX_POINTS];
    uint16_t i;
    int rc = gs_pos_cmp_lookup(axis, module, &state, &hw);
    if (rc != GS_POS_CMP_OK)
        return rc;
    rc = gs_pos_cmp_prepare(state, ctrl, sorted);
    if (rc != GS_POS_CMP_OK)
        return rc;

    memcpy(state->sorted_point, sorted, sizeof(sorted));
    /* Disarm the count while replacing the table, then publish the new count. */
    *hw->pos_num = 0U;
    *hw->pos_ram_addr = hw->ram_start_addr;
    for (i = 0U; i < state->point_num; ++i)
    {
        uint32_t word = (uint32_t)state->sorted_point[i];
        *hw->pos_data = (uint16_t)(word & 0xFFFFU);
        *hw->pos_data = (uint16_t)(word >> 16);
        *hw->pos_data = 0U; /* FPGA config, reserved */
        *hw->pos_data = 0U; /* FPGA config, reserved */
    }
    *hw->pos_num = state->point_num;
    shm_write_u16(axis, (module == 0U) ? SHM_F_POS_CMP1_NUM : SHM_F_POS_CMP2_NUM,
                  state->point_num);

    return GS_POS_CMP_OK;
}

void gs_pos_cmp_init(int16_t axis)
{
    uint8_t module;
    /* Called by gs_device_manager_init() after clearing each axis_ctl. */
    for (module = 0U; module < GS_POS_CMP_MODULES; ++module)
    {
        gs_pos_cmp_t *state;
        volatile FpgaPosCmpMap *hw;
        uint16_t cnt, ctrl_low, ctrl_high, val;
        uint8_t i;
        if (gs_pos_cmp_lookup(axis, module, &state, &hw) != GS_POS_CMP_OK)
            continue; /* unmapped FPGA axis: never dereference null regs */
        gs_pos_cmp_fram_addr_init(state, module);
        *hw->reg_ctrl_low = 0U; /* keep compare disabled throughout restore */
        *hw->pos_num = 0U;
        SclFramInit_Read16((uint8_t)axis, state->fram_addr.ctrl_low, &ctrl_low);
        SclFramInit_Read16((uint8_t)axis, state->fram_addr.ctrl_high, &ctrl_high);
        SclFramInit_Read16((uint8_t)axis, state->fram_addr.pos_num, &cnt);
        SclFramInit_Read16((uint8_t)axis, state->fram_addr.pulse_ctrl, &val);
        *hw->pulse_ctrl = val;
        SclFramInit_Read16((uint8_t)axis, state->fram_addr.start_low, &val);
        *hw->start_low = val;
        SclFramInit_Read16((uint8_t)axis, state->fram_addr.start_high, &val);
        *hw->start_high = val;
        SclFramInit_Read16((uint8_t)axis, state->fram_addr.init_low, &val);
        *hw->pos_init_low = val;
        SclFramInit_Read16((uint8_t)axis, state->fram_addr.init_high, &val);
        *hw->pos_init_high = val;

        for (i = 0U; i < GS_POS_CMP_MAX_POINTS; ++i)
        {
            uint32_t word;
            SclFramInit_Read32((uint8_t)axis, gs_pos_cmp_fram_address(module, i), &word);
            state->sdo_point[i] = (int32_t)word;
        }
        state->loaded = 1U;
        state->point_num = (cnt <= GS_POS_CMP_MAX_POINTS) ? cnt : 0U;
        /* Invalid legacy FRAM tables do not enable an unsafe comparison. */
        if (gs_pos_cmp_apply(axis, module, ctrl_low) != GS_POS_CMP_OK)
        {
            state->point_num = 0U;
            (void)gs_pos_cmp_apply(axis, module, ctrl_low);
        }
        /* The hardware control register is enabled only after the table loads. */
        *hw->reg_ctrl_high = ctrl_high;
        *hw->reg_ctrl_low = ctrl_low;
    }
}

int gs_pos_cmp_set_count(int16_t axis, uint8_t module, uint16_t count)
{
    gs_pos_cmp_t *state;
    volatile FpgaPosCmpMap *hw;
    uint16_t old;
    int rc;
    if (count > GS_POS_CMP_MAX_POINTS)
        return GS_POS_CMP_ERR_PARAM;
    rc = gs_pos_cmp_lookup(axis, module, &state, &hw);
    if (rc != GS_POS_CMP_OK)
        return rc;
    old = state->point_num;
    state->point_num = count;
    *hw->pos_num = state->point_num;
    if (rc != GS_POS_CMP_OK)
        state->point_num = old;
    return rc;
}

int gs_pos_cmp_set_point(int16_t axis, uint8_t module, uint8_t point_index, int32_t value)
{
    gs_pos_cmp_t *state;
    volatile FpgaPosCmpMap *hw;
    int32_t old;
    int rc;
    if (point_index >= GS_POS_CMP_MAX_POINTS)
        return GS_POS_CMP_ERR_PARAM;
    rc = gs_pos_cmp_lookup(axis, module, &state, &hw);
    if (rc != GS_POS_CMP_OK)
        return rc;
    old = state->sdo_point[point_index];
    state->sdo_point[point_index] = value;
    if (point_index < state->point_num)
    {
        rc = gs_pos_cmp_apply(axis, module, *hw->reg_ctrl_low);
        if (rc != GS_POS_CMP_OK)
            state->sdo_point[point_index] = old;
    }
    return rc;
}

int gs_pos_cmp_get_count(int16_t axis, uint8_t module, uint16_t *count)
{
    gs_pos_cmp_t *state;
    int rc;
    if (count == NULL) return GS_POS_CMP_ERR_PARAM;
    rc = gs_pos_cmp_lookup(axis, module, &state, NULL);
    if (rc != GS_POS_CMP_OK) return rc;
    *count = state->point_num;
    return GS_POS_CMP_OK;
}
int gs_pos_cmp_get_point(int16_t axis, uint8_t module, uint8_t point_index, int32_t *value)
{
    gs_pos_cmp_t *state;
    int rc;
    if ((value == NULL) || (point_index >= GS_POS_CMP_MAX_POINTS))
        return GS_POS_CMP_ERR_PARAM;
    rc = gs_pos_cmp_lookup(axis, module, &state, NULL);
    if (rc != GS_POS_CMP_OK) return rc;
    *value = state->sdo_point[point_index];
    return GS_POS_CMP_OK;
}

int gs_pos_cmp_fram_read_count(int16_t axis, uint8_t module, uint16_t *count)
{
    gs_pos_cmp_t *state;
    if (count == NULL)
        return GS_POS_CMP_ERR_PARAM;
    if (gs_pos_cmp_lookup(axis, module, &state, NULL) != GS_POS_CMP_OK)
        return GS_POS_CMP_ERR_PARAM;
    SclFramInit_Read16((uint8_t)axis, state->fram_addr.pos_num, count);
    return GS_POS_CMP_OK;
}
int gs_pos_cmp_fram_read_point(int16_t axis, uint8_t module, uint8_t point_index, int32_t *value)
{
    uint32_t word;
    if ((value == NULL) || (point_index >= GS_POS_CMP_MAX_POINTS) ||
        (gs_pos_cmp_lookup(axis, module, NULL, NULL) != GS_POS_CMP_OK))
        return GS_POS_CMP_ERR_PARAM;
    SclFramInit_Read32((uint8_t)axis, gs_pos_cmp_fram_address(module, point_index), &word);
    *value = (int32_t)word;
    return GS_POS_CMP_OK;
}
int gs_pos_cmp_fram_save_count(int16_t axis, uint8_t module)
{
    gs_pos_cmp_t *state;
    uint16_t cnt;
    if (gs_pos_cmp_lookup(axis, module, &state, NULL) != GS_POS_CMP_OK)
        return GS_POS_CMP_ERR_PARAM;
    cnt = state->point_num;
    SclFram_Write16((uint8_t)axis, state->fram_addr.pos_num, &cnt);
    return GS_POS_CMP_OK;
}
int gs_pos_cmp_fram_save_point(int16_t axis, uint8_t module, uint8_t point_index)
{
    int32_t value;
    uint32_t word;
    if (gs_pos_cmp_get_point(axis, module, point_index, &value) != GS_POS_CMP_OK)
        return GS_POS_CMP_ERR_PARAM;
    word = (uint32_t)value;
    SclFram_Write32((uint8_t)axis, gs_pos_cmp_fram_address(module, point_index), &word);
    return GS_POS_CMP_OK;
}
