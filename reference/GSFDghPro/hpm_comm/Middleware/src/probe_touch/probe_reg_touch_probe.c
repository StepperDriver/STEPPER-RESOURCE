#include "probe_reg_touch_probe.h"
#include "probe_reg_touch_probe_port.h"

#include "gs_device_manager.h"
#include "cia402_port.h"
#include "cia402_port_cfg.h"
#include "shm_io.h"

#define BIT_U16(n) ((uint16_t)(1u << (n)))

#define TP60B8_CH1_ENABLE        BIT_U16(0)
#define TP60B8_CH1_CONTINUOUS    BIT_U16(1)
#define TP60B8_CH1_Z_PHASE       BIT_U16(2)
#define TP60B8_CH1_POS_EDGE      BIT_U16(4)
#define TP60B8_CH1_NEG_EDGE      BIT_U16(5)
#define TP60B8_CH2_ENABLE        BIT_U16(8)
#define TP60B8_CH2_CONTINUOUS    BIT_U16(9)
#define TP60B8_CH2_Z_PHASE       BIT_U16(10)
#define TP60B8_CH2_POS_EDGE      BIT_U16(12)
#define TP60B8_CH2_NEG_EDGE      BIT_U16(13)

#define TP60B9_CH1_ACTIVE        BIT_U16(0)
#define TP60B9_CH1_POS_STORED    BIT_U16(1)
#define TP60B9_CH1_NEG_STORED    BIT_U16(2)
#define TP60B9_CH2_ACTIVE        BIT_U16(8)
#define TP60B9_CH2_POS_STORED    BIT_U16(9)
#define TP60B9_CH2_NEG_STORED    BIT_U16(10)
#define TP60B9_CH1_TOGGLE        BIT_U16(6)
#define TP60B9_CH2_TOGGLE        BIT_U16(14)

/*
 * 0x260 Trig Status(R) bit layout, same as FPGA register document:
 * CH1: D[0] Enable,  D[1] Finish
 * CH2: D[2] Enable,  D[3] Finish
 * ...
 * CH8: D[14] Enable, D[15] Finish
 */
#define TRIG_STATUS_CHANNEL_NUM      8u
#define TRIG_STATUS_ENABLE_BIT(ch)   BIT_U16((((uint16_t)(ch) - 1u) * 2u) + 0u)
#define TRIG_STATUS_FINISH_BIT(ch)   BIT_U16((((uint16_t)(ch) - 1u) * 2u) + 1u)
#define TRIG_STATUS_CHANNEL_MASK(ch) \
    ((uint16_t)(TRIG_STATUS_ENABLE_BIT(ch) | TRIG_STATUS_FINISH_BIT(ch)))



 const Probe_ChannelHwConfig_t probe_hw_cfg[2] = {
        { .trig_source_select_ext = 32u, .trig_source_select_z_phase = 16u, .capture_source_select[0] = 0u, .capture_source_select[1] = 12u,.offset_enable = false, .offset_time_mode = false },
        { .trig_source_select_ext = 32u, .trig_source_select_z_phase = 16u, .capture_source_select[0] = 1u, .capture_source_select[1] = 12u,.offset_enable = false, .offset_time_mode = false }
    };

static uint16_t rd16(__I uint16_t *p) { return (p != 0) ? *p : 0u; }

static bool valid_channel(Probe_Channel_t ch)
{
    return (ch == PROBE_CHANNEL_1) || (ch == PROBE_CHANNEL_2);
}

static unsigned channel_index(Probe_Channel_t ch)
{
    return (ch == PROBE_CHANNEL_2) ? 1u : 0u;
}

static __I uint16_t *record_count_ptr(const Probe_Reg_t *reg, Probe_Channel_t ch)
{
    if (reg == 0) { return 0; }
    return reg->Trig_1_Record_Count[channel_index(ch)];
}

