#include "gs_param_store.h"
#include <string.h>
#include "DspCpu.h"
#include "HalHardResRZT2M.h"

#ifndef GS_PARAM_STORE_FILE_BACKEND
#define GS_PARAM_STORE_FILE_BACKEND 0 /* demo default: persist to a file on host */
#endif

#if GS_PARAM_STORE_FILE_BACKEND
#include <stdio.h>
static const char* kStoreFile = "gs_params.bin";
#endif


FpgaMap g_fpga_map = {
    .dev = {
        .pfpga_fieldbus_type = pFPGA_FIELDBUS_TYPY,
        .pfpga_fieldbus_cycletime=pFPGA_FIELDBUS_CYCLETIME,
        .pfpga_fieldbus_change_type=pFPGA_FIELDBUS_CHANGE_PC_COM,
    },
    .axis[0] = {
        
            .n_axis = 0,
            .psev_ctl_word = pFPGA_AXIS1_DSP_RAM_SEV_CTL_WORD,
            .psev_sts_word = pFPGA_AXIS1_DSP_RAM_SEV_STS_WORD,
            .pfpga_cmd_cfg = pFPGA_OTHER_FIELDBUS_CTL,
            .pfpga_pos_ref = pFPGA_AXIS1_DSP_RAM_CMD_POS_REF,
            .pfpga_pos_ref_high=pFPGA_AXIS1_DSP_RAM_CMD_POS_REF_HIGH,
            .pfpga_vel_ref = pFPGA_AXIS1_DSP_RAM_CMD_VEL_REF,
            .pfpga_tor_ref = pFPGA_AXIS1_DSP_RAM_CMD_TQR_REF,
            .pfpga_enc_single[0] = pFPGA_ABS_ENCD0,
            .pfpga_enc_multi[0] = pFPGA_ABS_MULTI_ENCD0,
            .pfpga_enc_inc[0] = pFPGA_INC_ENCD0,
            .pfpga_enc_single[1] = pFPGA_AXIS1_ENC2_ABS,
            .pfpga_enc_multi[1] = pFPGA_ABS_MULTI_ENCD1,
            .pfpga_input_io = pFPGA_DIGIT_IO_IN_AXIS0,
            .pfpga_input_rev = pFPGA_DIGIT_IO_OUT_POL_AXIS0,
            .pfpga_dip_switch = pFPGA_DIP_VALUE,
            .pfpga_output_io=pFPGA_AXIS1_OUTPUT_IO,
            .pfpga_enc_ctl[0]=pFPGA_CFG_ENCD0,
            .pfpga_enc_ctl[1]=pFPGA_CFG_ENCD0_SEC,
            .pos_cmp[0] = {
                .reg_ctrl_low = pFPGA_COM1_REG_CTRL_LOW,
                .reg_ctrl_high = pFPGA_COM1_REG_CTRL_HIGH,
                .pos_num = pFPGA_COM1_POS_NUM,
                .pulse_ctrl = pFPGA_COM1_PULSE_CTRL,
                .start_low = pFPGA_COM1_START_LOW,
                .start_high = pFPGA_COM1_START_HIGH,
                .pos_init_low = pFPGA_COM1_POS_INIT_LOW,
                .pos_init_high = pFPGA_COM1_POS_INIT_HIGH,
                .pos_ram_addr = pFPGA_COM1_POS_RAM_ADDR,
                .pos_data = pFPGA_COM1_POS_DATA,
                .ram_start_addr = FPGA_COM1_START_ADDR,
            },
            .pos_cmp[1] = {
                .reg_ctrl_low = pFPGA_COM2_REG_CTRL_LOW,
                .reg_ctrl_high = pFPGA_COM2_REG_CTRL_HIGH,
                .pos_num = pFPGA_COM2_POS_NUM,
                .pulse_ctrl = pFPGA_COM2_PULSE_CTRL,
                .start_low = pFPGA_COM2_START_LOW,
                .start_high = pFPGA_COM2_START_HIGH,
                .pos_init_low = pFPGA_COM2_POS_INIT_LOW,
                .pos_init_high = pFPGA_COM2_POS_INIT_HIGH,
                .pos_ram_addr = pFPGA_COM2_POS_RAM_ADDR,
                .pos_data = pFPGA_COM2_POS_DATA,
                .ram_start_addr = FPGA_COM2_START_ADDR,
            },
        },
        //.axis[1] = {
        //    .n_axis = 1,
        //}
    
};

