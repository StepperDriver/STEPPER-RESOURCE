#ifndef PROBE_REG_TOUCH_PROBE_H
#define PROBE_REG_TOUCH_PROBE_H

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

#define PROBE_TOUCH_NUM   2

#define TRIG_AXIS_ENABLE_BIT(axis)    ((uint16_t)(1u << (((axis) * 2u) + 0u)))
#define TRIG_AXIS_CLEAR_BIT(axis)     ((uint16_t)(1u << (((axis) * 2u) + 1u)))
#define TRIG_AXIS_FINISH_BIT(axis)    ((uint16_t)(1u << (((axis) * 2u) + 1u)))

#define TRIG_AXIS_ENABLE_MASK(axis)   0
/* ================================================================
 * Full capture register address model.
 *
 * Probe_Reg_t is the complete capture-function register address map.
 * EtherCAT 60B8/60B9/60BA~60BD are NOT members here; they are obtained
 * through probe_reg_touch_probe_port.* in the same style as cia402_port.*.
 * ================================================================ */

typedef union {
    uint16_t Value;
    struct {
        uint16_t Trig_Source_Select    : 8;  /* D[7:0]   */
        uint16_t Capture_Source_Select : 4;  /* D[11:8]  */
        uint16_t Reserved              : 1;
        uint16_t Trig_Mode             : 1;  /* D[13]    */
        uint16_t Edge_Source           : 1;  /* D[14]    */
        uint16_t Config_Mask           : 1;  /* D[15]    */
    } Bit;
} Trig_Config_A_t;

typedef union {
    uint16_t Value;
    struct {
        uint16_t Offset_Enable         : 1;  /* D[0]     */
        uint16_t Offset_Mode           : 3;  /* D[3]     */
        uint16_t Capture_Source_Select : 4;  /* D[7:4]   */
        uint16_t Reserved              : 4;  /* D[11:8]  */
        uint16_t Config_Mask           : 1;  /* D[12]    */
        uint16_t Trig_Enable_Mask      : 1;  /* D[13]    *///
        uint16_t Trig_Module_Enable    : 1;  /* D[14]    *///
        uint16_t Trig_Finish_Clear     : 1;  /* D[15]    *///
    } Bit;
} Trig_Config_B_t;

/* 0x260 read view. Bit6 and bit14 are software-maintained continuous capture toggles. */
typedef union
{
    uint16_t Value;

    struct
    {
        uint16_t Trig_Enable_1 : 1;  /* D[0]  */
        uint16_t Trig_Finish_1 : 1;  /* D[1]  */

        uint16_t Trig_Enable_2 : 1;  /* D[2]  */
        uint16_t Trig_Finish_2 : 1;  /* D[3]  */

        uint16_t Trig_Enable_3 : 1;  /* D[4]  */
        uint16_t Trig_Finish_3 : 1;  /* D[5]  */

        uint16_t Trig_Enable_4 : 1;  /* D[6]  */
        uint16_t Trig_Finish_4 : 1;  /* D[7]  */

        uint16_t Trig_Enable_5 : 1;  /* D[8]  */
        uint16_t Trig_Finish_5 : 1;  /* D[9]  */

        uint16_t Trig_Enable_6 : 1;  /* D[10] */
        uint16_t Trig_Finish_6 : 1;  /* D[11] */

        uint16_t Trig_Enable_7 : 1;  /* D[12] */
        uint16_t Trig_Finish_7 : 1;  /* D[13] */

        uint16_t Trig_Enable_8 : 1;  /* D[14] */
        uint16_t Trig_Finish_8 : 1;  /* D[15] */
    } Bit;
} Trig_Status_R_t;