static __I int32_t record_capture_result(const Probe_Reg_t *reg, Probe_Channel_t ch)
{
    if (reg == 0) { return 0; }
    return *reg->Trig_1_Capture_Result[channel_index(ch)];
}


static uint16_t get_60b8(uint16_t axis)
{
    return probe_port_get_touch_probe_function_60b8(axis);
}

static uint16_t get_60b9(uint16_t axis)
{
    return probe_port_get_touch_probe_status_60b9(axis);
}

static uint16_t bus_status_active_mask(Probe_Channel_t ch);
static uint16_t bus_status_edge_mask(Probe_Channel_t ch, Probe_Edge_t edge);

static bool trig_status_channel_valid(Probe_Channel_t ch)
{
    return (((uint16_t)ch >= 1u) && ((uint16_t)ch <= TRIG_STATUS_CHANNEL_NUM));
}

static uint16_t read_trig_status_r(const Probe_Reg_t *reg)
{
    if ((reg->Trig_Status_Config->Value) == 0) {
        return 0u;
    }
    return reg->Trig_Status_Config->Trig_Status_R.Value;
}

static bool trig_status_enable_is_set(const Probe_Reg_t *reg, Probe_Channel_t ch)
{
    if (!trig_status_channel_valid(ch)) {
        return false;
    }
    return ((read_trig_status_r(reg) & TRIG_STATUS_ENABLE_BIT(ch)) != 0u);
}

static bool trig_status_finish_is_set(const Probe_Reg_t *reg, Probe_Channel_t ch)
{
    if (!trig_status_channel_valid(ch)) {
        return false;
    }
    return ((read_trig_status_r(reg) & TRIG_STATUS_FINISH_BIT(ch)) != 0u);
}

static uint16_t bus_status_toggle_mask(Probe_Channel_t ch)
{
    return (ch == PROBE_CHANNEL_2) ? TP60B9_CH2_TOGGLE : TP60B9_CH1_TOGGLE;
}

static void publish_60b9_from_trig_status(uint16_t axis,
                                          Probe_Channel_t ch,
                                          bool active,
                                          bool captured,
                                          bool toggle_state,
                                          Probe_Edge_t edge)
{
    uint16_t st60b9 = get_60b9(axis);
    uint16_t clear_mask;

    clear_mask = (uint16_t)(bus_status_active_mask(ch) |
                            bus_status_edge_mask(ch, PROBE_EDGE_BOTH) |
                            bus_status_toggle_mask(ch));

    st60b9 &= (uint16_t)~clear_mask;

    if (active) {
        st60b9 |= bus_status_active_mask(ch);
    }

    if (captured) {
        st60b9 |= bus_status_edge_mask(ch, edge);
    }

    if (toggle_state) {
        st60b9 |= bus_status_toggle_mask(ch);
    }

    probe_port_set_touch_probe_status_60b9(axis, st60b9);
}

static void publish_capture_result_to_position(uint16_t axis,
                                               Probe_Channel_t ch,
                                               Probe_Edge_t edge,
                                               int32_t capture_result)
{
    if (ch == PROBE_CHANNEL_2) {
        if ((edge == PROBE_EDGE_POSITIVE) || (edge == PROBE_EDGE_BOTH)) {
            probe_port_set_touch_probe_pos2_pos_60bc(axis, capture_result);
        }
        if ((edge == PROBE_EDGE_NEGATIVE) || (edge == PROBE_EDGE_BOTH)) {
            probe_port_set_touch_probe_pos2_neg_60bd(axis, capture_result);
        }
    } else {
        if ((edge == PROBE_EDGE_POSITIVE) || (edge == PROBE_EDGE_BOTH)) {
            probe_port_set_touch_probe_pos1_pos_60ba(axis, capture_result);
        }
        if ((edge == PROBE_EDGE_NEGATIVE) || (edge == PROBE_EDGE_BOTH)) {
            probe_port_set_touch_probe_pos1_neg_60bb(axis, capture_result);
        }
    }
}

