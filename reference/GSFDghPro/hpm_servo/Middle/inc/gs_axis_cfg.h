#ifndef GS_AXIS_CFG_H
#define GS_AXIS_CFG_H

#ifdef __cplusplus
extern "C" {
#endif

#include "d_common_api.h"
#include "d_shm_struct.h"
/* --------------------------------------------------------------------------
 * Axis configuration model
 *
 * This file defines the plain-data axis configuration used by:
 *   - gs_device_manager (runtime cached config)
 *   - gs_param_store    (persistent key/value mapping)
 *   - gs_od_write       (online update / apply)
 *
 * Design goals:
 *   1. No runtime pointers or opaque handles in this structure
 *   2. Safe to copy, compare, initialize, validate
 *   3. Independent from EEPROM/flash binary layout
 * -------------------------------------------------------------------------- */





/* Persistent axis field ids.
 * Use together with GS_PROP_MAKE_AXIS(axis, field).
 */
#define GS_AXIS_FIELD_MOT_SPD_LIMIT_MOLE         0x01u
#define GS_AXIS_FIELD_MOT_SPD_LIMIT_DENO         0x02u


/* Module encoding for per-axis prop ids.
 * Layout:
 *   bits 15..12 : module
 *   bits 11..8  : axis id
 *   bits 7..0   : field id
 */
#define GS_PROP_MOD_AXIS  0x1u

#define GS_PROP_MAKE_AXIS(axis, field) \
    (uint16_t)(((GS_PROP_MOD_AXIS & 0x0Fu) << 12) | (((axis) & 0x0Fu) << 8) | ((field) & 0xFFu))

#define GS_PROP_AXIS_GET_AXIS(prop)   (uint8_t)(((uint16_t)(prop) >> 8) & 0x0Fu)
#define GS_PROP_AXIS_GET_FIELD(prop)  (uint8_t)((uint16_t)(prop) & 0xFFu)
#define GS_PROP_IS_AXIS(prop)         ((((uint16_t)(prop) >> 12) & 0x0Fu) == GS_PROP_MOD_AXIS)

/* Default values */
#define GS_AXIS_CFG_DEFAULT_MOT_SPD_LIMIT_MOLE         0u
#define GS_AXIS_CFG_DEFAULT_MOT_SPD_LIMIT_DENO         0u



#ifndef GS_PRESS_STATIC_MODE_ENABLE_DEFAULT
#define GS_PRESS_STATIC_MODE_ENABLE_DEFAULT 1u
#endif

#ifndef GS_PRESS_EACT_PSRC_SEL_DEFAULT
#define GS_PRESS_EACT_PSRC_SEL_DEFAULT    2u
#define GS_PRESS_EACT_VSRC_SEL_DEFAULT    2u
#define GS_PRESS_EACT_CSRC_SEL_DEFAULT    2u
#define GS_PRESS_EACT_CMD_SRC_SEL_DEFAULT 1u
#endif

#ifndef GS_PRESS_FORCE_PSRC_SEL_DEFAULT
#define GS_PRESS_FORCE_PSRC_SEL_DEFAULT    0u
#define GS_PRESS_FORCE_VSRC_SEL_DEFAULT    4u
#define GS_PRESS_FORCE_CSRC_SEL_DEFAULT    0u
#define GS_PRESS_FORCE_CMD_SRC_SEL_DEFAULT 4u
#endif

#ifndef GS_PRESS_CRAFT_TYPE_DEFAULT
#define GS_PRESS_CRAFT_TYPE_DEFAULT GS_PRESS_CRAFT_TYPE_EASY
#endif

#ifndef GS_PRESS_FLEXIBLE_RESET_STEP_DEFAULT
#define GS_PRESS_FLEXIBLE_RESET_STEP_DEFAULT 0u
#endif

typedef struct gs_axis_cfg gs_axis_cfg_t;
typedef struct gs_axis_ctl gs_axis_ctl_t;
typedef struct gs_axis_api gs_axis_api_t;

typedef int16_t (*gs_axis_press_craft_process_t)(void *p_sev,
                                                 int16_t n_axis,
                                                 const gs_axis_cfg_t *axis_cfg,
                                                 gs_axis_ctl_t *axis_ctl);

typedef struct
{
    uint16_t psrc_sel;
    uint16_t vsrc_sel;
    uint16_t csrc_sel;
    uint16_t cmd_src_sel;
} gs_axis_src_sel_t;

typedef enum
{
    GS_PRESS_CRAFT_TYPE_EASY     = 0u,
    PRESS_CRAFT_FLOW_ZR     = 1u,
    GS_PRESS_CRAFT_TYPE_FLEXIBLE = 2u
} gs_press_craft_type_t;

typedef enum
{
    GS_AXIS_CFG_OK            = 0,
    GS_AXIS_CFG_EINVAL        = -1,
    GS_AXIS_CFG_ERANGE        = -2,
    GS_AXIS_CFG_EUNSUPPORTED  = -3
} gs_axis_cfg_rc_t;

typedef struct
{
    uint32_t k_torque_para;
} gs_axis_tqr_cfg_t;

/* Runtime torque-limit data. */
typedef struct
{
    uint16_t positive_limit_value; /**< \brief Positive Torque Limit Value (0x60E0)*/
    uint16_t negative_limit_value; /**< \brief Negative Torque Limit Value (0x60E1)*/
    uint16_t max_current_limit;
    int16_t  limit_max;
    int16_t  limit_min;

    const gs_axis_tqr_cfg_t *p_cfg;
} gs_axis_tqr_ctl_t;

/* Runtime torque-limit data. */
typedef struct
{
   uint16_t velWindow;
   uint16_t velWindowTime;
   uint16_t velThreshold;
   uint16_t velThresholdTime;

   uint16_t  home_acc_mask;
} gs_axis_vel_cfg_t;


typedef union
{
    uint16_t all;
    struct
    {
        uint16_t vel_reached_flag      : 1;
        uint16_t vel_zero_flag     : 1;
        uint16_t rsv          : 14;
    } bit;
} gs_axis_vel_sts_t;

/* Runtime torque-limit data. */
typedef struct
{
   int32_t fieldbus_vcmd;
   int32_t fieldbus_vel;
   int32_t fieldbus_err;
   uint16_t timeCount_a;
   uint16_t timeCount_b;
   gs_axis_vel_sts_t vel_sts;
   const gs_axis_vel_cfg_t *p_cfg;
} gs_axis_vel_ctl_t;


/* Press/force-control static configuration. */
typedef struct
{
    uint16_t enable_static_mode;
    uint16_t craft_type;
    uint16_t flexible_reset_step;
    gs_axis_src_sel_t eact_src;
    gs_axis_src_sel_t force_src;
} gs_axis_press_craft_cfg_t;

/* Compact craft status mirror; bit layout matches ObjCraftWordkMode. */
typedef union
{
    uint16_t all;
    struct
    {
        uint16_t step      : 4;
        uint16_t s_mode    : 4;
        uint16_t d_mode    : 4;
        uint16_t stop_flag : 1;
        uint16_t lppress   : 1;
        uint16_t rsv       : 2;
    } bit;
} gs_axis_press_craft_sts_t;

/* Press/force-control runtime data. */
typedef struct
{
    /* EtherCAT craft PDO mirror. */
    uint16_t rx_craft_control_word;  /* Ecat_RxPdo.ObjCraftControlWord.ALL */
    uint16_t tx_pml_flag;            /* Ecat_TxPdo.objPressCtlPmlFlag */
    uint16_t tx_pre_hold_flag;       /* Ecat_TxPdo.objPressPreHoldFlag */
    int32_t  tx_inner_press_fed;     /* Ecat_TxPdo.ObjInnPressFed */
    uint16_t tx_ctl_cnt;             /* Ecat_TxPdo.objPressCtlCnt */
    uint16_t tx_work_mode;           /* Ecat_TxPdo.ObjCraftWordkMode */

    /* Craft control/status mirror. */
    uint16_t ctl_word;               /* current ObjCraftControlWord.ALL */
    uint16_t ctl_word_last;          /* pGS_Para->sev_para[].craft_ctl_old.ALL */
    gs_axis_press_craft_sts_t sts;   /* pGS_Para->sev_para[].craft_sts */

    uint16_t mode_display;
    uint16_t mode_set;
    //uint16_t act_func;
    uint16_t flow_step;              /* pGS_Para->sev_para[].craftStep */
    uint16_t pre_first;              /* pGS_Para->sev_para[].pre_first */

    //uint16_t output_io;
} gs_axis_press_craft_ctl_t;


typedef struct
{
   
    uint16_t adse_chl;  //

} gs_hard_cfg_t;


typedef union
{
  uint32_t all;

  struct
  {
    uint32_t home_acc_write:1;
    uint32_t rsv:31;
  }bit;
}un_app_func_mask;

/* Plain-data runtime axis config snapshot */
struct gs_axis_cfg
{
    uint8_t  axis_id;
    uint32_t motSpdLimitMole;
    uint32_t motSpdLimitDeno;
    gs_hard_cfg_t hard_cfg;
    gs_axis_tqr_cfg_t tqr;
    gs_axis_vel_cfg_t vel;
    gs_axis_press_craft_cfg_t press;

    un_app_func_mask mask_axis_func;
};


/* Runtime torque-limit data. */
typedef struct
{
    uint16_t sts_word;//
    uint16_t omss_old;
    st_ecat_input_io_sts input_io;
    uint16_t inter_Sync_Flag;
} gs_axis_sev_ctl_t;

/* Position compare data belongs to the axis, not the device-wide cache. */
#define GS_POS_CMP_MODULES   2U
#define GS_POS_CMP_MAX_POINTS 64U

/* FRAM parameter indices, not FPGA register addresses. */
typedef struct
{
    uint32_t ctrl_low;
    uint32_t ctrl_high;
    uint32_t pos_num;
    uint32_t pulse_ctrl;
    uint32_t start_low;
    uint32_t start_high;
    uint32_t init_low;
    uint32_t init_high;
} gs_pos_cmp_fram_addr_t;

typedef struct
{
    int32_t  sdo_point[GS_POS_CMP_MAX_POINTS];   /* Original SDO order */
    int32_t  sorted_point[GS_POS_CMP_MAX_POINTS];/* ARM sorted copy */
    uint16_t point_num;                         /* 0..64 */
    uint16_t loaded;                            /* FRAM restore completed */
    gs_pos_cmp_fram_addr_t fram_addr;            /* Per-module FRAM indices */
} gs_pos_cmp_t;

struct gs_axis_ctl
{
    gs_axis_sev_ctl_t sev_ctl;
    gs_axis_vel_ctl_t vel;
    gs_axis_tqr_ctl_t tqr;
    gs_axis_press_craft_ctl_t press;
    gs_pos_cmp_t pos_cmp[GS_POS_CMP_MODULES];
};

/* Per-axis API table.  Runtime function pointers stay outside axis_cfg/axis_ctl. */
struct gs_axis_api
{
    gs_axis_press_craft_process_t press_craft_process;
};

/* Core lifecycle */
void gs_axis_cfg_init(gs_axis_cfg_t *cfg, uint8_t axis_id);
void gs_axis_cfg_init_default(gs_axis_cfg_t *cfg);
void gs_axis_api_init(gs_axis_api_t *api);
int  gs_axis_cfg_validate(const gs_axis_cfg_t *cfg);
int  gs_axis_cfg_is_valid_axis(uint8_t axis_id);


#ifdef __cplusplus
}
#endif

#endif /* GS_AXIS_CFG_H */
