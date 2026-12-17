#include "cia402_prof_vel_port.h"
#include "shm_io.h"
#include "cia402_port_cfg.h"

void  cia402_port_pv_cmd(uint16_t axis)
{
  pGS_SHMDATA->region[axis].wd_region.csv_cmd=CIA402_PORT_GET_TAR_VEL(axis);
}