static bool bus_enabled(uint16_t cmd60b8, Probe_Channel_t ch)
{
    return (ch == PROBE_CHANNEL_2) ? ((cmd60b8 & TP60B8_CH2_ENABLE) != 0u)
                                   : ((cmd60b8 & TP60B8_CH1_ENABLE) != 0u);
}

static Probe_CaptureMode_t bus_mode(uint16_t cmd60b8, Probe_Channel_t ch)
{
    const uint16_t mask = (ch == PROBE_CHANNEL_2) ? TP60B8_CH2_CONTINUOUS : TP60B8_CH1_CONTINUOUS;
    return ((cmd60b8 & mask) != 0u) ? PROBE_CAPTURE_CONTINUOUS : PROBE_CAPTURE_SINGLE;
}

static Probe_TriggerSource_t bus_trigger_source(uint16_t cmd60b8, Probe_Channel_t ch)
{
    const uint16_t mask = (ch == PROBE_CHANNEL_2) ? TP60B8_CH2_Z_PHASE : TP60B8_CH1_Z_PHASE;
    return ((cmd60b8 & mask) != 0u) ? PROBE_TRIGGER_Z_PHASE : PROBE_TRIGGER_EXT;
}

static Probe_Edge_t bus_edge(uint16_t cmd60b8, Probe_Channel_t ch)
{
    bool pos;
    bool neg;

    if (ch == PROBE_CHANNEL_2) {
        pos = ((cmd60b8 & TP60B8_CH2_POS_EDGE) != 0u);
        neg = ((cmd60b8 & TP60B8_CH2_NEG_EDGE) != 0u);
    } else {
        pos = ((cmd60b8 & TP60B8_CH1_POS_EDGE) != 0u);
        neg = ((cmd60b8 & TP60B8_CH1_NEG_EDGE) != 0u);
    }

    if (pos && neg) { return PROBE_EDGE_BOTH; }
    if (neg) { return PROBE_EDGE_NEGATIVE; }
    if (pos) { return PROBE_EDGE_POSITIVE; }
    return PROBE_EDGE_NONE;
}

static uint16_t bus_status_active_mask(Probe_Channel_t ch)
{
    return (ch == PROBE_CHANNEL_2) ? TP60B9_CH2_ACTIVE : TP60B9_CH1_ACTIVE;
}

static uint16_t bus_status_edge_mask(Probe_Channel_t ch, Probe_Edge_t edge)
{
    uint16_t mask = 0u;

    if ((edge == PROBE_EDGE_POSITIVE) || (edge == PROBE_EDGE_BOTH)) {
        mask |= (ch == PROBE_CHANNEL_2) ? TP60B9_CH2_POS_STORED : TP60B9_CH1_POS_STORED;
    }
    if ((edge == PROBE_EDGE_NEGATIVE) || (edge == PROBE_EDGE_BOTH)) {
        mask |= (ch == PROBE_CHANNEL_2) ? TP60B9_CH2_NEG_STORED : TP60B9_CH1_NEG_STORED;
    }
    return mask;
}

static int32_t bus_latched_position(uint16_t axis, Probe_Channel_t ch, Probe_Edge_t edge)
{
    if (ch == PROBE_CHANNEL_2) {
        if (edge == PROBE_EDGE_NEGATIVE) { return probe_port_get_touch_probe_pos2_neg_60bd(axis); }
        return probe_port_get_touch_probe_pos2_pos_60bc(axis);
    }

    if (edge == PROBE_EDGE_NEGATIVE) { return probe_port_get_touch_probe_pos1_neg_60bb(axis); }
    return probe_port_get_touch_probe_pos1_pos_60ba(axis);
}

