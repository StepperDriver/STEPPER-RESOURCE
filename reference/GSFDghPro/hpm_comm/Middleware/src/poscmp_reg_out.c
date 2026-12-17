#include "poscmp_reg_out.h"
#include "poscmp_reg_out_port.h"

#include "gs_device_manager.h"
#include "cia402_port.h"
#include "cia402_port_cfg.h"
#include "shm_io.h"

#define BIT_U16(n) ((uint16_t)(1u << (n)))

/*
 * 0x20AD Configures the Position Compare IO Output, UNSIGNED16, bit control.
 * Low 8 bits  -> position compare channel 1
 * High 8 bits -> position compare channel 2
 *
 * Bit0 : 0 = compare off, 1 = compare on
 * Bit1 : 0 = absolute compare, 1 = incremental compare
 * Bit3 : 0 = pulse output,     1 = inverted(toggle) output
 */
#define PCOM20AD_CH1_ENABLE          BIT_U16(0)
#define PCOM20AD_CH1_INCREMENTAL     BIT_U16(1)
#define PCOM20AD_CH1_TOGGLE_OUT      BIT_U16(3)
#define PCOM20AD_CH2_ENABLE          BIT_U16(8)
#define PCOM20AD_CH2_INCREMENTAL     BIT_U16(9)
#define PCOM20AD_CH2_TOGGLE_OUT      BIT_U16(11)

/*
 * 0x20AE The Position Compare Status, UNSIGNED16, bit control.
 * Bit0 : 0 = compare function not enabled, 1 = compare function enabled
 */
#define PCOM20AE_CH1_ENABLED         BIT_U16(0)
#define PCOM20AE_CH2_ENABLED         BIT_U16(8)

/* Software maintained event toggle, kept in the spare bits of each byte. */
#define PCOM20AE_CH1_TOGGLE          BIT_U16(6)
#define PCOM20AE_CH2_TOGGLE          BIT_U16(14)


/* Position table RAM: one compare point uses two 16bit cells, low word first. */
#define POSCMP_RAM_WORDS_PER_POINT   (2u)


const PosCmp_ChannelHwConfig_t poscmp_hw_cfg[POSCMP_OUT_NUM] = {
    { .cmp_src = POSCMP_SRC_PULSE_OUT, .out_init_level = 0u, .out_sel = 0u, .cmp_mode = POSCMP_MODE_POS_TABLE,
      .cmp_dir = POSCMP_DIR_BOTH, .time_scale = POSCMP_TIME_SCALE_1US, .pulse_width = 10u, .pulse_num = 0u },
    { .cmp_src = POSCMP_SRC_PULSE_OUT, .out_init_level = 0u, .out_sel = 0u, .cmp_mode = POSCMP_MODE_POS_TABLE,
      .cmp_dir = POSCMP_DIR_BOTH, .time_scale = POSCMP_TIME_SCALE_1US, .pulse_width = 10u, .pulse_num = 0u }
};

static uint16_t rd16(__I uint16_t *p) { return (p != 0) ? *p : 0u; }

static void wr16(__IO uint16_t *p, uint16_t v) { if (p != 0) { *p = v; } }

/* 32bit registers are byte-addressed as two 16bit cells, same as Trig_Pos_offset. */
static void wr32(__IO uint16_t *p, int32_t v)
{
    if (p == 0) { return; }
    *(vUint16 *)p       = (uint16_t)((uint32_t)v & 0x0000FFFFu);
    *(((vUint16 *)p) + 1) = (uint16_t)((uint32_t)v >> 16);
}

static bool valid_channel(PosCmp_Channel_t ch)
{
    return (ch == POSCMP_CHANNEL_1) || (ch == POSCMP_CHANNEL_2);
}

static unsigned channel_index(PosCmp_Channel_t ch)
{
    return (ch == POSCMP_CHANNEL_2) ? 1u : 0u;
}

