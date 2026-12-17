#ifndef POSCMP_REG_OUT_H
#define POSCMP_REG_OUT_H

#include "d_bsp_api.h"

#ifndef __IO
#define __IO volatile
#endif
#ifndef __I
#define __I volatile const
#endif
#ifndef __O
#define __O volatile
#endif

#ifdef __cplusplus
extern "C" {
#endif

/* Logical position compare channels carried by 0x20AD/0x20AE:
 * low  8 bits -> channel 1
 * high 8 bits -> channel 2
 */
#define POSCMP_OUT_NUM        2

/* ================================================================
 * Full position compare register address model.
 *
 * PosCmp_Reg_t is the complete position-compare register address map
 * (FPGA Base Address 0xA00, channel stride 0x20).
 * EtherCAT 0x20AD/0x20AE are NOT members here; they are obtained through
 * poscmp_reg_out_port.* in the same style as probe_reg_touch_probe_port.*.
 * ================================================================ */

/* 0xA00 reg_ctrl */
typedef union {
    uint16_t Value;
    struct {
        uint16_t Cmp_Src        : 2;  /* D[1:0]   0:pulse out 1:enc1 2:enc2 3:reserved */
        uint16_t Out_Init_Level : 1;  /* D[2]     0:low 1:high                         */
        uint16_t Out_Sel        : 1;  /* D[3]     0:general DO 1:dedicated out         */
        uint16_t Enc_Type       : 1;  /* D[4]     0:incremental pos 1:absolute pos     */
        uint16_t Cmp_Mode       : 1;  /* D[5]     0:position table 1:equal interval    */
        uint16_t Out_Mode       : 2;  /* D[7:6]   0:pulse 1:level toggle 2:set level   */
        uint16_t Cmp_Dir        : 2;  /* D[9:8]   0:both 1:forward 2:reverse           */
        uint16_t Time_Scale     : 2;  /* D[11:10] 0:1us                                */
        uint16_t Config_Mask    : 1;  /* D[12]    write 1 -> D[11:0] take effect       */
        uint16_t Reserved       : 1;  /* D[13]                                         */
        uint16_t Cmp_On_Mask    : 1;  /* D[14]    write 1 -> D[15] takes effect        */
        uint16_t Cmp_On         : 1;  /* D[15]    compare enable, reloads pos_init     */
    } Bit;
} PosCmp_Ctrl_t;

/* 0xA06 pulse_ctrl */
typedef union {
    uint16_t Value;
    struct {
        uint16_t Pulse_Width : 8;     /* D[7:0]  unit given by Time_Scale  */
        uint16_t Pulse_Num   : 8;     /* D[15:8] 0 means 1 pulse           */
    } Bit;
} PosCmp_PulseCtrl_t;

typedef struct {
    __IO PosCmp_Ctrl_t      *Cmp_Ctrl[POSCMP_OUT_NUM];        /* 0xA00 / 0xA20 */
    __IO uint16_t           *Cmp_Ctrl_Ext[POSCMP_OUT_NUM];    /* 0xA02 / 0xA22, reserved */
    __IO uint16_t           *Cmp_Pos_Num[POSCMP_OUT_NUM];     /* 0xA04 / 0xA24, W:point number  R:current point count */
    __IO PosCmp_PulseCtrl_t *Cmp_Pulse_Ctrl[POSCMP_OUT_NUM];  /* 0xA06 / 0xA26 */
    __IO uint16_t           *Cmp_Pos_Start[POSCMP_OUT_NUM];    /* 0xA08 / 0xA28, 32bit by 2 x 16bit */
    __IO uint16_t           *Cmp_Pos_Init[POSCMP_OUT_NUM];     /* 0xA0C / 0xA2C, 32bit by 2 x 16bit */
    __IO uint16_t           *Cmp_Ram_Addr[POSCMP_OUT_NUM];     /* 0xA1C / 0xA3C */
    __IO uint16_t           *Cmp_Ram_Data[POSCMP_OUT_NUM];     /* 0xA1E / 0xA3E */


    __I  uint16_t*    Trig_Pos_offset[DEVICE_ENC_NUM];
} PosCmp_Reg_t;

typedef enum {
    POSCMP_CHANNEL_1 = 1,
    POSCMP_CHANNEL_2 = 2
} PosCmp_Channel_t;

/* reg_ctrl D[1:0] */
typedef enum {
    POSCMP_SRC_PULSE_OUT = 0,//总线反馈
    POSCMP_SRC_ENC_1     = 1,
    POSCMP_SRC_ENC_2     = 2
} PosCmp_Source_t;

/* reg_ctrl D[4], driven by 0x20AD bit1/bit9 */
typedef enum {
    POSCMP_ENC_ABSOLUTE=0,
    POSCMP_ENC_INCREMENTAL = 1,
} PosCmp_EncType_t;

/* reg_ctrl D[5] */
typedef enum {
    POSCMP_MODE_POS_TABLE      = 0,
    POSCMP_MODE_EQUAL_INTERVAL = 1
} PosCmp_CmpMode_t;

/* reg_ctrl D[7:6], driven by 0x20AD bit3/bit11 */
typedef enum {
    POSCMP_OUT_PULSE     = 0,
    POSCMP_OUT_TOGGLE    = 1,
    POSCMP_OUT_SET_LEVEL = 2
} PosCmp_OutMode_t;

/* reg_ctrl D[9:8] */
typedef enum {
    POSCMP_DIR_BOTH    = 0,
    POSCMP_DIR_FORWARD = 1,
    POSCMP_DIR_REVERSE = 2
} PosCmp_Dir_t;

/* reg_ctrl D[11:10] */
typedef enum {
    POSCMP_TIME_SCALE_1US = 0
} PosCmp_TimeScale_t;

typedef enum {
    POSCMP_CTRL_STATE_IDLE = 0,
    POSCMP_CTRL_STATE_OFF,        /* 20AD enable is 0, hardware compare is forced disabled. */
    POSCMP_CTRL_STATE_CONFIGURE,  /* 20AD just changed from 0 to 1, apply latest 20AD once. */
    POSCMP_CTRL_STATE_RUN,        /* Compare is running. Ignore 20AD config changes until OFF. */
    POSCMP_CTRL_STATE_FAULT       /* Invalid local configuration or register binding. */
} PosCmp_ControlState_t;

/* Board level items that 0x20AD does not carry. */
typedef struct {
    uint8_t cmp_src;              /* PosCmp_Source_t, reg_ctrl D[1:0]   */
    uint8_t out_init_level;       /* reg_ctrl D[2]                      */
    uint8_t out_sel;              /* reg_ctrl D[3]                      */
    uint8_t cmp_mode;             /* PosCmp_CmpMode_t, reg_ctrl D[5]    */
    uint8_t cmp_dir;              /* PosCmp_Dir_t, reg_ctrl D[9:8]      */
    uint8_t time_scale;           /* PosCmp_TimeScale_t, reg_ctrl D[11:10] */
    uint8_t pulse_width;          /* pulse_ctrl D[7:0]                  */
    uint8_t pulse_num;            /* pulse_ctrl D[15:8], 0 means 1 pulse */
} PosCmp_ChannelHwConfig_t;

/* Compare point set, applied on OFF -> CONFIGURE transition only. */
typedef struct {
    uint16_t       pos_num;       /* cmp_pos_num, number of compare points        */
    int32_t        cmp_pos_start; /* equal interval mode: first compare position  */
    int32_t        pos_init;      /* incremental position mode: compare start pos */
    const int32_t *pos_table;     /* position table mode: point list, may be 0    */
    uint16_t       pos_table_len; /* number of valid entries in pos_table         */
} PosCmp_PointCfg_t;

typedef struct {
    uint16_t applied_20ad[POSCMP_OUT_NUM];
    uint16_t last_pos_count[POSCMP_OUT_NUM];
    uint8_t  toggle[POSCMP_OUT_NUM];
    bool     pos_count_initialized[POSCMP_OUT_NUM];
    PosCmp_ControlState_t ctrl_state[POSCMP_OUT_NUM];
} PosCmp_Runtime_t;

typedef struct {
    uint16_t position_compare_ctrl_20ad;
    uint16_t applied_position_compare_ctrl_20ad;
    uint16_t position_compare_status_20ae;
    PosCmp_ControlState_t control_state;
    bool enabled;
    bool active;
    bool changed;
    bool reconfigured;
    bool toggle_state;
    PosCmp_EncType_t enc_type;
    PosCmp_OutMode_t out_mode;
    PosCmp_CmpMode_t cmp_mode;
    uint16_t pos_count;
    uint16_t ctrl_value;
} PosCmp_ChannelState_t;

typedef struct {
    uint16_t axis;
    uint16_t enc_sel;
    PosCmp_Reg_t Reg;
    PosCmp_ChannelHwConfig_t *hw_config;
    PosCmp_PointCfg_t point_cfg[POSCMP_OUT_NUM];
    PosCmp_Runtime_t Runtime;

    PosCmp_ChannelState_t g_poscmp_state[POSCMP_OUT_NUM];
} PosCmp_Handle_t;

void PosCmp_Runtime_Init(PosCmp_Runtime_t *runtime);
void PosCmp_Handle_Init(PosCmp_Handle_t *handle, uint16_t axis, uint16_t enc_sel);
bool PosCmp_Handle_BindReg(PosCmp_Handle_t *handle, const PosCmp_Reg_t *reg);

/* Compare points are latched at the next OFF -> CONFIGURE transition. */
bool PosCmp_Channel_SetPoints(PosCmp_Handle_t *handle,
                              PosCmp_Channel_t channel,
                              const PosCmp_PointCfg_t *point_cfg);

/*
 * State-machine entry points.
 * Call PosCmp_ProcessFromBus() cyclically after RxPDO 0x20AD has been refreshed.
 * Configuration is applied to PosCmp_Reg_t only on OFF -> enabled transition.
 */
bool PosCmp_Channel_ProcessFromBus(PosCmp_Handle_t *handle,
                                   PosCmp_Channel_t channel,
                                   PosCmp_ChannelState_t *state);
bool PosCmp_ProcessFromBus(PosCmp_Handle_t *handle,
                           PosCmp_ChannelState_t state[POSCMP_OUT_NUM]);

/* Backward-compatible aliases. They now run the same state machine. */
bool PosCmp_Channel_ApplyFromBus(PosCmp_Handle_t *handle,
                                 PosCmp_Channel_t channel);
bool PosCmp_ApplyFromBus(PosCmp_Handle_t *handle,
                         const PosCmp_ChannelHwConfig_t hw_config[POSCMP_OUT_NUM]);
bool PosCmp_Channel_Poll(PosCmp_Handle_t *handle,
                         PosCmp_Channel_t channel,
                         PosCmp_ChannelState_t *state);

bool PosCmp_Channel_Stop(PosCmp_Handle_t *handle, PosCmp_Channel_t channel);

void PosCmp_Service_PollAll(void);
void PosCmpSysFpgaPos(PosCmp_Handle_t *handle);

#ifdef __cplusplus
}
#endif

#endif /* POSCMP_REG_OUT_H */