static void update_synthetic_status(Probe_Reg_t *reg,
                                    Probe_Channel_t ch,
                                    bool active,
                                    bool captured,
                                    bool toggle_state)
{
    uint16_t value;
    uint16_t channel_mask;

    (void)toggle_state;

    if ((reg == 0) || (reg->Trig_Status_Config == 0) || !trig_status_channel_valid(ch)) {
        return;
    }

    value = reg->Trig_Status_Config->Trig_Status_R.Value;
    channel_mask = TRIG_STATUS_CHANNEL_MASK(ch);

    value &= (uint16_t)~channel_mask;
    if (active) {
        value |= TRIG_STATUS_ENABLE_BIT(ch);
    }
    if (captured) {
        value |= TRIG_STATUS_FINISH_BIT(ch);
    }

    reg->Trig_Status_Config->Trig_Status_R.Value = value;
}

static void reset_channel_runtime(Probe_Runtime_t *runtime, unsigned ci, uint16_t cnt)
{
    if (runtime == 0) { return; }
    runtime->last_record_count[ci] = cnt;
    runtime->toggle[ci] = 0u;
    runtime->last_finish[ci] = false;
    runtime->record_initialized[ci] = true;
}

static bool set_hw_enable(Probe_Reg_t *reg, Probe_Channel_t channel, bool enable)
{
    const unsigned ri = channel_index(channel);

    if (reg == 0) { return false; }

    if (reg->Trig_1_Config_B[ri] != 0) {
        Trig_Config_B_t b = *reg->Trig_1_Config_B[ri];
        b.Bit.Trig_Enable_Mask = 1u;
        b.Bit.Config_Mask = 1u;
        b.Bit.Trig_Module_Enable = enable ? 1u : 0u;
        *reg->Trig_1_Config_B[ri] = b;
    }

    if ((reg->Trig_Status_Config != 0) && trig_status_channel_valid(channel)) {
        reg->Trig_Status_Config->Trig_Config_W.Value |= TRIG_STATUS_FINISH_BIT(channel);
    }

    return true;
}

static bool configure_hw_from_60b8(Probe_Handle_t *handle,
                                   Probe_Channel_t channel,
                                   const Probe_ChannelHwConfig_t *hw_config,
                                   uint16_t cmd60b8)
{
    Probe_Reg_t *reg;
    const unsigned ri = channel_index(channel);
    const Probe_CaptureMode_t mode = bus_mode(cmd60b8, channel);
    const Probe_TriggerSource_t source = bus_trigger_source(cmd60b8, channel);
    const Probe_Edge_t edge = bus_edge(cmd60b8, channel);
    int32_t pos_offset;
    if ((handle == 0) || (hw_config == 0) || !valid_channel(channel)) {
        return false;
    }

    reg = &handle->Reg;


    if (edge == PROBE_EDGE_NONE) 
    {
        (void)set_hw_enable(reg, channel, false);
        return false;
    }

    {
        Trig_Config_A_t a=*reg->Trig_1_Config_A[ri];

        if (source == PROBE_TRIGGER_Z_PHASE)
        {
            a.Bit.Trig_Source_Select = (uint16_t)(hw_config->trig_source_select_z_phase + getSevEncChl(handle->axis));
        }
        else
        {
            const int16_t io_pos = getTouchProbeExtNum(handle->axis, ri);

            /*
             * D[7:0] external digital-input range is 32..47.  getTouchProbeExtNum()
             * returns the zero-based IO position, so -1 means this channel is not
             * available in the current 21D7 mode (for example probe 2 in single mode).
             */
            if ((io_pos < 0) || (io_pos > 15))
            {
                return false;
            }

            a.Bit.Trig_Source_Select = (uint16_t)(hw_config->trig_source_select_ext + (uint16_t)io_pos);
        }

        a.Bit.Capture_Source_Select = (uint16_t)(hw_config->capture_source_select[0] & 0x0Fu);
        a.Bit.Trig_Mode = (mode == PROBE_CAPTURE_CONTINUOUS) ? 0u :1u;
        a.Bit.Edge_Source = (edge == PROBE_EDGE_NEGATIVE) ? 0u : 1u;
        a.Bit.Config_Mask = 1u;
        *reg->Trig_1_Config_A[ri] = a;
        a = *reg->Trig_1_Config_A[ri] ;//这里最高位成功的话，e会变成6

        
        pos_offset=CIA402_PORT_GET_TOUCH_POS_ACT(handle->axis);//这里得说明一下，首先FPGA已经改成逻辑就是取反改成整体取反后，但是累加方式还是增量，所以给fpga同步不能给取反后，
        //不然就不对，这个逻辑，我们同步位置就是取反前的同步，而后fpga捕获是取反后，我给总线取反后的。这样能对上

        *(vUint16 *)reg->Trig_Pos_offset[handle->enc_sel]			=	(uint16_t)(pos_offset&0x0000FFFF);
  	*(((vUint16 *)reg->Trig_Pos_offset[handle->enc_sel]) + 1)		=	(uint16_t)(pos_offset>>16);
    }

    {
        Trig_Config_B_t b = *reg->Trig_1_Config_B[ri];
        b.Bit.Offset_Enable = hw_config->offset_enable ? 1u : 0u;
        b.Bit.Offset_Mode = hw_config->offset_time_mode ? 1u : 0u;
        b.Bit.Capture_Source_Select = (uint16_t)(hw_config->capture_source_select[0] & 0x0Fu);
        b.Bit.Config_Mask = 1u;
        b.Bit.Trig_Enable_Mask = 1u;
        b.Bit.Trig_Module_Enable = 1u;
        b.Bit.Trig_Finish_Clear = 1u;
        *reg->Trig_1_Config_B[ri] = b;
    }

    if (trig_status_channel_valid(channel)) {
        reg->Trig_Status_Config->Trig_Config_W.Value |= TRIG_STATUS_ENABLE_BIT(channel);
    }

    return true;
}

