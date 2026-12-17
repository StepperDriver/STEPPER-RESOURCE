#ifndef CIA402_PDS_HSM_H
#define CIA402_PDS_HSM_H

#include "d_bsp_api.h"
#include "d_shm_struct.h"
#include "hsm_core.h"
#include "cia402_mode_policy.h"


DRIVER_HEADER



/* -------------------- Configuration -------------------- */

/* Max number of PDS instances (usually = axis count). Override in build system if needed. */
#ifndef CIA402_PDS_MAX_INSTANCES
#define CIA402_PDS_MAX_INSTANCES  (1u)
#endif

/* Optional project macro compatibility / fallbacks */
#ifndef CIA402_PDS_RSS_DELAY_LIMIT
#ifdef RSS_DELAY_LIMIT
#define CIA402_PDS_RSS_DELAY_LIMIT   (RSS_DELAY_LIMIT)
#else
#define CIA402_PDS_RSS_DELAY_LIMIT   (1000u)
#endif
#endif

#ifndef CIA402_PDS_RESET_ALARM_TIME_LIMIT
#ifdef RESET_ALARM_TIME_LIMIT
#define CIA402_PDS_RESET_ALARM_TIME_LIMIT   (RESET_ALARM_TIME_LIMIT)
#else
#define CIA402_PDS_RESET_ALARM_TIME_LIMIT   (50u)
#endif
#endif

#ifndef CIA402_PDS_ALARM_PULSE_OUT_TIME
#ifdef ECAT_ALARM_PULSE_OUT_TIME
#define CIA402_PDS_ALARM_PULSE_OUT_TIME     (ECAT_ALARM_PULSE_OUT_TIME)
#else
#define CIA402_PDS_ALARM_PULSE_OUT_TIME     (200u)
#endif
#endif

/* -------------------- Actions / flags -------------------- */

/* Side-effect flags: keep PDS core independent; outer layer (EcatSevMachine) performs these. */
#define CIA402_PDS_ACTF_NONE                 (0u)
#define CIA402_PDS_ACTF_CLR_INTER_MODE       (1u << 0)  /* request: pGS_Para->interClrMode.ALL = 0 */
#define CIA402_PDS_ACTF_CLR_POS_CMD_OFFSET   (1u << 1)  /* request: clear pos_cmd_offset (guarded by project flags) */
#define CIA402_PDS_ACTF_SYNC_POS_CMD_BUF     (1u << 2)  /* request: arm CSP enable-position sync */
#define CIA402_PDS_ACTF_CANCEL_POS_SYNC      (1u << 4)  /* cancel pending CSP sync; keep latched offset */

/* Driver internal mode request (only used when the PDS state forces a special mode). */
//typedef enum
//{
//  CIA402_MODE_REQ_NONE       = 0,
//  CIA402_MODE_REQ_QUICK_STOP = 1,
//} Cia402ModeReq;


#define CIA_POS_LOOP_ALLOW_DELAYTIME    10//10


/* -------------------------------------------------------------------------- */
/* Fallback macros for standalone compilation (kept compatible with existing)  */
/* -------------------------------------------------------------------------- */

#ifndef STATE_NOT_READY_TO_SWITCH_ON
#define STATE_NOT_READY_TO_SWITCH_ON        (0x0001u)
#endif
#ifndef STATE_SWITCH_ON_DISABLED
#define STATE_SWITCH_ON_DISABLED            (0x0002u)
#endif
#ifndef STATE_READY_TO_SWITCH_ON
#define STATE_READY_TO_SWITCH_ON            (0x0004u)
#endif
#ifndef STATE_SWITCHED_ON
#define STATE_SWITCHED_ON                   (0x0008u)
#endif
#ifndef STATE_OPERATION_ENABLED
#define STATE_OPERATION_ENABLED             (0x0010u)
#endif
#ifndef STATE_QUICK_STOP_ACTIVE
#define STATE_QUICK_STOP_ACTIVE             (0x0020u)
#endif
#ifndef STATE_FAULT_REACTION_ACTIVE
#define STATE_FAULT_REACTION_ACTIVE         (0x0040u)
#endif
#ifndef STATE_FAULT
#define STATE_FAULT                         (0x0080u)
#endif

#ifndef STATUSWORD_CTLCMD_RECEIVE
#define STATUSWORD_CTLCMD_RECEIVE                           0x1000
#endif

