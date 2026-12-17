#ifndef _FIELDBUS_H_
#define _FIELDBUS_H_

#include "d_bsp_api.h"
#include "d_shm_struct.h"

DRIVER_HEADER

typedef void* pfieldbus_ctl;


/** Shared Interface definition for CAN */
typedef struct st_fieldbus_api
{
	int16_t(*init)(pfieldbus_ctl p_ctrl);
}fieldbus_api_t;

typedef struct st_fieldbus_ctl
{
   uint16_t all_save_flash_flag;
}fieldbus_ctl_t;

typedef struct st_fieldbus_instance
{
   res_device_t com_dev;
   void *ctl;
   fieldbus_api_t  *p_api;
}fieldbus_instance_t;



void fieldbus_init(fieldbus_instance_t *p_instance);
//这里api函数后续





















DRIVER_FOOTER

#endif