static void fill_state(Probe_Handle_t *handle,
                       Probe_Channel_t channel,
                       Probe_ChannelState_t *state,
                       uint16_t cmd60b8,
                       uint16_t st60b9,
                       bool captured,
                       bool changed,
                       bool reconfigured)
{
    Probe_Reg_t *reg = &handle->Reg;
    Probe_Runtime_t *runtime = &handle->Runtime;
    const unsigned ci = channel_index(channel);
    const uint16_t applied_60b8 = runtime->applied_60b8[ci];
    const uint16_t cfg60b8 = (runtime->ctrl_state[ci] == PROBE_CTRL_STATE_CAPTURE) ? applied_60b8 : cmd60b8;
    const Probe_Edge_t edge = bus_edge(cfg60b8, channel);

    if (state == 0) { return; }

    state->touch_probe_function_60b8 = cmd60b8;
    state->applied_touch_probe_function_60b8 = applied_60b8;
    state->touch_probe_status_60b9 = st60b9;
    state->control_state = runtime->ctrl_state[ci];
    state->enabled = bus_enabled(cmd60b8, channel);
    state->active = ((st60b9 & bus_status_active_mask(channel)) != 0u);
    state->captured = captured;
    state->changed = changed;
    state->reconfigured = reconfigured;
    state->toggle_state = (runtime->toggle[ci] != 0u);
    state->mode = bus_mode(cfg60b8, channel);
    state->trigger_source = bus_trigger_source(cfg60b8, channel);
    state->edge = edge;
    state->ethercat_latched_position = bus_latched_position(handle->axis, channel, edge);
    state->record_count = rd16(record_count_ptr(reg, channel));
    state->capture_result = record_capture_result(reg, channel);
    state->status_value = (reg->Trig_Status_Config != 0) ? reg->Trig_Status_Config->Trig_Status_R.Value : 0u;
}

void Probe_Runtime_Init(Probe_Runtime_t *runtime)
{
    if (runtime == 0) { return; }
    for (unsigned i = 0u; i < PROBE_TOUCH_NUM; i++) {
        runtime->last_record_count[i] = 0u;
        runtime->applied_60b8[i] = 0u;
        runtime->toggle[i] = 0u;
        runtime->last_finish[i] = false;
        runtime->record_initialized[i] = false;
        runtime->ctrl_state[i] = PROBE_CTRL_STATE_IDLE;
    }


}

