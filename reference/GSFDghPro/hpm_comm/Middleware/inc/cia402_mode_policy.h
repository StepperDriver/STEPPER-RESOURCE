\
#ifndef CIA402_MODE_POLICY_H
#define CIA402_MODE_POLICY_H

#include "d_bsp_api.h"
#include "d_shm_struct.h"


#include "cia402_ext_params.h"
  
DRIVER_HEADER


/* Map range: we only need to cover standard 6060 values used in this project. */
#define CIA402_MODE_CFG_MAP_SIZE  16u

/* Project actions (extend as needed) */
typedef uint32_t Cia402ActionFlags;

/* Reuse existing action bits where possible (defined in cia402_pds_hsm.h). */
#ifndef CIA402_PDS_ACTF_CLR_INTER_MODE
#define CIA402_PDS_ACTF_CLR_INTER_MODE        (1u << 0)
#endif

#ifndef CIA402_PDS_ACTF_CLR_POS_CMD_OFFSET
#define CIA402_PDS_ACTF_CLR_POS_CMD_OFFSET    (1u << 1)
#endif

#ifndef CIA402_PDS_ACTF_SYNC_POS_CMD_BUF
#define CIA402_PDS_ACTF_SYNC_POS_CMD_BUF      (1u << 2)
#endif

#ifndef CIA402_PDS_ACTF_PP_POS_CMD_BUF
#define CIA402_PDS_ACTF_PP_POS_CMD_BUF      (1u << 3)
#endif

/* CiA402 modes of operation (0x6060) standard values */
typedef enum {
  CIA402_MDO_KEEP = -2,
  CIA402_MOO_NONE = -1,
  CIA402_MOO_PROFILE_POSITION = 1,
  CIA402_MOO_PROFILE_VELOCITY = 3,
  CIA402_MOO_PROFILE_TORQUE   = 4,
  CIA402_MOO_HOMING           = 6,
  CIA402_MOO_INTERP_POSITION  = 7,
  CIA402_MOO_CSP              = 8,
  CIA402_MOO_CSV              = 9,
  CIA402_MOO_CST              = 10
} Cia402Mode;


typedef union
{
  uint16_t all;
  struct
  {
    uint16_t set_new_pos_flag:1;
    uint16_t mutex_stop:1;
    uint16_t encSyncpro:1;
    uint16_t rsv:13;
  }bit;
}pp_flag;

/* index helper: use a dense table behind sparse 6060 values */
typedef enum {
  MCFG_IDLE = 0,
  MCFG_PP,
  MCFG_PV,
  MCFG_PT,
  MCFG_HM,
  MCFG_IP,
  MCFG_CSP,
  MCFG_CSV,
  MCFG_CST,
  MCFG_MAX
} Cia402ModeCfgIndex;

/* -------------------------------------------------------------------------- */
/* Mode configuration (split structs per mode; base-first for safe casting) */

typedef struct {
  uint16_t enter_delay_cycles;//后续在enter函数赋值，然后在cycle呢里进行计数延迟if (ext && ext->enter_guard_cnt > 0u) {
  //ext->enter_guard_cnt--;
  uint16_t exit_delay_cycles;
  Cia402ActionFlags enter_actions;//配置动态修改也可以，两种方式,通过enter和exit幅值配置的这个动作就行
  Cia402ActionFlags exit_actions;
  
  uint16_t ppcmd_dir;
  uint16_t pcmd_src;
} Cia402ModeCfgBase;

typedef struct {
  Cia402ModeCfgBase base;
  uint16_t halt_delay_limit; /* PROFILE_POSITION */
} Cia402ModeCfgProfPos;

typedef struct {
  Cia402ModeCfgBase base;
  uint16_t leave_delay_limit; /* HOMING */
  int16_t homeFinish;
} Cia402ModeCfgHoming;

typedef struct {
  Cia402ModeCfgBase base;
  uint16_t home_to_csp_display_delay; /* CSP */
} Cia402ModeCfgCsp;

typedef struct {
  Cia402ModeCfgBase base;
} Cia402ModeCfgDefault;

/* Storage for all configs of one axis (no malloc) */
typedef struct {
  Cia402ModeCfgDefault def;
  Cia402ModeCfgProfPos pp;
  Cia402ModeCfgHoming  homing;
  Cia402ModeCfgCsp     csp;
} Cia402AxisModeCfgStore;

