#ifndef _ETHERCAT_USER_H_
#define _ETHERCAT_USER_H_

#include "fieldbus_com.h"
#include "cia402_pds_hsm.h"

DRIVER_HEADER

typedef struct st_ecat_ctl
{
	fieldbus_ctl_t comm_ctl;
}ecat_ctl_t;

typedef struct st_ecat_cfg
{
	;
}ecat_cfg_t;

typedef ecat_ctl_t* pecat_ctl;
typedef ecat_cfg_t* pecat_cfg;

typedef struct st_cia402_hsm
{
  ecat_pds_t ecat_pds;
  ecat_mode_t ecat_mode;
}cia402_hsm_t;

struct st_ecat_api;

typedef struct st_ecat_instance
{
   cia402_hsm_t cia402_hsm[ECAT_AXIS_NUM];
  
   ecat_ctl_t ctl;
   ecat_cfg_t cfg;
   struct st_ecat_api const *p_api;
}ecat_instance_t;

typedef ecat_instance_t* pecat_instance_t;

typedef struct st_ecat_api
{
	int16_t(*init)(pecat_instance_t p_ctrl);
}ecat_api_t;


extern ecat_instance_t g_ecat_instance;

int16_t ec_cia402_apl_init(pecat_instance_t p_ctrl);
int16_t EcatSevMachine();

/* Simple per-axis instance pool (optional convenience helper). */
ecat_pds_t *ecat_hsm_get_instance(uint16_t axis);

DRIVER_FOOTER

#endif