#ifndef STATUSWORD_STATE_NOTREADYTOSWITCHON
#define STATUSWORD_STATE_NOTREADYTOSWITCHON (0x0000u)
#endif
#ifndef STATUSWORD_STATE_SWITCHEDONDISABLED
#define STATUSWORD_STATE_SWITCHEDONDISABLED (0x0070u)
#endif
#ifndef STATUSWORD_STATE_READYTOSWITCHON
#define STATUSWORD_STATE_READYTOSWITCHON    (0x0031u)
#endif
#ifndef STATUSWORD_STATE_SWITCHEDON
#define STATUSWORD_STATE_SWITCHEDON         (0x0033u)
#endif
#ifndef STATUSWORD_STATE_OPERATIONENABLED
#define STATUSWORD_STATE_OPERATIONENABLED   (0x0037u)
#endif
#ifndef STATUSWORD_STATE_QUICKSTOPACTIVE
#define STATUSWORD_STATE_QUICKSTOPACTIVE    (0x0017u)
#endif
#ifndef STATUSWORD_STATE_FAULTREACTIONACTIVE
#define STATUSWORD_STATE_FAULTREACTIONACTIVE (0x001Fu)
#endif
#ifndef STATUSWORD_STATE_FAULT
#define STATUSWORD_STATE_FAULT              (0x0018u)
#endif

#ifndef CONTROLWORD_COMMAND_SHUTDOWN_MASK
#define CONTROLWORD_COMMAND_SHUTDOWN_MASK   (0x0087u)
#endif
#ifndef CONTROLWORD_COMMAND_SHUTDOWN
#define CONTROLWORD_COMMAND_SHUTDOWN        (0x0006u)
#endif

#ifndef CONTROLWORD_COMMAND_SWITCHON_MASK
#define CONTROLWORD_COMMAND_SWITCHON_MASK   (0x0087u)
#endif
#ifndef CONTROLWORD_COMMAND_SWITCHON
#define CONTROLWORD_COMMAND_SWITCHON        (0x0007u)
#endif

#ifndef CONTROLWORD_COMMAND_ENABLEOPERATION_MASK
#define CONTROLWORD_COMMAND_ENABLEOPERATION_MASK (0x008Fu)
#endif
#ifndef CONTROLWORD_COMMAND_ENABLEOPERATION
#define CONTROLWORD_COMMAND_ENABLEOPERATION (0x000Fu)
#endif

#ifndef CONTROLWORD_COMMAND_DISABLEOPERATION_MASK
#define CONTROLWORD_COMMAND_DISABLEOPERATION_MASK (0x008Fu)
#endif
#ifndef CONTROLWORD_COMMAND_DISABLEOPERATION
#define CONTROLWORD_COMMAND_DISABLEOPERATION (0x0007u)
#endif

#ifndef CONTROLWORD_COMMAND_DISABLEVOLTAGE_MASK
#define CONTROLWORD_COMMAND_DISABLEVOLTAGE_MASK (0x0082u)
#endif
#ifndef CONTROLWORD_COMMAND_DISABLEVOLTAGE
#define CONTROLWORD_COMMAND_DISABLEVOLTAGE  (0x0000u)
#endif

#ifndef CONTROLWORD_COMMAND_QUICKSTOP_MASK
#define CONTROLWORD_COMMAND_QUICKSTOP_MASK  (0x0086u)
#endif
#ifndef CONTROLWORD_COMMAND_QUICKSTOP
#define CONTROLWORD_COMMAND_QUICKSTOP       (0x0002u)
#endif

#ifndef CONTROLWORD_COMMAND_FAULTRESET_MASK
#define CONTROLWORD_COMMAND_FAULTRESET_MASK (0x0080u)
#endif
#ifndef CONTROLWORD_COMMAND_FAULTRESET
#define CONTROLWORD_COMMAND_FAULTRESET      (0x0080u)
#endif

#ifndef ECAT_INTERSERVON_CMD
#define ECAT_INTERSERVON_CMD                (0x0009u)
#endif
#ifndef ECAT_INTERSERVOFF_CMD
#define ECAT_INTERSERVOFF_CMD               (0x0000u)
#endif

#ifndef ECAT_STATEMACHINE_OP
#define ECAT_STATEMACHINE_OP                (8u)
#endif

//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
typedef struct	ins_ctlw_bits
{
	uint16_t		SO		: 1;														// servo enable instruction bit
	uint16_t		EO		: 1;														// enable operation instruction bit
	uint16_t		FR		: 1;														// system reset instruction bit
	uint16_t		EV		: 1;														// voltage enable instruction bit

	uint16_t		OMS		: 4;														// servo driver work mode	

	uint16_t		res		: 8;														// reserved
}INS_CTLW_BITS;


