#ifndef CIA402_EXT_PARAMS_H
#define CIA402_EXT_PARAMS_H

#include "d_bsp_api.h"

DRIVER_HEADER

#define CIA402_EXT_MAGIC 0x43494134u /* "CIA4" */
#define CIA402_EXT_VER   1u

typedef struct {
  uint32_t magic;
  uint16_t ver;
  uint16_t size;
  volatile uint32_t seq;   /* odd=writing, even=stable */  //cia402_ext_begin_write() 是写端热更新的“写入开始标记”，用来配合读端的 cia402_ext_snapshot() 防止读到“写了一半”的参数（撕裂数据）
} Cia402ExtHdr;

/* -------- per-mode volatile parameters (examples) -------- */

/* Profile Position (0x6060 = 1) */
typedef struct {
  uint16_t ctl_word_lst;
  int32_t  pos_kp;            /* example: position loop gain */
} Cia402ExtPp;

/* Profile Velocity (0x6060 = 3) */
typedef struct {
  int32_t  target_velocity;
  int32_t  profile_acc;
  int32_t  profile_dec;
  uint16_t ctrlword_mask;
  uint16_t statusword_mask;

  /* runtime state / shadow */
  uint16_t vendor_statusword_shadow;
  uint16_t inn_statusword_shadow;
  uint16_t sev_mode_shadow;
} Cia402ExtPv;

/* Homing (0x6060 = 6) */
typedef struct {
  
    /* ---- parameters (typically configured by SDO/parameter download) ---- */
  //int16_t  home_type;              /* legacy: *phome_type */
  //int32_t  home_sw_sch_vel_cmd;    /* legacy: *phome_sw_sch_vel_cmd */
  //int32_t  home_index_sch_vel_cmd; /* legacy: *phome_index_sch_vel_cmd */
  //int32_t  home_offset_vel_cmd;    /* legacy: *phome_offset_vel_cmd */
  //int32_t  home_pos_offset;        /* legacy: *phome_pos_offset */
  //int16_t  home_start_dir;         /* legacy: *phome_start_dir */
  uint32_t timeout_ms;             /* optional: homing timeout */

  /* ---- runtime state (legacy HomePara[n_axis].xxx) ---- */
  uint16_t  HomeStartMaskBit;
  
  uint8_t  HomeStep;
  uint8_t  HomeStop;
  uint8_t  homeFinish;             /* legacy: homeFinish flag */
  //uint8_t  home_finish_flag;       /* legacy: *phome_finish_flag (latched value) */
  uint8_t  fix_pos_flag;           /* legacy: *pfix_pos_flag (latched value) */
  uint8_t  haltFlag;
  
  uint16_t homeDelay;
  uint16_t homeDelayLimit;
  uint16_t haltDelayCount;
  uint16_t home_finish_delay;      /* legacy home_finish_delay */

  /* ---- diagnostic / shadow ---- */
  uint16_t inn_statusword_shadow;  /* legacy: *pStsWord (optional mirror for debug) */
  uint8_t  sev_mode_shadow;        /* legacy: *pSevMode (optional mirror for debug) */
  uint8_t  rsv_u8_2;
  
} Cia402ExtHm;

/* Cyclic Synchronous Position (0x6060 = 8) */
typedef struct {
  int32_t  csp_filter;        /* example */
  int32_t  csp_limit;         /* example */
} Cia402ExtCsp;

typedef struct {
  Cia402ExtPp  pp;
  Cia402ExtPv  pv;
  Cia402ExtHm  hm;
  Cia402ExtCsp csp;
  /* add csv/cst... here */
} Cia402ExtModes;

/* One block per axis */
typedef struct {
  Cia402ExtHdr hdr;

  int8_t  mode_hint;          /* optional: for debug / trace */
  int8_t  rsv8[3];

  /* common volatile parameters */
  uint32_t common_timeout_ms;

  /* per-mode volatile parameters */
  Cia402ExtModes m;
} Cia402ExtParams;

/* Snapshot helper: avoid torn reads during hot update */
int cia402_ext_snapshot(const Cia402ExtParams* p, Cia402ExtParams* out);

/* Write-side helpers: use odd/even seq to prevent torn reads */
void cia402_ext_begin_write(Cia402ExtParams* p);
void cia402_ext_end_write(Cia402ExtParams* p);
void cia402_ext_init(Cia402ExtParams* p);

DRIVER_FOOTER

#endif /* CIA402_EXT_PARAMS_H */
