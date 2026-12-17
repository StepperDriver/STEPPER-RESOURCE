#ifndef _ETHERCAT_USER_H_
#define _ETHERCAT_USER_H_

#include "fieldbus_com.h"
#include "cia402_pds_hsm.h"
#include "ecat_cmd_est.h"

DRIVER_HEADER

/*-----------------------------------------------------------------------------
 * EtherCAT 私有运行态
 *
 * 【硬约束】comm_ctl 必须是第一个成员。
 * fieldbus 公共层通过 &g_ecat_instance.ctl.comm_ctl 拿到 fieldbus_ctl_t *，
 * 在此结构前面插入任何成员都会破坏这条链路。
 *---------------------------------------------------------------------------*/
typedef struct st_ecat_ctl
{
    fieldbus_ctl_t comm_ctl;    /* 必须放在第一个，勿动 */

    uint16_t al_status_code;    /* EtherCAT 原始 AL Status Code */
    uint16_t al_state;          /* INIT / PREOP / SAFEOP / OP */

    ecat_cmd_est_t cmd_est[ECAT_AXIS_NUM];  /* CSP 指令预估运行态（原 Cortex m_ecatctl） */
} ecat_ctl_t;

typedef struct st_ecat_cfg
{
    uint16_t reserved;
} ecat_cfg_t;

typedef ecat_ctl_t* pecat_ctl;
typedef ecat_cfg_t* pecat_cfg;

typedef struct st_cia402_hsm
{
    ecat_pds_t  ecat_pds;
    ecat_mode_t ecat_mode;
} cia402_hsm_t;

struct st_ecat_instance;

/* EtherCAT 内部接口，仅供 ecat 实现层自己使用，上层不得直接调用 */
typedef struct st_ecat_api
{
    int16_t (*init)(struct st_ecat_instance *p_ctrl);
} ecat_api_t;

typedef struct st_ecat_instance
{
    cia402_hsm_t     cia402_hsm[ECAT_AXIS_NUM];

    ecat_ctl_t       ctl;
    ecat_cfg_t       cfg;
    ecat_api_t const *p_api;
} ecat_instance_t;

typedef ecat_instance_t* pecat_instance_t;

extern ecat_instance_t g_ecat_instance;

/*-----------------------------------------------------------------------------
 * EtherCAT 对外暴露的"通用现场总线接口"
 * gs_device_manager_bind() 里把它挂到 fieldbus_instance_t.p_api 上。
 * 注意：不再需要把 ecat_api_t * 强转成 fieldbus_api_t *。
 *---------------------------------------------------------------------------*/
extern const fieldbus_api_t g_ecat_fieldbus_api;

int16_t ec_cia402_apl_init(pecat_instance_t p_ctrl);
int16_t EcatSevMachine(void);

/* Simple per-axis instance pool (optional convenience helper). */
ecat_pds_t *ecat_hsm_get_instance(uint16_t axis);

/* 供 SSC 生成代码调用：把 EtherCAT 私有状态同步进公共层 */
void ecat_report_al_state(uint16_t al_state, uint16_t al_status_code);

DRIVER_FOOTER

#endif