/* Context passed to policies (project-specific data comes via extend_ctl) */
typedef struct {
  uint16_t axis;
  int8_t   mode_cmd_6060;     /* request (RxPDO 6060) */
  int8_t   mode_active_6061;  /* active/display */

  uint16_t controlword;      /* 0x6040 Controlword (for Halt etc.) */
  uint16_t sev_mode;         /* project drive mode feedback (legacy OMSS) */
  uint16_t usr_mode;
  //uint8_t  trs_flag;
  //uint8_t  op_enabled;        /* 1 if PDS is in OP enabled and drive SOS is 1 */
  //uint8_t  fault;             /* 1 if drive fault latched */
  
  int16_t req_step;
  int16_t sev_sts;
  
  pp_flag  flag;
  void*    extend_ctl;        /* project extension (optional, can be NULL) */
} Cia402ModeCtx;

/* Scheme-B: per-axis extension storage for migrating legacy mode code.
 * You can extend this struct as you port variables from ecatCia402.c.
 */
typedef struct {
  uint16_t homeDelay;
  uint16_t homeDelayLimit;

  uint8_t  mode_chg_flag;
  uint16_t comp_delay_mode_cnt;

  ecat_sts_word ecat_stsword_home_shadow;

  /* Scheme-B: pending mode switch target; -1 => none */
  int8_t   pending_mode;
  
  uint16_t last_cia_state;
  
    /* Profile Position runtime state (migrated from legacy HomePara/flags) */
  uint16_t pp_halt_delay_cnt;
  uint8_t  pp_halt_flag;

  /* ---- volatile params snapshot (from extend_ctl) ---- */
  Cia402ExtParams ext_snap;
  uint8_t  ext_valid;//表示1，表示数据完整更新，
  uint32_t ext_seq; //更新次数
  
   /* ---- Per-axis mode configuration ---- */
  uint8_t cfg_inited;
  const Cia402ModeCfgBase* cfg_map[CIA402_MODE_CFG_MAP_SIZE];
  Cia402AxisModeCfgStore cfg_store;
  
} Cia402ModeLegacyExt;

/* Policy output */
typedef struct {
  Cia402ActionFlags actions;  /* OR of CIA402_PDS_ACTF_* */
  uint16_t mode_req;           /* internal INS_MODE request (0 if none) */
  /* Scheme-B: policy may veto/modify the effective 6060 command that the HSM should latch.
   * - Initialize to requested to_mode.
   * - Set to from_mode to “stay” in current mode.
   */
  uint16_t ecat_stsword_home;      /* vendor/status extension word (legacy EcatStsWord_home.ALL) */
  uint16_t ctl_act_func;
  int32_t posCmdBuf;
  
  uint8_t  ecat_stsword_home_valid;/* 1 => apply ecat_stsword_home */
  int8_t effective_mode_cmd_6060;
  /* Optional outputs for full legacy migration: */
  int8_t   mode_display_6061;      /* -128 => don't touch; otherwise write 0x6061 */
  //int16_t homeFinish;
} Cia402ModeOut;

struct Cia402ModePolicy;
typedef struct Cia402ModePolicy Cia402ModePolicy;

struct Cia402ModePolicy {
  const char* name;

  Cia402ActionFlags enter_actions;
  Cia402ActionFlags exit_actions;

  void (*on_enter)(Cia402ModeCtx* c, Cia402ModeOut* o, int8_t from_mode);
  void (*on_cycle)(Cia402ModeCtx* c, Cia402ModeOut* o);
  void (*on_exit) (Cia402ModeCtx* c, Cia402ModeOut* o, int8_t to_mode);
};

/* Map 6060 to policy. Returns NULL for unsupported/unknown modes. */
const Cia402ModePolicy* cia402_mode_get_policy(int8_t mode_cmd_6060);

/* Mode transition helper: calls exit(from) then enter(to) and accumulates actions. */
void cia402_mode_transition(Cia402ModeCtx* c, Cia402ModeOut* o, int8_t from_mode, int8_t to_mode);

/* Cycle helper: calls policy->on_cycle if present */
void cia402_mode_cycle(const Cia402ModePolicy* p, Cia402ModeCtx* c, Cia402ModeOut* o);

DRIVER_FOOTER

#endif /* CIA402_MODE_POLICY_H */
