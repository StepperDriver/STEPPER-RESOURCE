#ifndef _PH_RES_H_
#define _PH_RES_H_

#include "d_bsp_api.h"
#include "panel_op.h"
#include "fieldbus_com.h"
#include "ethercat_user.h"
#include "gs_device_manager.h"

DRIVER_HEADER

/*-----------------------------------------------------------------------------
 * 过渡期兼容层
 *
 * 原来的 en_usr_ecat_err_code 枚举和 setEcatBusCode / getEcatBusCode 函数
 * 已被统一的 fieldbus_xxx() 接口取代。
 * 下面的宏让 SSC 生成代码（ecatslv.c）一行不改就能编过，
 * 等调用点全部替换完毕后删掉整个兼容层。
 *---------------------------------------------------------------------------*/
#define ERR_PDO_INN_MAP_NO_READY   FB_ERR_PDO_MAP_NOT_READY
#define ERR_PDO_DC_NOSYNC          FB_ERR_SYNC_LOST
#define ERR_WATCHDOG_SM            FB_ERR_WATCHDOG
#define ERR_OP_TO_OTHER            FB_ERR_STATE_DOWNGRADE

#define setEcatBusCode(p, c)   do { (void)(p); fieldbus_set_err((uint16_t)(c), 0u); } while (0)
#define getEcatBusCode(p)      ((void)(p), fieldbus_get_err())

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

/* æ³¨æï¼ä»ä¾ EtherCAT å®ç°å±åé¨ä½¿ç¨ï¼æ°ä»£ç ä¸å¾èµ° fieldbus_xxx() */
ecat_instance_t* ph_get_ecat_ctl(void);

uint16_t ph_get_fieldbus_write_flash_flag(int16_t n_axis);



DRIVER_FOOTER






#endif
