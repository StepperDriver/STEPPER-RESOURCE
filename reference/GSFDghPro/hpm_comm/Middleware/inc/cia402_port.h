\
#ifndef CIA402_PDS_PORT_H
#define CIA402_PDS_PORT_H

/*
 * Project port layer for CiA402 PDS adapter.
 *
 * Goal: keep cia402_pds_hsm.c/.h fully project-agnostic, and keep ecatCia402.c
 * "extremely slim" (parse PDO -> call adapter -> done).
 *
 * You implement the functions below ONCE (typically in cia402_pds_port_project.c),
 * mapping them to your project's variables (RxPDO/TxPDO, drive status bits, etc.).
 */

#include "d_bsp_api.h"


  
DRIVER_HEADER

#ifndef CIA402_AXIS_COUNT
/* Adjust to your axis count (compile-time constant). */
#define CIA402_AXIS_COUNT 1u
#endif

/* ========= Input getters ========= */






uint16_t cia402_port_get_controlword(uint16_t axis);


/* Drive feedback bits (use your existing DrvMchSts semantics) */
uint16_t  sev_port_get_drv_sts(uint16_t axis);  /* 1 = fault present */
uint16_t  sev_port_get_sev_mode(uint16_t axis); 

uint16_t  sev_port_get_usr_mode(uint16_t axis); 

int32_t cia402_port_get_position_actual(uint16_t axis);

uint16_t  sev_port_get_ctl_source(uint16_t axis);

int8_t   cia402_port_get_drv_mode(uint16_t axis);
uint8_t  cia402_port_get_drv_falt(uint16_t axis);  /* 1 = fault present */
uint8_t  cia402_port_get_drv_rtso(uint16_t axis);  /* 1 = drive on reached */
uint8_t  cia402_port_get_drv_sos(uint16_t axis);
uint8_t  cia402_port_get_drv_rss(uint16_t axis);   /* 1 = speed non-zero (or RSS bit meaning in your project) */

/* CiA402 option code (quick stop option code 0x605A or your mapped field) */
uint16_t cia402_port_get_quickstop_option_code(uint16_t axis);

/* Project gating (keep same semantics as your old PDS code) */
uint8_t  cia402_port_get_pos_loop_allow(uint16_t axis);

/* EtherCAT AL status if you gate enable on OP (optional; return 0 if unused) */
uint8_t  cia402_port_get_al_status(uint16_t axis);

/* Optional: if you kept the "gantry master delay + pulse reset" behavior in HSM */
uint8_t  cia402_port_get_gantry_master(uint16_t axis);
uint16_t cia402_port_get_reset_alarm_time_limit(uint16_t axis);
uint16_t cia402_port_get_alarm_pulse_out_time(uint16_t axis);


/* CiA402 0x6060 (Modes of operation command) from RxPDO */
uint8_t  cia402_port_get_set_mode_display(uint16_t axis);

/* ========= Output setters ========= */

void cia402_port_set_statusword(uint16_t axis, uint16_t statusword);
void sev_port_set_cmd(uint16_t axis, uint16_t act_cmd);
void sev_port_set_reset_out(uint16_t axis, uint8_t reset_out);

/* When HSM requests external mode switch (e.g., QuickStopActive -> request QUIK_STOP_INS_MODE) */
void cia402_port_set_mode_req(uint16_t axis, uint16_t mode_req);

/* 0x6061 Modes of operation display (TxPDO). Policy may request publishing this. */
void cia402_port_set_mode_display_6061(uint16_t axis, int8_t mode_display);

/* Apply project side-effects that used to be embedded in your big PDS switch-case */
void cia402_port_apply_action_flags(uint16_t axis, uint32_t action_flags);

/* Optional: keep your legacy variable in sync, e.g. pGS_Para->Cia_ServoMchSts = state */
void cia402_port_set_cia_state_mirror(uint16_t axis, uint16_t cia_state);


void cia402_port_set_statusword_external(uint16_t axis, uint16_t statusword);

void cia402_clear_home_step();

void cia402_port_set_mode_override(uint16_t axis, int8_t mode_cmd_6060);

uint8_t cia402_port_get_psrc_sel(uint16_t axis);
int32_t cia402_port_get_target_position(uint16_t axis);

void cia402_port_prof_pos_prepare(uint16_t axis, int32_t target_pos, int32_t actual_pos);
void cia402_port_prof_pos_reset_diff(uint16_t axis);
void cia402_port_alarm_publish(uint16_t axis);

void cia402_port_update_tx_cmd(uint16_t axis);
void cia402_port_update_rx_cmd(uint16_t axis);
void cia402_port_csp_pos_sync_process(uint16_t axis);
int16_t cia402_al_state();
void    cia402_port_hm_set_home_n35_flag(uint16_t axis, int16_t v);

int16_t getSevEncChl(uint16_t axis);
int16_t getTouchProbeExtNum(uint16_t axis,uint16_t chl);

int16_t getDevRuning(uint16_t axis);

DRIVER_FOOTER

#endif /* CIA402_PDS_PORT_H */