typedef union
{
    uint16_t Value;

    struct
    {
        uint16_t Trig_Enable_1 : 1;   /* D[0]  */
        uint16_t Trig_Clear_1  : 1;   /* D[1]  */

        uint16_t Trig_Enable_2 : 1;   /* D[2]  */
        uint16_t Trig_Clear_2  : 1;   /* D[3]  */

        uint16_t Trig_Enable_3 : 1;   /* D[4]  */
        uint16_t Trig_Clear_3  : 1;   /* D[5]  */

        uint16_t Trig_Enable_4 : 1;   /* D[6]  */
        uint16_t Trig_Clear_4  : 1;   /* D[7]  */

        uint16_t Trig_Enable_5 : 1;   /* D[8]  */
        uint16_t Trig_Clear_5  : 1;   /* D[9]  */

        uint16_t Trig_Enable_6 : 1;   /* D[10] */
        uint16_t Trig_Clear_6  : 1;   /* D[11] */

        uint16_t Trig_Enable_7 : 1;   /* D[12] */
        uint16_t Trig_Clear_7  : 1;   /* D[13] */

        uint16_t Trig_Enable_8 : 1;   /* D[14] */
        uint16_t Trig_Clear_8  : 1;   /* D[15] */
    } Bit;
} Trig_Config_W_t;


typedef union {
    Trig_Status_R_t Trig_Status_R;
    Trig_Config_W_t Trig_Config_W;
    uint16_t Value;
} Trig_Status_Config_t;



typedef struct {
    __IO Trig_Config_A_t      *Trig_1_Config_A[8];       /* 0x200 */
    __IO Trig_Config_B_t      *Trig_1_Config_B[8];       /* 0x202 */

    __I  uint32_t             *Trig_1_Offset[8];         /* 0x220 */
    //__I  uint32_t             *Trig_2_Offset;         /* 0x224 */
    //__I  uint32_t             *Trig_3_Offset;         /* 0x228 */
    //__I  uint32_t             *Trig_4_Offset;         /* 0x22C */
    //__I  uint32_t             *Trig_5_Offset;         /* 0x230 */
    //__I  uint32_t             *Trig_6_Offset;         /* 0x234 */
    //__I  uint32_t             *Trig_7_Offset;         /* 0x238 */
    //__I  uint32_t             *Trig_8_Offset;         /* 0x23C */

    __I  uint16_t             *Trig_1_Record_Count[8];   /* 0x240 */
    //__I  uint16_t             *Trig_2_Record_Count;   /* 0x242 */
    //__I  uint16_t             *Trig_3_Record_Count;   /* 0x244 */
    //__I  uint16_t             *Trig_4_Record_Count;   /* 0x246 */
    //__I  uint16_t             *Trig_5_Record_Count;   /* 0x248 */
    //__I  uint16_t             *Trig_6_Record_Count;   /* 0x24A */
    //__I  uint16_t             *Trig_7_Record_Count;   /* 0x24C */
    //__I  uint16_t             *Trig_8_Record_Count;   /* 0x24E */

    __I    int32_t             *Trig_1_Capture_Result[8]; /* 0x250 */
    //__I  uint16_t             *Trig_2_Capture_Result; /* 0x252 */
    //__I  uint16_t             *Trig_3_Capture_Result; /* 0x254 */
    //__I  uint16_t             *Trig_4_Capture_Result; /* 0x256 */
    //__I  uint16_t             *Trig_5_Capture_Result; /* 0x258 */
    //__I  uint16_t             *Trig_6_Capture_Result; /* 0x25A */
    //__I  uint16_t             *Trig_7_Capture_Result; /* 0x25C */
    //__I  uint16_t             *Trig_8_Capture_Result; /* 0x25E */

    __IO Trig_Status_Config_t *Trig_Status_Config;    /* 0x260 */


     __I  uint16_t*    Trig_Pos_offset[DEVICE_ENC_NUM];
    
} Probe_Reg_t;

typedef enum {
    PROBE_CHANNEL_1 = 1,
    PROBE_CHANNEL_2 = 2
} Probe_Channel_t;

typedef enum {
    PROBE_CAPTURE_SINGLE = 0,
    PROBE_CAPTURE_CONTINUOUS = 1
} Probe_CaptureMode_t;

typedef enum {
    PROBE_TRIGGER_EXT = 0,
    PROBE_TRIGGER_Z_PHASE = 1
} Probe_TriggerSource_t;

typedef enum {
    PROBE_EDGE_NONE = 0,
    PROBE_EDGE_POSITIVE = 1,
    PROBE_EDGE_NEGATIVE = 2,
    PROBE_EDGE_BOTH = 3
} Probe_Edge_t;

