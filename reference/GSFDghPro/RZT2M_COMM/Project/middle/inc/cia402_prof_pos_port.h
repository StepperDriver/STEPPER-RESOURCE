#ifndef CIA402_PROF_POS_PORT_H
#define CIA402_PROF_POS_PORT_H

#include "d_bsp_api.h"




DRIVER_HEADER

/* Profile Position (PP) legacy variables accessors (implemented by project) */
uint16_t cia402_port_pp_is_link_net_pcmd(Cia402ModeCtx* c);
uint8_t  cia402_port_pp_driver_mode_change_ready(uint16_t axis, int8_t setModeDisplay);
//uint8_t  cia402_port_pp_get_drv_trs(uint16_t axis);
//uint8_t  cia402_port_pp_get_drv_rss(uint16_t axis);
//int8_t   cia402_port_pp_get_sev_mode(uint16_t axis);

//uint8_t  cia402_port_pp_get_set_new_pos_flag(uint16_t axis);
//void     cia402_port_pp_set_set_new_pos_flag(uint16_t axis, uint8_t v);
void     cia402_port_pp_set_tnest(uint16_t axis, uint8_t v);

//void     cia402_port_pp_set_posCmdBuf(uint16_t axis, int32_t v);
void     cia402_port_pp_set_pos_cmd_offset(uint16_t axis, int32_t v);
void     cia402_port_pp_set_proPosDiff(uint16_t axis, int32_t v);
int32_t  cia402_port_pp_calc_reverse_ppcmd(uint16_t axis);

//int32_t  cia402_port_pp_get_target_position(uint16_t axis);
//void     cia402_port_pp_set_home_finish(uint16_t axis, uint8_t v);

/* Home/status shadow word (project defines bit layout) */
void     cia402_port_pp_home_shadow_set_modefun(uint16_t axis, uint8_t v);
uint16_t cia402_port_pp_home_shadow_get(Cia402ModeLegacyExt* ext);

DRIVER_FOOTER

#endif /* CIA402_PROF_POS_PORT_H */
