#include "ethercat_user.h"
#include "cia402_adapter.h"
#include "cia402_mode_integration.h"

#include "probe_reg_touch_probe.h"
#include "shm_io.h"

#include "ecatslv.h"          /* ALSTATUSCODE_xxx / STATE_xxx */
#include "cia402Interface.h"  /* MainLoop() */
#include "ecat_cmd_est.h"

/*===========================================================================*/
/* EtherCAT 内部 api（保持原样，仅供本文件内部使用）                          */
/*===========================================================================*/
static const ecat_api_t g_ecat_api =
{
    .init = ec_cia402_apl_init,
};

ecat_instance_t g_ecat_instance = { .p_api = &g_ecat_api };

/*===========================================================================*/
/* 统一故障码 -> EtherCAT AL Status Code 映射                                 */
/*                                                                            */
/* 这张表只属于 EtherCAT 实现层，绝不允许上移到 fieldbus 公共层。             */
/* 换 CANopen 时，对应的是一张 统一码 -> EMCY Code 的表，放在 canopen 层。    */
/*===========================================================================*/
static const uint16_t s_fb_err_to_al[FB_ERR_MAX] =
{
    [FB_ERR_NONE]              = 0x0000u,
    [FB_ERR_PDO_MAP_NOT_READY] = ALSTATUSCODE_INVALIDINPUTMAPPING,
    [FB_ERR_SYNC_LOST]         = ALSTATUSCODE_SYNCERROR,
    [FB_ERR_WATCHDOG]          = ALSTATUSCODE_SMWATCHDOG,
    [FB_ERR_STATE_DOWNGRADE]   = ALSTATUSCODE_INVALIDALCONTROL,
    [FB_ERR_LINK_LOST]         = ALSTATUSCODE_NOVALIDINPUTSANDOUTPUTS,
    [FB_ERR_CFG_INVALID]       = ALSTATUSCODE_INVALIDSMCFG,
};

/*===========================================================================*/
/* fieldbus_api_t 适配层                                                      */
/*                                                                            */
/* 每个函数只做一件事：把通用调用翻译成现有的 EtherCAT 实现，                 */
/* 原有 ec_cia402_apl_init / EcatSevMachine 的内容一行都不用改。              */
/*===========================================================================*/
static int16_t ecat_fb_init(fieldbus_instance_t *p_inst)
{
    return ec_cia402_apl_init((pecat_instance_t)p_inst->p_impl);
}

static int16_t ecat_fb_poll(fieldbus_instance_t *p_inst)
{
    (void)p_inst;

    /* SSC åè®®æ ä¸»å¾ªç¯ï¼é®ç®± / ESM / FoE ç­éå®æ¶ä»»å¡ */
    MainLoop();

    /* åºç¨å±å¨ææå¡ï¼CiA402 ç¶ææº / æ¢é / ä½ç½®æ¯è¾ */
    return EcatSevMachine();
}

static void ecat_fb_err_notify(fieldbus_instance_t *p_inst,
                               uint16_t code, uint16_t raw)
{
    ecat_instance_t *p_ecat = (ecat_instance_t *)p_inst->p_impl;

    if (p_ecat == NULL)
    {
        return;
    }

    /* 调用方没给原始码时，由本层按映射表补齐 */
    if ((raw == 0u) && (code < (uint16_t)FB_ERR_MAX))
    {
        raw = s_fb_err_to_al[code];
    }

    p_ecat->ctl.al_status_code      = raw;
    p_ecat->ctl.comm_ctl.err_raw    = raw;

    /* 总线故障后历史样本不可信，清掉重新采样（原 Cortex EcatAlarmHandler 清 posFlag） */
    if (code != (uint16_t)FB_ERR_NONE)
    {
        ecat_cmd_est_reset();
    }

    /* TODO: 在这里补 EtherCAT 私有上报动作，例如：
     *   - 写 0x603F Error code
     *   - 置 Statusword 的 Fault 位
     *   - 触发 AL 状态迁移 / 更新 AL Status Code 寄存器
     * 这些动作换成 CANopen 就变成发 EMCY，换成 Modbus 就变成写状态寄存器，
     * 所以它们必须留在各自的实现层里。 */
}

const fieldbus_api_t g_ecat_fieldbus_api =
{
    .init       = ecat_fb_init,
    .start      = NULL,
    .stop       = NULL,
    .poll       = ecat_fb_poll,
    .err_notify = ecat_fb_err_notify,
    .read_obj   = NULL,     /* 需要时接 SDO 读 */
    .write_obj  = NULL,     /* 需要时接 SDO 写 */
};

/*===========================================================================*/
/* 供 SSC 生成代码调用：把 EtherCAT 私有状态同步进公共层                      */
/*===========================================================================*/
void ecat_report_al_state(uint16_t al_state, uint16_t al_status_code)
{
    g_ecat_instance.ctl.al_state       = al_state;
    g_ecat_instance.ctl.al_status_code = al_status_code;

    if ((al_state & STATE_MASK) == STATE_OP)
    {
        fieldbus_set_link_state((uint16_t)FB_LINK_RUNNING);
    }
    else if ((al_state & STATE_MASK) == STATE_INIT)
    {
        fieldbus_set_link_state((uint16_t)FB_LINK_DOWN);
    }
    else
    {
        fieldbus_set_link_state((uint16_t)FB_LINK_UP);
    }
}

/*===========================================================================*/
/* 以下为原有实现，未作功能改动                                               */
/*===========================================================================*/
int16_t ec_cia402_apl_init(pecat_instance_t p_ctrl)
{
    u_ecat_ext_info ecat_ext = {0};

    ecat_cmd_est_init();

    for (int16_t i = 0; i < ECAT_AXIS_NUM; i++)
    {
        ecat_hsm_get_instance(i);

        Cia402PdsInit(i);

        shm_read_u32(i, SHM_F_ECAT_EXT_CFG, &ecat_ext.all);

        p_ctrl->ctl.comm_ctl.all_save_flash_flag = ecat_ext.bit.save_flash;
    }

    return (int16_t)DRIVER_SUCCESS;
}

/* simple static pool */
ecat_pds_t *ecat_hsm_get_instance(uint16_t axis)
{
    uint16_t idx = axis;

    if (idx >= (uint16_t)CIA402_PDS_MAX_INSTANCES)
    {
        idx = 0u;
    }

    if (g_ecat_instance.cia402_hsm[axis].ecat_pds.s_inited == 0u)
    {
        Cia402PdsHsm_ctor(&g_ecat_instance.cia402_hsm[axis].ecat_pds);
        Cia402PdsHsm_init(&g_ecat_instance.cia402_hsm[axis].ecat_pds);
        g_ecat_instance.cia402_hsm[axis].ecat_pds.s_inited = 1;
    }

    return &g_ecat_instance.cia402_hsm[axis].ecat_pds;
}

int16_t EcatSevMachine(void)
{
    for (int16_t i = 0; i < ECAT_AXIS_NUM; i++)
    {
        ecat_cia402_main_loop_full(i);
    }

    Probe_Service_PollAll();

    PosCmp_Service_PollAll();

    return (int16_t)DRIVER_SUCCESS;
}