typedef enum {
    PROBE_CTRL_STATE_IDLE=0,
    PROBE_CTRL_STATE_OFF,        /* 60B8 enable is 0, hardware register is forced disabled. */
    PROBE_CTRL_STATE_CONFIGURE,  /* 60B8 just changed from 0 to 1, apply latest 60B8 once. */
    PROBE_CTRL_STATE_CAPTURE,    /* Capture is running. Ignore 60B8 config changes until OFF. */
    PROBE_CTRL_STATE_FAULT       /* Invalid local configuration or register binding. */
} Probe_ControlState_t;

typedef struct {
    uint8_t trig_source_select_ext;
    uint8_t trig_source_select_z_phase;
    uint8_t capture_source_select[DEVICE_ENC_NUM];
    bool offset_enable;
    bool offset_time_mode;
} Probe_ChannelHwConfig_t;

typedef struct {
    uint16_t last_record_count[PROBE_TOUCH_NUM];
    uint16_t applied_60b8[PROBE_TOUCH_NUM];
    uint8_t toggle[PROBE_TOUCH_NUM];
    uint16_t last_finish[PROBE_TOUCH_NUM];
    bool record_initialized[PROBE_TOUCH_NUM];
    Probe_ControlState_t ctrl_state[PROBE_TOUCH_NUM];
} Probe_Runtime_t;



typedef struct {
    uint16_t touch_probe_function_60b8;
    uint16_t applied_touch_probe_function_60b8;
    uint16_t touch_probe_status_60b9;
    Probe_ControlState_t control_state;
    bool enabled;
    bool active;
    bool captured;
    bool changed;
    bool reconfigured;
    bool toggle_state;
    Probe_CaptureMode_t mode;
    Probe_TriggerSource_t trigger_source;
    Probe_Edge_t edge;
    int32_t ethercat_latched_position;
    uint16_t record_count;
    int32_t capture_result;
    uint16_t status_value;
} Probe_ChannelState_t;

typedef struct {
    uint16_t axis;
    uint16_t enc_sel;
    Probe_Reg_t Reg;
    const Probe_ChannelHwConfig_t *hw_config;
    Probe_Runtime_t Runtime;

    Probe_ChannelState_t g_probe_state[PROBE_TOUCH_NUM];
} Probe_Handle_t;



void Probe_Runtime_Init(Probe_Runtime_t *runtime);
void Probe_Handle_Init(Probe_Handle_t *handle, uint16_t axis,uint16_t enc_sel);
bool Probe_Handle_BindReg(Probe_Handle_t *handle, const Probe_Reg_t *reg);

/*
 * State-machine entry points.
 * Call Probe_ProcessFromBus() cyclically after RxPDO 60B8 has been refreshed.
 * Configuration is applied to Probe_Reg_t only on OFF -> enabled transition.
 */
bool Probe_Channel_ProcessFromBus(Probe_Handle_t *handle,
                                  Probe_Channel_t channel,
                                  Probe_ChannelState_t *state);
bool Probe_ProcessFromBus(Probe_Handle_t *handle,
                          Probe_ChannelState_t state[2]);

/* Backward-compatible aliases. They now run the same state machine. */
bool Probe_Channel_ApplyFromBus(Probe_Handle_t *handle,
                                Probe_Channel_t channel);

bool Probe_ApplyFromBus(Probe_Handle_t *handle,
                        const Probe_ChannelHwConfig_t hw_config[2]);
bool Probe_Channel_Poll(Probe_Handle_t *handle,
                        Probe_Channel_t channel,
                        Probe_ChannelState_t *state);

bool Probe_Channel_Stop(Probe_Handle_t *handle, Probe_Channel_t channel);
bool Probe_Channel_ClearFinish(Probe_Handle_t *handle, Probe_Channel_t channel);

void Probe_Service_PollAll(void);

void ProbeSysFpgaPos(Probe_Handle_t *handle,int32_t pos_offset);
#ifdef __cplusplus
}
#endif

#endif /* PROBE_REG_TOUCH_PROBE_H */