typedef	union
{
	uint16_t					all;
	INS_CTLW_BITS			bit; 
}tDrvInsCtlW;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
typedef struct	ins_stsw_bits
{
	uint16_t		RTSO	: 1;														// servo ready state status
	uint16_t		SOS		: 1;														// servo on state status
	uint16_t		OES		: 1;														// operation enable status
	uint16_t		VES		: 1;														// voltage enable status

	uint16_t		RSS		: 1;														// motor running status
	uint16_t		TRS		: 1;														// target reached status
	uint16_t		FALT	: 1;														// servo fault status
	uint16_t		res1	: 1;														// reserved

	uint16_t		OMSS	: 4;														// driver work mode status

    uint16_t		res2	: 4;														// reserved
}INS_STSW_BITS;


typedef	union
{
	uint16_t					all;
	INS_STSW_BITS			bit; 
}tDrvInsStsW;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=

/* -------------------- IO structures -------------------- */

typedef struct
{
  ecat_ctl_word controlword;         /* CiA402 controlword (0x6040) */
  uint16_t al_status;           /* EtherCAT AL state (optional; pass 0 if unused) */

  tDrvInsStsW sev_sts;
  
  
  int8_t setModeDisplay;
  int8_t modeDisplay;

  uint16_t halt_option_code;    /* quick stop / halt option code (project specific) */
  uint8_t  pos_loop_allow;      /* project specific gate: OP->SwitchedOn transition */

  /* project special handling (optional) */
  uint8_t  gantry_en;
  uint8_t  gantry_master;       /* 1: leave FAULT with additional delay */
  uint16_t reset_alarm_time_limit;
  uint16_t alarm_pulse_out_time;
} Cia402PdsInputs;

typedef struct
{
  uint16_t cia_state;           /* one of STATE_* */
  ecat_sts_word statusword;          /* CiA402 statusword base bits (0x6041) */
  uint16_t act_cmd;             /* internal driver command (e.g. ECAT_INTERSERVON_CMD) */
  uint16_t  ctl_omss;
  uint16_t  mode_req;            /* Cia402ModeReq */
  uint8_t  reset_out;           /* internal driver reset output (mapped from CiA bit7/pulsed) */
  uint8_t  last_transition;     /* CiA402 transition number (0 if none) */
  uint32_t action_flags;        /* CIA402_PDS_ACTF_* */
  uint16_t ecat_stsword_home;      /* legacy vendor status extension */
  int8_t   mode_display_6061;      /* 0x6061 to publish; -128 => no change */
  uint8_t  ecat_stsword_home_valid;/* 1 => apply ecat_stsword_home */
} Cia402PdsOutputs;

typedef struct st_ecat_mode
{
     QHsm super;
     int8_t mode;
}ecat_mode_t;

/* -------------------- PDS HSM instance -------------------- */

typedef struct
{
  QHsm super;

  /* cached inputs */
  Cia402PdsInputs  in;

  /* current outputs */
  Cia402PdsOutputs out;

  /* internal timers / flags */
  uint32_t rss_timeout;
  uint8_t  rss_timeout_flag;

  /* fault reset helpers (ported from legacy implementation) */
  uint8_t  reset_flg;
  uint8_t  reset_cnt;
  uint16_t clear_alm_count;
  uint8_t  clear_alm_pulse;
  uint16_t reset_alarm_timeout;

  uint16_t s_inited;

  uint16_t ciaPosLoopDelay;

  /* mode policy helpers */
  int8_t   stable_mode_cmd;
  uint8_t   last_mode_cmd;
  uint8_t  mode_stable_cnt;

  /* axis id for per-axis mode extensions (set by adapter each cycle) */
  uint16_t axis_id;

  /* persistent mode policy objects (avoid stack+memset per cycle) */
  Cia402ModeCtx mode_ctx;
  Cia402ModeOut mode_out;

  void* extend_ctl;
} ecat_pds_t;

/* Construction / access */
void Cia402PdsHsm_ctor(ecat_pds_t *me);
void Cia402PdsHsm_init(ecat_pds_t *me);



/* Force state (used by outer logic to override PDS) */
void Cia402PdsHsm_force_fault_reaction(ecat_pds_t *me);
void Cia402PdsHsm_force_switch_on_disabled(ecat_pds_t *me);

/* Update inputs + run one cycle. */
void Cia402PdsHsm_process(ecat_pds_t *me, const Cia402PdsInputs *in, Cia402PdsOutputs *out);

DRIVER_FOOTER

#endif /* CIA402_PDS_HSM_H */