void Probe_Handle_Init(Probe_Handle_t *handle, uint16_t axis,uint16_t enc_sel)
{
    if (handle == 0) { return; }
    handle->axis = axis;
    //handle->Reg = (Probe_Reg_t){0};
    handle->enc_sel=enc_sel;
    handle->hw_config=probe_hw_cfg;
    Probe_Runtime_Init(&handle->Runtime);
}

bool Probe_Handle_BindReg(Probe_Handle_t *handle, const Probe_Reg_t *reg)
{
    if ((handle == 0) || (reg == 0)) {
        return false;
    }
    handle->Reg = *reg;
    Probe_Runtime_Init(&handle->Runtime);
    return true;
}

//260
//update_synthetic_status(reg, 1, true,  false, false); // D0 = 1
//update_synthetic_status(reg, 1, true,  true,  false); // D0 = 1, D1 = 1

//update_synthetic_status(reg, 2, true,  false, false); // D2 = 1
//update_synthetic_status(reg, 2, true,  true,  false); // D2 = 1, D3 = 1

//update_synthetic_status(reg, 8, true,  true,  false); // D14 = 1, D15 = 1


bool Probe_Channel_ProcessFromBus(Probe_Handle_t *handle,
                                  Probe_Channel_t channel,
                                  Probe_ChannelState_t *state)
{
    Probe_Runtime_t *runtime;
    Probe_Reg_t *reg;
    const unsigned ci = channel_index(channel);
    uint16_t cmd60b8;
    uint16_t st60b9;
    uint16_t cnt;
    bool enabled;
    bool active_from_trig = false;
    bool finish_from_trig = false;
    bool success_event = false;
    bool captured = false;
    bool changed = false;
    bool reconfigured = false;

    const Probe_ChannelHwConfig_t * hw_config;

    if ((handle == 0) || !valid_channel(channel)) {
        return false;
    }

    hw_config = handle->hw_config;
    if (hw_config == 0) {
        return false;
    }

      
    uint16_t axis=handle->axis;

    runtime = &handle->Runtime;
    reg = &handle->Reg;
    cmd60b8 = get_60b8(axis);
    st60b9 = get_60b9(axis);
    cnt = rd16(record_count_ptr(reg, channel));
    enabled = bus_enabled(cmd60b8, channel);

    switch (runtime->ctrl_state[ci]) {
    case PROBE_CTRL_STATE_IDLE:
        if (enabled) {
            runtime->ctrl_state[ci] = PROBE_CTRL_STATE_OFF;
        }
        /* Touch probe must not clear position compare status (0x20AE).
         * It is owned by the two PosCmp channels, not the probe state machine.
         */
        break;

    case PROBE_CTRL_STATE_OFF:
        (void)set_hw_enable(reg, channel, false);//先关闭配置
        reset_channel_runtime(runtime, ci, cnt);//复位变量
        runtime->applied_60b8[ci] = 0u;
        publish_60b9_from_trig_status(handle->axis, channel, false, false,
                                      (runtime->toggle[ci] != 0u), PROBE_EDGE_NONE);

        /* OFF -> CONFIGURE is handled in the same cycle when 60B8 enable is set. */
        if (!enabled) {
            break;
        }
        runtime->ctrl_state[ci] = PROBE_CTRL_STATE_CONFIGURE;
        /* fall through */

    case PROBE_CTRL_STATE_CONFIGURE:
        if (!enabled) {
            (void)set_hw_enable(reg, channel, false);
            runtime->applied_60b8[ci] = 0u;
            reset_channel_runtime(runtime, ci, cnt);
            publish_60b9_from_trig_status(handle->axis, channel, false, false,
                                          (runtime->toggle[ci] != 0u), PROBE_EDGE_NONE);
            runtime->ctrl_state[ci] = PROBE_CTRL_STATE_OFF;
            break;
        }

        if (!configure_hw_from_60b8(handle, channel, hw_config, cmd60b8)) {
            (void)set_hw_enable(reg, channel, false);
            runtime->ctrl_state[ci] = PROBE_CTRL_STATE_FAULT;
            break;
        }

        runtime->applied_60b8[ci] = cmd60b8;
        reset_channel_runtime(runtime, ci, cnt);
        reconfigured = true;
        runtime->ctrl_state[ci] = PROBE_CTRL_STATE_CAPTURE;

        /* 60B9 Active is driven by FPGA Trig_Status_R Enable bit. */
        active_from_trig = trig_status_enable_is_set(reg, channel);
        publish_60b9_from_trig_status(handle->axis, channel, active_from_trig, false,
                                      (runtime->toggle[ci] != 0u), bus_edge(cmd60b8, channel));
        break;

    case PROBE_CTRL_STATE_CAPTURE:
    {
        const Probe_Edge_t applied_edge = bus_edge(runtime->applied_60b8[ci], channel);
        int32_t capture_result;

        if (!enabled) {
            (void)set_hw_enable(reg, channel, false);
            runtime->applied_60b8[ci] = 0u;
            reset_channel_runtime(runtime, ci, cnt);
            publish_60b9_from_trig_status(handle->axis, channel, false, false,
                                          (runtime->toggle[ci] != 0u), PROBE_EDGE_NONE);
            runtime->ctrl_state[ci] = PROBE_CTRL_STATE_OFF;
            break;
        }

        
        finish_from_trig = trig_status_finish_is_set(reg, channel);
        captured = finish_from_trig;

        /* Finish  0->1  60B9 bit6/bit14 */
        
        if(bus_mode(cmd60b8, channel)==PROBE_CAPTURE_SINGLE)
        {
            success_event = (finish_from_trig && !runtime->last_finish[ci]);

            if(runtime->last_finish[ci]==false)
            {
              /*  60B9  Active/Finish FPGA 0x260 Trig_Status_R */
              active_from_trig = trig_status_enable_is_set(reg, channel);//单次捕获完成后这个会置0
            }
            else
            {
              active_from_trig=true;
            }

        }
        else
        {
          active_from_trig = trig_status_enable_is_set(reg, channel);//单次捕获完成后这个会置0
           if(cnt!=runtime->last_record_count[ci])
           {
              runtime->toggle[ci] ^= 1u;
              success_event=true;
           }
        }

        if (success_event)
        {
          runtime->last_record_count[ci] = cnt;
          changed = true;

          capture_result = (int32_t)(record_capture_result(reg, channel));
          publish_capture_result_to_position(handle->axis, channel, applied_edge, capture_result);
        }

        runtime->last_finish[ci] = finish_from_trig;

        /*  Trig_Status_R / 60B9 */
        publish_60b9_from_trig_status(handle->axis, channel, active_from_trig, captured,
                                      (runtime->toggle[ci] != 0u), applied_edge);
        break;
    }

    case PROBE_CTRL_STATE_FAULT:
    default:
        (void)set_hw_enable(reg, channel, false);
        publish_60b9_from_trig_status(handle->axis, channel, false, false,
                                      (runtime->toggle[ci] != 0u), PROBE_EDGE_NONE);
        if (!enabled) {
            runtime->applied_60b8[ci] = 0u;
            reset_channel_runtime(runtime, ci, cnt);
            runtime->ctrl_state[ci] = PROBE_CTRL_STATE_IDLE;
        }
        break;
    }

    //st60b9 = get_60b9(handle->axis);
    //fill_state(handle, channel, state, cmd60b8, st60b9, captured, changed, reconfigured);
    return true;
}

