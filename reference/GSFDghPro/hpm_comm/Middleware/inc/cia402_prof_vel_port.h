#ifndef CIA402_PROF_VEL_PORT_H
#define CIA402_PROF_VEL_PORT_H

#include "d_bsp_api.h"




DRIVER_HEADER

/* Profile Velocity (PP) legacy variables accessors (implemented by project) */
void  cia402_port_pv_cmd(uint16_t axis);
uint16_t cia402_get_vel_sts(uint16_t axis);
DRIVER_FOOTER

#endif /* CIA402_PROF_VEL_PORT_H */