static __IO PosCmp_Ctrl_t *ctrl_ptr(const PosCmp_Reg_t *reg, PosCmp_Channel_t ch)
{
    if (reg == 0) { return 0; }
    return reg->Cmp_Ctrl[channel_index(ch)];
}

static __IO uint16_t *pos_num_ptr(const PosCmp_Reg_t *reg, PosCmp_Channel_t ch)
{
    if (reg == 0) { return 0; }
    return reg->Cmp_Pos_Num[channel_index(ch)];
}

static uint16_t get_20ad(uint16_t axis)
{
    return poscmp_port_get_position_compare_ctrl_20ad(axis);
}

static uint16_t get_20ae(uint16_t axis)
{
    return poscmp_port_get_position_compare_status_20ae(axis);
}

/* ================================================================
 * 0x20AD decoding
 * ================================================================ */

static bool bus_enabled(uint16_t cmd20ad, PosCmp_Channel_t ch)
{
    return (ch == POSCMP_CHANNEL_2) ? ((cmd20ad & PCOM20AD_CH2_ENABLE) != 0u)
                                    : ((cmd20ad & PCOM20AD_CH1_ENABLE) != 0u);
}

/* 0x20AD bit1/bit9: 0 = absolute compare, 1 = incremental compare.
 * reg_ctrl D[4] enc_type: 0 = incremental position, 1 = absolute position.
 */
static PosCmp_EncType_t bus_enc_type(uint16_t cmd20ad, PosCmp_Channel_t ch)
{
    const uint16_t mask = (ch == POSCMP_CHANNEL_2) ? PCOM20AD_CH2_INCREMENTAL : PCOM20AD_CH1_INCREMENTAL;
    return ((cmd20ad & mask) != 0u) ? POSCMP_ENC_INCREMENTAL : POSCMP_ENC_ABSOLUTE;
}

/* 0x20AD bit3/bit11: 0 = pulse output, 1 = inverted output.
 * reg_ctrl D[7:6] out_mode: 0 = pulse, 1 = level toggle, 2 = set level.
 */
static PosCmp_OutMode_t bus_out_mode(uint16_t cmd20ad, PosCmp_Channel_t ch)
{
    const uint16_t mask = (ch == POSCMP_CHANNEL_2) ? PCOM20AD_CH2_TOGGLE_OUT : PCOM20AD_CH1_TOGGLE_OUT;
    return ((cmd20ad & mask) != 0u) ? POSCMP_OUT_TOGGLE : POSCMP_OUT_PULSE;
}

static uint16_t bus_status_enabled_mask(PosCmp_Channel_t ch)
{
    return (ch == POSCMP_CHANNEL_2) ? PCOM20AE_CH2_ENABLED : PCOM20AE_CH1_ENABLED;
}

static uint16_t bus_status_toggle_mask(PosCmp_Channel_t ch)
{
    return (ch == POSCMP_CHANNEL_2) ? PCOM20AE_CH2_TOGGLE : PCOM20AE_CH1_TOGGLE;
}

static uint16_t bus_status_channel_mask(PosCmp_Channel_t ch)
{
    return (ch == POSCMP_CHANNEL_2) ? PCOM20AE_CH2_MASK : PCOM20AE_CH1_MASK;
}

/* ================================================================
 * Hardware status read back
 * ================================================================ */

static uint16_t read_cmp_ctrl(const PosCmp_Reg_t *reg, PosCmp_Channel_t ch)
{
    __IO PosCmp_Ctrl_t *p = ctrl_ptr(reg, ch);

    if (p == 0) {
        return 0u;
    }
    return p->Value;
}

/* reg_ctrl D[15] cmp_on is the only "compare is enabled" evidence in the FPGA map. */
static bool cmp_on_is_set(const PosCmp_Reg_t *reg, PosCmp_Channel_t ch)
{
    PosCmp_Ctrl_t c;

    if (ctrl_ptr(reg, ch) == 0) {
        return false;
    }

    c.Value = read_cmp_ctrl(reg, ch);
    return (c.Bit.Cmp_On != 0u);
}