bool Probe_ProcessFromBus(Probe_Handle_t *handle,
                          Probe_ChannelState_t state[2])
{
    bool ok1;
    bool ok2;

    if ((handle == 0))//|| (hw_config == 0)) 
    {
        return false;
    }

    ok1 = Probe_Channel_ProcessFromBus(handle, PROBE_CHANNEL_1, (state != 0) ? &state[0] : 0);
    ok2 = Probe_Channel_ProcessFromBus(handle, PROBE_CHANNEL_2, (state != 0) ? &state[1] : 0);

    return ok1 && ok2;
}

bool Probe_Channel_ApplyFromBus(Probe_Handle_t *handle,
                                Probe_Channel_t channel)
{
    return Probe_Channel_ProcessFromBus(handle, channel, 0);
}

bool Probe_ApplyFromBus(Probe_Handle_t *handle,
                        const Probe_ChannelHwConfig_t hw_config[2])
{
    return Probe_ProcessFromBus(handle, 0);
}

bool Probe_Channel_Stop(Probe_Handle_t *handle, Probe_Channel_t channel)
{
    Probe_Runtime_t *runtime;
    Probe_Reg_t *reg;
    const unsigned ci = channel_index(channel);
    uint16_t cnt;

    if ((handle == 0) || !valid_channel(channel)) {
        return false;
    }

    runtime = &handle->Runtime;
    reg = &handle->Reg;
    cnt = rd16(record_count_ptr(reg, channel));

    (void)set_hw_enable(reg, channel, false);
    runtime->applied_60b8[ci] = 0u;
    reset_channel_runtime(runtime, ci, cnt);
    runtime->ctrl_state[ci] = PROBE_CTRL_STATE_OFF;
    publish_60b9_from_trig_status(handle->axis, channel, false, false,
                                  (runtime->toggle[ci] != 0u), PROBE_EDGE_NONE);
    return true;
}

