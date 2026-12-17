#include "cia402_prof_vel_port.h"
#include "shm_io.h"
#include "cia402_port_cfg.h"

void  cia402_port_pv_cmd(uint16_t axis)
{
  pGS_SHMDATA->region[axis].wd_region.csv_cmd=CIA402_PORT_GET_TAR_VEL(axis);
}

uint16_t cia402_get_vel_sts(uint16_t axis)
{
  return  pGS_SHMDATA->region[axis].rd_region.vel_sts;
}