static void publish_20ae_from_hw_status(uint16_t axis,
                                        PosCmp_Channel_t ch,
                                        bool active,
                                        bool toggle_state)
{
    uint16_t channel_status = 0u;

    if (active) {
        channel_status |= bus_status_enabled_mask(ch);
    }

    if (toggle_state) {
        channel_status |= bus_status_toggle_mask(ch);
    }

    /* The port merges only this channel's bits into the shared 0x20AE. */
    poscmp_port_set_position_compare_status_20ae(axis,
                                                 bus_status_channel_mask(ch),
                                                 channel_status);
}

static void reset_channel_runtime(PosCmp_Runtime_t *runtime, unsigned ci, uint16_t cnt)
{
    if (runtime == 0) { return; }
    runtime->last_pos_count[ci] = cnt;
    runtime->toggle[ci] = 0u;
    runtime->pos_count_initialized[ci] = true;
}

/* ================================================================
 * Hardware write helpers
 * ================================================================ */

/* cmp_on only takes effect together with cmp_on_mask, D[11:0] stay untouched
 * because Config_Mask is written as 0 here.
 */
static bool set_hw_enable(PosCmp_Reg_t *reg, PosCmp_Channel_t channel, bool enable)
{
    __IO PosCmp_Ctrl_t *p;
    PosCmp_Ctrl_t c;

    if (reg == 0) { return false; }

    p = ctrl_ptr(reg, channel);
    if (p == 0) { return false; }

    c.Value = p->Value;
    c.Bit.Config_Mask = 0u;
    c.Bit.Cmp_On_Mask = 1u;
    c.Bit.Cmp_On = enable ? 1u : 0u;
    p->Value = c.Value;

    return true;
}

/* Position table RAM is written by indirect addressing: ram_addr then ram_data. */
static void write_pos_table(PosCmp_Reg_t *reg,
                            PosCmp_Channel_t channel,
                            const PosCmp_PointCfg_t *point_cfg)
{
    const unsigned ri = channel_index(channel);
    uint16_t addr = 0u;

    if ((reg->Cmp_Ram_Addr[ri] == 0) || (reg->Cmp_Ram_Data[ri] == 0)) {
        return;
    }
    if ((point_cfg->pos_table == 0) || (point_cfg->pos_table_len == 0u)) {
        return;
    }

    for (uint16_t i = 0u; i < point_cfg->pos_table_len; i++) {
        const uint32_t point = (uint32_t)point_cfg->pos_table[i];

        wr16(reg->Cmp_Ram_Addr[ri], addr);
        wr16(reg->Cmp_Ram_Data[ri], (uint16_t)(point & 0x0000FFFFu));
        addr++;

        wr16(reg->Cmp_Ram_Addr[ri], addr);
        wr16(reg->Cmp_Ram_Data[ri], (uint16_t)(point >> 16));
        addr++;
    }

    (void)POSCMP_RAM_WORDS_PER_POINT;
}

