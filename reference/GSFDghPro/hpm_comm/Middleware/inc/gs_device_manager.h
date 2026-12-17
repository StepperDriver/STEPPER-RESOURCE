#ifndef GS_DEVICE_MANAGER_H
#define GS_DEVICE_MANAGER_H

#include "d_bsp_api.h"
#include "panel_op.h"
#include "ethercat_user.h"
#include "probe_reg_touch_probe.h"
//#include "FreeRTOS.h"
//#include "semphr.h"
#include "poscmp_reg_out.h"


typedef enum {
  
  mutex_type_SDO
    
}un_mutex_type;


typedef int32_t  mutexHandle;

typedef struct {
    uint16_t modbusByteRev;
} gs_modbus_device_t;


typedef struct {
    gs_modbus_device_t dev_modbus[1];
    hmi_instance_t hmi_instance;
    fieldbus_instance_t fieldbus_instance;
    mutexHandle mutex[2];
    Probe_Handle_t dev_probe[DEVICE_AXIS_NUM];
    PosCmp_Handle_t dev_poscmp[DEVICE_AXIS_NUM];
} gs_device_t;

extern gs_device_t g_devices;

gs_device_t * gs_device_root(void);
hmi_instance_t * gs_device_hmi(void);
fieldbus_instance_t * gs_device_fieldbus(void);
void gs_device_manager_bind(void);
void gs_device_manager_init(gs_device_t *dev);

#endif


