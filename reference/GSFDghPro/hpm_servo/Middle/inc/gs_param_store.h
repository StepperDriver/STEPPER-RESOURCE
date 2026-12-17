#ifndef GS_PARAM_STORE_H
#define GS_PARAM_STORE_H

#include "d_common_api.h"

#ifdef __cplusplus
extern "C" {
#endif

/* A small, deterministic parameter store for "true configurable" device properties.
 * Backend may be replaced by Flash/EEPROM/NVM on target. The default implementation:
 * - keeps a RAM table of overrides
 * - optionally persists to a file when GS_PARAM_STORE_FILE_BACKEND is enabled (demo use)
 */

/* All position-comparison registers are owned by the existing FPGA map. */
typedef struct
{
    volatile uint16_t *reg_ctrl_low;
    volatile uint16_t *reg_ctrl_high;
    volatile uint16_t *pos_num;
    volatile uint16_t *pulse_ctrl;
    volatile uint16_t *start_low;
    volatile uint16_t *start_high;
    volatile uint16_t *pos_init_low;
    volatile uint16_t *pos_init_high;
    volatile uint16_t *pos_ram_addr;
    volatile uint16_t *pos_data;
    uint16_t ram_start_addr;
} FpgaPosCmpMap;

volatile typedef struct {
    int16_t n_axis;//FPGA的映射轴配置，可以颠倒使用
    volatile uint16_t *psev_ctl_word;
    volatile uint16_t *psev_sts_word;
    volatile uint16_t *pfpga_cmd_cfg;
    volatile int32_t  *pfpga_pos_ref;
    volatile int32_t  *pfpga_pos_ref_high;
    volatile int32_t  *pfpga_vel_ref;
    volatile int32_t  *pfpga_tor_ref;
    volatile uint16_t  *pfpga_enc_inc[DEVICE_ENC_NUM];
    volatile uint16_t  *pfpga_enc_single[DEVICE_ENC_NUM];
    volatile uint16_t  *pfpga_enc_multi[DEVICE_ENC_NUM];
    volatile uint16_t  *pfpga_input_io;
    volatile uint16_t  *pfpga_input_rev;
    volatile uint16_t  *pfpga_dip_switch;
    volatile uint16_t  *pfpga_output_io;
    volatile uint16_t  *pfpga_enc_ctl[DEVICE_ENC_NUM];
    FpgaPosCmpMap pos_cmp[2];
    //volatile uint16_t  *pfpga_fieldbus_type;
} AxisFpgaMap;

volatile typedef struct
{
    volatile uint16_t *pfpga_fieldbus_type;
    volatile uint32_t *pfpga_fieldbus_cycletime;
    volatile uint16_t *pfpga_fieldbus_change_type;
} DevFpgaMap;

typedef struct
{
    DevFpgaMap dev;
    AxisFpgaMap axis[DEVICE_AXIS_NUM];
} FpgaMap;

extern FpgaMap g_fpga_map;

static inline AxisFpgaMap *gs_fpga_axis_map_get(int16_t n_axis)
{
    return &g_fpga_map.axis[g_fpga_map.axis[n_axis].n_axis];
}

typedef struct
{
    uint16_t cls;        /* gs_drv_class_e */
    uint16_t instance;   /* instance index within class */
    uint16_t prop_id;    /* gs_prop_id_e */
    uint16_t len;        /* bytes */
    uint8_t  value[8];   /* fixed max payload for determinism (extend if needed) */
} gs_param_kv_t;

typedef struct
{
    uint16_t version;    /* format version */
    uint16_t count;      /* number of valid entries */
    gs_param_kv_t items[64];
} gs_param_store_t;

/* Initialize store (loads backend if available) */
void gs_param_store_init(void);

/* Persist current store (flash/EEPROM/file). Returns 0 on success. */
int gs_param_store_commit(void);

/* Clear all overrides */
void gs_param_store_clear(void);

/* Set overrides (write to RAM store; call commit() to persist). Returns 0 on success. */
int gs_param_set_u16(uint16_t cls, uint16_t instance, uint16_t prop_id, uint16_t v);
int gs_param_set_u32(uint16_t cls, uint16_t instance, uint16_t prop_id, uint32_t v);
int gs_param_set_i8 (uint16_t cls, uint16_t instance, uint16_t prop_id, int8_t v);
int gs_param_set_i32(uint16_t cls, uint16_t instance, uint16_t prop_id, int32_t v);

/* Get overrides. Returns 0 if found, negative if not found. */
int gs_param_get_u16(uint16_t cls, uint16_t instance, uint16_t prop_id, uint16_t *out);
int gs_param_get_u32(uint16_t cls, uint16_t instance, uint16_t prop_id, uint32_t *out);
int gs_param_get_i8 (uint16_t cls, uint16_t instance, uint16_t prop_id, int8_t  *out);
int gs_param_get_i32(uint16_t cls, uint16_t instance, uint16_t prop_id, int32_t *out);


void AxisFpgaMapInit(int16_t n_axis);

#ifdef __cplusplus
}
#endif

#endif /* GS_PARAM_STORE_H */