static bool configure_hw_from_20ad(PosCmp_Handle_t *handle,
                                   PosCmp_Channel_t channel,
                                   const PosCmp_ChannelHwConfig_t *hw_config,
                                   uint16_t cmd20ad)
{
    int32_t pos_offset;
    PosCmp_Reg_t *reg;
    const unsigned ri = channel_index(channel);
    const PosCmp_EncType_t enc_type = bus_enc_type(cmd20ad, channel);
    const PosCmp_OutMode_t out_mode = bus_out_mode(cmd20ad, channel);
    PosCmp_PointCfg_t *point_cfg;

    if ((handle == 0) || (hw_config == 0) || !valid_channel(channel)) {
        return false;
    }

    reg = &handle->Reg;
    point_cfg = &handle->point_cfg[ri];

    if (ctrl_ptr(reg, channel) == 0) {
        return false;
    }

    shm_read_u16(handle->axis, ri==0?SHM_F_POS_CMP1_NUM:SHM_F_POS_CMP2_NUM, &point_cfg->pos_num);//rd16(reg->Cmp_Pos_Num[ri]);


   // pos_offset=CIA402_PORT_GET_TOUCH_POS_ACT(handle->axis);
    
   // *(vUint16 *)reg->Trig_Pos_offset[handle->enc_sel]			=	(uint16_t)(pos_offset&0x0000FFFF);
  	//*(((vUint16 *)reg->Trig_Pos_offset[handle->enc_sel]) + 1)		=	(uint16_t)(pos_offset>>16);    

    PosCmpSysFpgaPos(handle);

    /* No compare point, nothing to arm. */
    if (point_cfg->pos_num == 0u) {
        (void)set_hw_enable(reg, channel, false);
        return false;
    }

    /* Reconfigure with compare disabled first. */
    (void)set_hw_enable(reg, channel, false);

    {
        PosCmp_PulseCtrl_t pulse;
        pulse.Value=reg->Cmp_Pulse_Ctrl[ri]->Value;
    }

    if (hw_config->cmp_mode == (uint8_t)POSCMP_MODE_EQUAL_INTERVAL) {
        wr32(reg->Cmp_Pos_Start[ri], point_cfg->cmp_pos_start);
    } else {
        
    }

    if (enc_type == POSCMP_ENC_INCREMENTAL) {
        wr32(reg->Cmp_Pos_Init[ri], point_cfg->pos_init);
    }

    

    {
        PosCmp_Ctrl_t c;
        c.Value = reg->Cmp_Ctrl[ri]->Value;
        c.Bit.Cmp_Src = (uint16_t)(hw_config->cmp_src & 0x03u);
        //c.Bit.Out_Init_Level = (hw_config->out_init_level != 0u) ? 1u : 0u;
        c.Bit.Out_Sel = (hw_config->out_sel != 0u) ? 1u : 0u;
        c.Bit.Enc_Type = (enc_type == POSCMP_ENC_ABSOLUTE) ? 1u : 0u;
        c.Bit.Cmp_Mode = hw_config->cmp_mode+enc_type;
        c.Bit.Out_Mode = (uint16_t)((uint16_t)out_mode & 0x03u);
        c.Bit.Cmp_Dir = (uint16_t)(hw_config->cmp_dir & 0x03u);
        c.Bit.Time_Scale = (uint16_t)(hw_config->time_scale & 0x03u);
        c.Bit.Config_Mask = 1u;     /* D[11:0] take effect */
        c.Bit.Cmp_On_Mask = 0u;     /* keep cmp_on for the next write */
        c.Bit.Cmp_On = 0u;
        reg->Cmp_Ctrl[ri]->Value = c.Value;
    }

    /* cmp_on = 1 reloads the incremental compare position with pos_init. */
    (void)set_hw_enable(reg, channel, true);

    return true;
}

static void fill_state(PosCmp_Handle_t *handle,
                       PosCmp_Channel_t channel,
                       PosCmp_ChannelState_t *state,
                       uint16_t cmd20ad,
                       uint16_t st20ae,
                       bool changed,
                       bool reconfigured)
{
    PosCmp_Reg_t *reg = &handle->Reg;
    PosCmp_Runtime_t *runtime = &handle->Runtime;
    const unsigned ci = channel_index(channel);
    const uint16_t applied_20ad = runtime->applied_20ad[ci];
    const uint16_t cfg20ad = (runtime->ctrl_state[ci] == POSCMP_CTRL_STATE_RUN) ? applied_20ad : cmd20ad;

    if (state == 0) { return; }

    state->position_compare_ctrl_20ad = cmd20ad;
    state->applied_position_compare_ctrl_20ad = applied_20ad;
    state->position_compare_status_20ae = st20ae;
    state->control_state = runtime->ctrl_state[ci];
    state->enabled = bus_enabled(cmd20ad, channel);
    state->active = ((st20ae & bus_status_enabled_mask(channel)) != 0u);
    state->changed = changed;
    state->reconfigured = reconfigured;
    state->toggle_state = (runtime->toggle[ci] != 0u);
    state->enc_type = bus_enc_type(cfg20ad, channel);
    state->out_mode = bus_out_mode(cfg20ad, channel);
    state->cmp_mode = (PosCmp_CmpMode_t)((handle->hw_config != 0) ? handle->hw_config[ci].cmp_mode : 0u);
    state->pos_count = rd16(pos_num_ptr(reg, channel));
    state->ctrl_value = read_cmp_ctrl(reg, channel);
}