void AxisFpgaMapInit(int16_t n_axis)
{
    ;
}

static gs_param_store_t g_store;

static int kv_find(uint16_t cls, uint16_t instance, uint16_t prop_id)
{
    for (uint16_t i = 0; i < g_store.count; ++i)
    {
        gs_param_kv_t *kv = &g_store.items[i];
        if (kv->cls == cls && kv->instance == instance && kv->prop_id == prop_id)
            return (int)i;
    }
    return -1;
}

static int kv_upsert(uint16_t cls, uint16_t instance, uint16_t prop_id, const void *v, uint16_t len)
{
    if (!v || len == 0u || len > (uint16_t)sizeof(g_store.items[0].value)) return -2;

    int idx = kv_find(cls, instance, prop_id);
    if (idx < 0)
    {
        if (g_store.count >= (uint16_t)(sizeof(g_store.items)/sizeof(g_store.items[0]))) return -3;
        idx = (int)g_store.count++;
        memset(&g_store.items[idx], 0, sizeof(g_store.items[idx]));
        g_store.items[idx].cls = cls;
        g_store.items[idx].instance = instance;
        g_store.items[idx].prop_id = prop_id;
    }

    g_store.items[idx].len = len;
    memcpy(g_store.items[idx].value, v, len);
    return 0;
}

static int kv_get(uint16_t cls, uint16_t instance, uint16_t prop_id, void *out, uint16_t len)
{
    int idx = kv_find(cls, instance, prop_id);
    if (idx < 0) return -1;
    if (!out) return -2;
    if (g_store.items[idx].len != len) return -3;
    memcpy(out, g_store.items[idx].value, len);
    return 0;
}

void gs_param_store_clear(void)
{
    memset(&g_store, 0, sizeof(g_store));
    g_store.version = 1;
}

void gs_param_store_init(void)
{
    gs_param_store_clear();

#if GS_PARAM_STORE_FILE_BACKEND==1
    FILE *f = fopen(kStoreFile, "rb");
    if (f)
    {
        gs_param_store_t tmp;
        size_t n = fread(&tmp, 1, sizeof(tmp), f);
        fclose(f);
        if (n == sizeof(tmp) && tmp.version == 1)
            g_store = tmp;
    }
#endif
}

int gs_param_store_commit(void)
{
#if GS_PARAM_STORE_FILE_BACKEND==1
    FILE *f = fopen(kStoreFile, "wb");
    if (!f) return -1;
    size_t n = fwrite(&g_store, 1, sizeof(g_store), f);
    fclose(f);
    return (n == sizeof(g_store)) ? 0 : -2;
#else
    return 0;
#endif
}

int gs_param_set_u16(uint16_t cls, uint16_t instance, uint16_t prop_id, uint16_t v)
{
    return kv_upsert(cls, instance, prop_id, &v, (uint16_t)sizeof(v));
}
int gs_param_set_u32(uint16_t cls, uint16_t instance, uint16_t prop_id, uint32_t v)
{
    return kv_upsert(cls, instance, prop_id, &v, (uint16_t)sizeof(v));
}
int gs_param_set_i8(uint16_t cls, uint16_t instance, uint16_t prop_id, int8_t v)
{
    return kv_upsert(cls, instance, prop_id, &v, (uint16_t)sizeof(v));
}
int gs_param_set_i32(uint16_t cls, uint16_t instance, uint16_t prop_id, int32_t v)
{
    return kv_upsert(cls, instance, prop_id, &v, (uint16_t)sizeof(v));
}

int gs_param_get_u16(uint16_t cls, uint16_t instance, uint16_t prop_id, uint16_t *out)
{
    return kv_get(cls, instance, prop_id, out, (uint16_t)sizeof(*out));
}
int gs_param_get_u32(uint16_t cls, uint16_t instance, uint16_t prop_id, uint32_t *out)
{
    return kv_get(cls, instance, prop_id, out, (uint16_t)sizeof(*out));
}
int gs_param_get_i8(uint16_t cls, uint16_t instance, uint16_t prop_id, int8_t *out)
{
    return kv_get(cls, instance, prop_id, out, (uint16_t)sizeof(*out));
}
int gs_param_get_i32(uint16_t cls, uint16_t instance, uint16_t prop_id, int32_t *out)
{
    return kv_get(cls, instance, prop_id, out, (uint16_t)sizeof(*out));
}
