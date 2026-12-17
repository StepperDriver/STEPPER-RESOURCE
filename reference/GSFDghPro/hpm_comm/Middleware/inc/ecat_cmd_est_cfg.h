/*
 * ecat_cmd_est_cfg.h
 *
 * 指令预估模块的工程映射层。算法文件 ecat_cmd_est.c 只通过这里的宏访问
 * PDO 对象 / 共享内存 / 中断开关，换平台或换数据来源只改本文件。
 */
#ifndef ECAT_CMD_EST_CFG_H
#define ECAT_CMD_EST_CFG_H

#include "d_shm_struct.h"      /* ECAT_AXIS_NUM, u_ecat_ext_info */
#include "d_shm_api.h"         /* pGS_SHMDATA */
#include "shm_io.h"            /* shm_read_u16 */
#include "cia402_port.h"       /* cia402_port_update_tx_cmd */
#include "cia402_port_cfg.h"   /* CIA402_PORT_GET_TAR_POS / MODEOPER */

/*=========================== 基本参数 ===========================*/

#define ECAT_CMD_EST_AXIS_NUM               ECAT_AXIS_NUM

/* 只在 CSP 模式补偿（与 Cortex 一致） */
#define ECAT_CMD_EST_CSP_MODE               8

/* 速度阈值默认值（单位与 ECAT_CMD_EST_GET_VEL_ACT 一致）。
 * Cortex 用的是 v_HomeNorFactor / 50（约 2% 额定），
 * HPM 通讯核目前拿不到这个参数，请主核通过共享内存下发后改 ECAT_CMD_EST_GET_VEL_SWITCH_CFG。 */
#define ECAT_CMD_EST_VEL_SWITCH_DEFAULT     4000

/*=========================== 数据映射 ===========================*/

/* 0x607A 目标位置（APPL_OutputMapping 写入的本地对象） */
#define ECAT_CMD_EST_GET_TAR_POS(axis)          ((int32_t)CIA402_PORT_GET_TAR_POS(axis))
#define ECAT_CMD_EST_SET_TAR_POS(axis, v)       do { CIA402_PORT_GET_TAR_POS(axis) = (v); } while (0)

/* 0x6060 运行模式（与 Cortex 相同，取主站指令模式） */
#define ECAT_CMD_EST_GET_MODE(axis)             ((int8_t)CIA402_PORT_GET_MODEOPER(axis))

/* 实际速度：直接取主核写入共享内存的最新值，比 LocalAxes 里的镜像少一拍 */
#define ECAT_CMD_EST_GET_VEL_ACT(axis)          CIA402_PORT_GET_ACT_VEL(axis)

/* 补偿后把目标位置推到共享内存 csp_cmd（与 APPL_OutputMapping 末尾的动作一致） */
#define ECAT_CMD_EST_PUSH_CMD(axis)             cia402_port_update_tx_cmd(axis)

/* 使能配置：主核通过 cfg_region.ecat_ext.cmd_esi 下发（非中断上下文读取） */
static inline uint8_t ecat_cmd_est_cfg_get_enable(uint16_t axis)
{
    u_ecat_ext_info ext;
    ext.all = 0u;
    if (shm_read_u32(axis, SHM_F_ECAT_EXT_CFG, &ext.all) != 0)
    {
        return 0u;
    }
    return (uint8_t)ext.bit.cmd_esi;
}
#define ECAT_CMD_EST_GET_ENABLE_CFG(axis)       ecat_cmd_est_cfg_get_enable(axis)

/* 速度阈值来源，主核提供参数后在这里替换 */
#define ECAT_CMD_EST_GET_VEL_SWITCH_CFG(axis)   ((int32_t)ECAT_CMD_EST_VEL_SWITCH_DEFAULT)

/*=========================== 临界区 ===========================*/
/* HPM 上 PDI(优先级4) 高于 Sync0(优先级3)，若开启了中断嵌套，
 * PDI 可以打断 Sync0 里的补偿过程，这里用关全局中断保护，耗时仅几十条指令。 */
#define ECAT_CMD_EST_CRIT_DECL                  uint32_t est_irq_state
#define ECAT_CMD_EST_ENTER_CRITICAL()           do { est_irq_state = disable_global_irq(CSR_MSTATUS_MIE_MASK); } while (0)
#define ECAT_CMD_EST_EXIT_CRITICAL()            do { enable_global_irq(est_irq_state & CSR_MSTATUS_MIE_MASK); } while (0)

/*=========================== 观测（可选） ===========================*/
/* 需要看波形时打开，例如：
 * #define ECAT_CMD_EST_OBSERVE(axis, p) \
 *     do { pGS_SHMDATA->region[axis].wd_region.obe_fieldbus_var5 = (p)->vel_esi; } while (0)
 * 注意 obe_fieldbus_var1~5 目前被 cia402_port_set_cia_state_mirror() 占用，打开前先确认。 */
#define ECAT_CMD_EST_OBSERVE(axis, p)           do { (void)(axis); (void)(p); } while (0)

#endif /* ECAT_CMD_EST_CFG_H */