void PosCmp_Runtime_Init(PosCmp_Runtime_t *runtime)
{
    if (runtime == 0) { return; }
    for (unsigned i = 0u; i < POSCMP_OUT_NUM; i++) {
        runtime->applied_20ad[i] = 0u;
        runtime->last_pos_count[i] = 0u;
        runtime->toggle[i] = 0u;
        runtime->pos_count_initialized[i] = false;
        runtime->ctrl_state[i] = POSCMP_CTRL_STATE_IDLE;
    }
}

void PosCmp_Handle_Init(PosCmp_Handle_t *handle, uint16_t axis, uint16_t enc_sel)
{
    if (handle == 0) { return; }
    handle->axis = axis;
    handle->enc_sel = enc_sel;
    handle->hw_config = poscmp_hw_cfg;
    PosCmp_Runtime_Init(&handle->Runtime);
}

bool PosCmp_Handle_BindReg(PosCmp_Handle_t *handle, const PosCmp_Reg_t *reg)
{
    if ((handle == 0) || (reg == 0)) {
        return false;
    }

    handle->Reg = *reg;
    PosCmp_Runtime_Init(&handle->Runtime);
    return true;
}

bool PosCmp_Channel_SetPoints(PosCmp_Handle_t *handle,
                              PosCmp_Channel_t channel,
                              const PosCmp_PointCfg_t *point_cfg)
{
    if ((handle == 0) || (point_cfg == 0) || !valid_channel(channel)) {
        return false;
    }

    handle->point_cfg[channel_index(channel)] = *point_cfg;
    return true;
}

/* 0x20AD
 * bit0/bit8   compare enable       -> reg_ctrl D[15] cmp_on (with D[14] cmp_on_mask)
 * bit1/bit9   absolute/incremental -> reg_ctrl D[4]  enc_type
 * bit3/bit11  pulse/inverted out   -> reg_ctrl D[7:6] out_mode
 *
 * 0x20AE
 * bit0/bit8   compare enabled      <- reg_ctrl D[15] cmp_on read back
 */