bool Probe_Channel_Poll(Probe_Handle_t *handle,
                        Probe_Channel_t channel,
                        Probe_ChannelState_t *state)
{
    /* Poll is kept for compatibility. It uses a zero hardware config, so production code
     * should prefer Probe_Channel_ProcessFromBus() / Probe_ProcessFromBus().
     */
    return Probe_Channel_ProcessFromBus(handle, channel, state);
}

bool Probe_Channel_ClearFinish(Probe_Handle_t *handle, Probe_Channel_t channel)
{
    Probe_Reg_t *reg;

    if ((handle == 0) || !valid_channel(channel)) {
        return false;
    }

    reg = &handle->Reg;
    if (reg->Trig_Status_Config == 0) {
        return false;
    }

    if (!trig_status_channel_valid(channel)) {
        return false;
    }

    reg->Trig_Status_Config->Trig_Config_W.Value |= TRIG_STATUS_FINISH_BIT(channel);

    return true;
}


void Probe_Service_PollAll(void)
{
    gs_device_t *dev = gs_device_root();

    for (uint16_t axis = 0; axis < 1; axis++)
    {
        Probe_ProcessFromBus(&dev->dev_probe[axis], &dev->dev_probe[axis].g_probe_state[axis]);
    }
}

void ProbeSysFpgaPos(Probe_Handle_t *handle,int32_t pos_offset)
{
  //int32_t pos_offset=CIA402_PORT_GET_TOUCH_POS_ACT(handle->axis);//这里得说明一下，首先FPGA已经改成逻辑就是取反改成整体取反后，但是累加方式还是增量，所以给fpga同步不能给取反后，
//不然就不对，这个逻辑，我们同步位置就是取反前的同步，而后fpga捕获是取反后，我给总线取反后的。这样能对上

  *(vUint16 *)handle->Reg.Trig_Pos_offset[handle->enc_sel]			=	(uint16_t)(pos_offset&0x0000FFFF);
  *(((vUint16 *)handle->Reg.Trig_Pos_offset[handle->enc_sel]) + 1)		=	(uint16_t)(pos_offset>>16);    
}
