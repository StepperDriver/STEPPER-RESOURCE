#ifndef _PH_RES_H_
#define _PH_RES_H_

#include "d_bsp_api.h"
#include "panel_op.h"
#include "ethercat_user.h"
#include "gs_device_manager.h"

DRIVER_HEADER


  volatile typedef struct {
    int16_t n_axis;//FPGA
    volatile uint16_t *psev_ctl_word;
    volatile uint16_t *psev_sts_word;
    volatile uint16_t *pfpga_cmd_cfg;
    volatile int32_t  *pfpga_pos_ref;
    volatile int32_t  *pfpga_vel_ref;
    volatile int32_t  *pfpga_tor_ref;
    volatile uint16_t  *pfpga_enc_inc[DEVICE_ENC_NUM];
    volatile uint16_t  *pfpga_enc_single[DEVICE_ENC_NUM];
    volatile uint16_t  *pfpga_enc_multi[DEVICE_ENC_NUM];
    volatile uint16_t  *pfpga_input_io;
    volatile uint16_t  *pfpga_input_rev;
    
} AxisFpgaMap;

extern AxisFpgaMap g_axis_fpga_map[DEVICE_AXIS_NUM];

void dr_init();

mutexHandle getSdoMutex();

ecat_instance_t* ph_get_ecat_ctl();

uint16_t ph_get_fieldbus_write_flash_flag(int16_t n_axis);


DRIVER_FOOTER






#endif