bool PosCmp_Channel_ProcessFromBus(PosCmp_Handle_t *handle,
                                   PosCmp_Channel_t channel,
                                   PosCmp_ChannelState_t *state)
{
    PosCmp_Runtime_t *runtime;
    PosCmp_Reg_t *reg;
    const unsigned ci = channel_index(channel);
    uint16_t cmd20ad;
    uint16_t st20ae;
    uint16_t cnt;
    bool enabled;
    bool active_from_hw = false;
    bool changed = false;
    bool reconfigured = false;

    const PosCmp_ChannelHwConfig_t *hw_config;

    if ((handle == 0) || !valid_channel(channel)) {
        return false;
    }

    hw_config = handle->hw_config;
    if (hw_config == 0) {
        return false;
    }

    runtime = &handle->Runtime;
    reg = &handle->Reg;
    cmd20ad = get_20ad(handle->axis);
    st20ae = get_20ae(handle->axis);
    cnt = rd16(pos_num_ptr(reg, channel));
    enabled = bus_enabled(cmd20ad, channel);

    switch (runtime->ctrl_state[ci]) {
    case POSCMP_CTRL_STATE_IDLE:
        /* Clear only this channel, including when the other is running. */
        publish_20ae_from_hw_status(handle->axis, channel, false, false);
        if (enabled) {
            runtime->ctrl_state[ci] = POSCMP_CTRL_STATE_OFF;
        }
        else {
            //(void)set_hw_enable(reg, channel, false);//先关闭比较
        }

        static PosCmp_Ctrl_t *p;
        p=ctrl_ptr(reg, channel);
        break;

    case POSCMP_CTRL_STATE_OFF:
        (void)set_hw_enable(reg, channel, false);//先关闭比较
        reset_channel_runtime(runtime, ci, cnt);//复位变量
        runtime->applied_20ad[ci] = 0u;
        publish_20ae_from_hw_status(handle->axis, channel, false,
                                    (runtime->toggle[ci] != 0u));

        /* OFF -> CONFIGURE is handled in the same cycle when 20AD enable is set. */
        if (!enabled) {
            runtime->ctrl_state[ci] =POSCMP_CTRL_STATE_IDLE;
            break;
        }
        runtime->ctrl_state[ci] = POSCMP_CTRL_STATE_CONFIGURE;
        /* fall through */

    case POSCMP_CTRL_STATE_CONFIGURE:
        if (!enabled) {
            (void)set_hw_enable(reg, channel, false);
            runtime->applied_20ad[ci] = 0u;
            reset_channel_runtime(runtime, ci, cnt);
            publish_20ae_from_hw_status(handle->axis, channel, false,
                                        (runtime->toggle[ci] != 0u));
            runtime->ctrl_state[ci] = POSCMP_CTRL_STATE_OFF;
            break;
        }

        if (!configure_hw_from_20ad(handle, channel, &hw_config[ci], cmd20ad)) {
            (void)set_hw_enable(reg, channel, false);
            reset_channel_runtime(runtime, ci, cnt);
            publish_20ae_from_hw_status(handle->axis, channel, false, false);
            runtime->ctrl_state[ci] = POSCMP_CTRL_STATE_FAULT;
            break;
        }

        runtime->applied_20ad[ci] = cmd20ad;
        cnt = rd16(pos_num_ptr(reg, channel));
        reset_channel_runtime(runtime, ci, cnt);
        reconfigured = true;
        runtime->ctrl_state[ci] = POSCMP_CTRL_STATE_RUN;

        /* 20AE enabled bit is driven by the FPGA reg_ctrl cmp_on read back. */
        active_from_hw = cmp_on_is_set(reg, channel);
        publish_20ae_from_hw_status(handle->axis, channel, active_from_hw,
                                    (runtime->toggle[ci] != 0u));
        break;

    case POSCMP_CTRL_STATE_RUN:
    {
        if (!enabled) {
            (void)set_hw_enable(reg, channel, false);
            runtime->applied_20ad[ci] = 0u;
            reset_channel_runtime(runtime, ci, cnt);
            publish_20ae_from_hw_status(handle->axis, channel, false,
                                        (runtime->toggle[ci] != 0u));
            runtime->ctrl_state[ci] = POSCMP_CTRL_STATE_OFF;
            break;
        }

        /* cmp_on is cleared by the FPGA once all compare points are consumed. */
        active_from_hw = cmp_on_is_set(reg, channel);

        cnt=*reg->Cmp_Pos_Num[ci];//当前索引号
        ///* cmp_pos_num read gives the current compare point counter. */
        //if (cnt != runtime->last_pos_count[ci]) {
        //    runtime->last_pos_count[ci] = cnt;
        //    runtime->toggle[ci] ^= 1u;
        //    changed = true;
        //}

        publish_20ae_from_hw_status(handle->axis, channel, active_from_hw,
                                    (runtime->toggle[ci] != 0u));
        break;
    }

    case POSCMP_CTRL_STATE_FAULT:
    default:
        (void)set_hw_enable(reg, channel, false);
        runtime->toggle[ci] = 0u;
        publish_20ae_from_hw_status(handle->axis, channel, false, false);
        if (!enabled) {
            runtime->applied_20ad[ci] = 0u;
            reset_channel_runtime(runtime, ci, cnt);
            runtime->ctrl_state[ci] = POSCMP_CTRL_STATE_IDLE;
        }
        break;
    }

    if (state != 0) {
        st20ae = get_20ae(handle->axis);
        //fill_state(handle, channel, state, cmd20ad, st20ae, changed, reconfigured);
    }

    return true;
}

bool PosCmp_ProcessFromBus(PosCmp_Handle_t *handle,
                           PosCmp_ChannelState_t state[POSCMP_OUT_NUM])
{
    bool ok1;
    bool ok2;

    if (handle == 0) {
        return false;
    }

    ok1 = PosCmp_Channel_ProcessFromBus(handle, POSCMP_CHANNEL_1, (state != 0) ? &state[0] : 0);
    ok2 = PosCmp_Channel_ProcessFromBus(handle, POSCMP_CHANNEL_2, (state != 0) ? &state[1] : 0);

    return ok1 && ok2;
}

bool PosCmp_Channel_ApplyFromBus(PosCmp_Handle_t *handle,
                                 PosCmp_Channel_t channel)
{
    return PosCmp_Channel_ProcessFromBus(handle, channel, 0);
}

bool PosCmp_ApplyFromBus(PosCmp_Handle_t *handle,
                         const PosCmp_ChannelHwConfig_t hw_config[POSCMP_OUT_NUM])
{
    (void)hw_config;
    return PosCmp_ProcessFromBus(handle, 0);
}

bool PosCmp_Channel_Stop(PosCmp_Handle_t *handle, PosCmp_Channel_t channel)
{
    PosCmp_Runtime_t *runtime;
    PosCmp_Reg_t *reg;
    const unsigned ci = channel_index(channel);
    uint16_t cnt;

    if ((handle == 0) || !valid_channel(channel)) {
        return false;
    }

    runtime = &handle->Runtime;
    reg = &handle->Reg;
    cnt = rd16(pos_num_ptr(reg, channel));

    (void)set_hw_enable(reg, channel, false);
    runtime->applied_20ad[ci] = 0u;
    reset_channel_runtime(runtime, ci, cnt);
    runtime->ctrl_state[ci] = POSCMP_CTRL_STATE_OFF;
    publish_20ae_from_hw_status(handle->axis, channel, false,
                                (runtime->toggle[ci] != 0u));
    return true;
}

bool PosCmp_Channel_Poll(PosCmp_Handle_t *handle,
                         PosCmp_Channel_t channel,
                         PosCmp_ChannelState_t *state)
{
    /* Poll is kept for compatibility. Production code should prefer
     * PosCmp_Channel_ProcessFromBus() / PosCmp_ProcessFromBus().
     */
    return PosCmp_Channel_ProcessFromBus(handle, channel, state);
}

void PosCmp_Service_PollAll(void)
{
    gs_device_t *dev = gs_device_root();

    for (uint16_t axis = 0; axis < DEVICE_AXIS_NUM; axis++)
    {
        PosCmp_ProcessFromBus(&dev->dev_poscmp[axis], dev->dev_poscmp[axis].g_poscmp_state);
    }
}

void PosCmpSysFpgaPos(PosCmp_Handle_t *handle)
{
  int32_t pos_offset=CIA402_PORT_GET_TOUCH_POS_ACT(handle->axis);//这里得说明一下，首先FPGA已经改成逻辑就是取反改成整体取反后，但是累加方式还是增量，所以给fpga同步不能给取反后，
//不然就不对，这个逻辑，我们同步位置就是取反前的同步，而后fpga捕获是取反后，我给总线取反后的。这样能对上

  *(vUint16 *)handle->Reg.Trig_Pos_offset[handle->enc_sel]			=	(uint16_t)(pos_offset&0x0000FFFF);
  *(((vUint16 *)handle->Reg.Trig_Pos_offset[handle->enc_sel]) + 1)		=	(uint16_t)(pos_offset>>16);    
}
