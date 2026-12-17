/**********************************************************************************
 * 文件名: cia402_mode_api.c
 * 描述: CiA402 模式切换 API 实现层 - 正式生产代码
 * 作者: Auto AI Assistant
 * 日期: 2026-02-14
 * 
 * 功能说明:
 * - 提供生产环境可用的模式切换高级接口
 * - 封装常用的模式切换场景
 * - 支持EtherCAT模式值与CiA402模式的自动转换
 * - 提供条件检查和错误处理
 **********************************************************************************/
#include "cia402_mode_api.h"
#include "cia402_adapter.h"
#include "cia402_mode_policy.h"
#include "cia402_port.h"
#include "cia402_pds_hsm.h"
#include "ethercat_user.h"

/**********************************************************************************
 * 内部辅助函数 - 获取PDS实例
 **********************************************************************************/

/**
 * @brief 获取指定轴的PDS HSM实例
 * @param axis 轴号
 * @return PDS实例指针,失败返回NULL
 */
static ecat_pds_t* get_pds_instance(uint16_t axis)
{
    extern ecat_pds_t* ecat_hsm_get_instance(uint16_t axis);
    
    if (axis >= CIA402_PDS_MAX_INSTANCES) {
        return (ecat_pds_t*)0;
    }
    
    return ecat_hsm_get_instance(axis);
}

/**********************************************************************************
 * 内部辅助函数 - 模式映射转换
 **********************************************************************************/

/**
 * @brief 将EtherCAT模式值(0x6060)转换为CiA402内部模式枚举
 * @param ecat_mode EtherCAT模式值
 * @return 对应的CiA402模式枚举,无效时返回CIA402_MOO_NONE
 */
/**
 * @brief 将EtherCAT模式值(0x6060)转换为CiA402内部模式枚举
 * @param ecat_mode EtherCAT模式值
 * @return 对应的CiA402模式枚举,无效时返回CIA402_MOO_NONE
 */
static int8_t ecat_mode_to_cia402_mode(uint8_t ecat_mode)
{
    switch (ecat_mode) {
        case RESV_ECAT_MODE:              return CIA402_MOO_NONE;
        case PROFILE_POS_ECAT_MODE:        return CIA402_MOO_PROFILE_POSITION;
        //case VELOCITY_ECAT_MODE:           return CIA402_MOO_VELOCITY;
        case PROFILE_VELOCITY_ECAT_MODE:   return CIA402_MOO_PROFILE_VELOCITY;
        case PROFILE_TORQUE_ECAT_MODE:     return CIA402_MOO_PROFILE_TORQUE;
        case HOMING_ECAT_MODE:             return CIA402_MOO_HOMING;
        case INTERP_POS_ECAT_MODE:         return CIA402_MOO_INTERP_POSITION;
        case CYC_SYN_POS_ECAT_MODE:        return CIA402_MOO_CSP;
        case CYC_SYN_VEL_ECAT_MODE:        return CIA402_MOO_CSV;
        case CYC_SYN_TQR_ECAT_MODE:        return CIA402_MOO_CST;
        default:                           return CIA402_MOO_NONE;
    }
}

/**
 * @brief 将CiA402模式枚举转换为EtherCAT模式值(0x6060)
 * @param cia402_mode CiA402模式枚举
 * @return 对应的EtherCAT模式值
 */
static uint8_t cia402_mode_to_ecat_mode(int8_t cia402_mode)
{
    switch (cia402_mode) {
        case CIA402_MOO_NONE:              return RESV_ECAT_MODE;
        case CIA402_MOO_PROFILE_POSITION:  return PROFILE_POS_ECAT_MODE;
        //case CIA402_MOO_VELOCITY:          return VELOCITY_ECAT_MODE;
        case CIA402_MOO_PROFILE_VELOCITY:  return PROFILE_VELOCITY_ECAT_MODE;
        case CIA402_MOO_PROFILE_TORQUE:    return PROFILE_TORQUE_ECAT_MODE;
        case CIA402_MOO_HOMING:            return HOMING_ECAT_MODE;
        case CIA402_MOO_INTERP_POSITION:  return INTERP_POS_ECAT_MODE;
        case CIA402_MOO_CSP:               return CYC_SYN_POS_ECAT_MODE;
        case CIA402_MOO_CSV:               return CYC_SYN_VEL_ECAT_MODE;
        case CIA402_MOO_CST:               return CYC_SYN_TQR_ECAT_MODE;
        default:                           return RESV_ECAT_MODE;
    }
}

/**********************************************************************************
 * 基础模式切换接口
 **********************************************************************************/

/**
 * @brief 获取当前稳定的模式命令
 * @param axis 轴号
 * @return 当前模式,失败返回CIA402_MOO_NONE
 */
static int8_t get_current_stable_mode(uint16_t axis)
{
    ecat_pds_t* p_pds = get_pds_instance(axis);
    if (p_pds == NULL) {
        return CIA402_MOO_NONE;
    }
    
    return p_pds->stable_mode_cmd;
}

/**
 * @brief 执行模式切换(带基础条件检查)
 * @param axis 轴号
 * @param from_mode 源模式
 * @param to_mode 目标模式
 * @return 0=成功, -1=轴号无效, -2=获取状态失败, -3=不满足切换条件
 */
int8_t Cia402Mode_switch_with_check(uint16_t axis, int8_t from_mode, int8_t to_mode)
{
    (void)from_mode;
    if (axis >= CIA402_PDS_MAX_INSTANCES) {
        return -1;
    }
    if (to_mode == CIA402_MOO_NONE) {
        return -4;
    }

    /* Scheme-B (single-step): do NOT force transition mid-cycle.
     * Instead, publish a one-shot override of 0x6060; the adapter will
     * consume it on the next Cia402PdsAdapter_step() and run
     * cia402_mode_transition() + cia402_mode_cycle() exactly once per cycle.
     */
    cia402_port_set_mode_override(axis, to_mode);
    return 0;
}


/**
 * @brief 切换到指定模式(自动检测当前模式)
 * @param axis 轴号
 * @param target_mode 目标模式
 * @return 0=成功, 其他=错误码
 */
int8_t Cia402Mode_switch_to(uint16_t axis, int8_t target_mode)
{
    if (axis >= CIA402_PDS_MAX_INSTANCES) {
        return -1;
    }
    if (target_mode == CIA402_MOO_NONE) {
        return -4;
    }
    cia402_port_set_mode_override(axis, target_mode);
    return 0;
}


/**********************************************************************************
 * 常用模式切换快捷函数
 **********************************************************************************/

/**
 * @brief 从回零模式切换到CSP模式
 * @param axis 轴号
 * @return 0=成功, 其他=错误码
 */
int8_t Cia402Mode_homing_to_csp(uint16_t axis)
{
    return Cia402Mode_switch_with_check(axis, CIA402_MOO_HOMING, CIA402_MOO_CSP);
}

/**
 * @brief 切换到CSP模式
 * @param axis 轴号
 * @return 0=成功, 其他=错误码
 */
int8_t Cia402Mode_switch_to_csp(uint16_t axis)
{
    return Cia402Mode_switch_to(axis, CIA402_MOO_CSP);
}

/**
 * @brief 切换到CSV模式
 * @param axis 轴号
 * @return 0=成功, 其他=错误码
 */
int8_t Cia402Mode_switch_to_csv(uint16_t axis)
{
    return Cia402Mode_switch_to(axis, CIA402_MOO_CSV);
}

/**
 * @brief 切换到Profile Position模式
 * @param axis 轴号
 * @return 0=成功, 其他=错误码
 */
int8_t Cia402Mode_switch_to_profile_position(uint16_t axis)
{
    return Cia402Mode_switch_to(axis, CIA402_MOO_PROFILE_POSITION);
}

/**
 * @brief 切换到Profile Velocity模式
 * @param axis 轴号
 * @return 0=成功, 其他=错误码
 */
int8_t Cia402Mode_switch_to_profile_velocity(uint16_t axis)
{
    return Cia402Mode_switch_to(axis, CIA402_MOO_PROFILE_VELOCITY);
}

/**
 * @brief 切换到Homing模式
 * @param axis 轴号
 * @return 0=成功, 其他=错误码
 */
int8_t Cia402Mode_switch_to_homing(uint16_t axis)
{
    return Cia402Mode_switch_to(axis, CIA402_MOO_HOMING);
}

/**********************************************************************************
 * 多轴操作接口
 **********************************************************************************/

/**
 * @brief 所有轴切换到指定模式
 * @param target_mode 目标模式
 * @return 成功切换的轴数量
 */
uint16_t Cia402Mode_multi_axis_switch(int8_t target_mode)
{
    uint16_t success_count = 0;
    uint16_t axis;
    
    for (axis = 0; axis < CIA402_PDS_MAX_INSTANCES; axis++) {
        int8_t current_mode = get_current_stable_mode(axis);
        if (current_mode != CIA402_MOO_NONE && current_mode != target_mode) {
            if (Cia402Mode_switch_to(axis, target_mode) == 0) {
                success_count++;
            }
        }
    }
    
    return success_count;
}

/**
 * @brief 所有轴切换到CSP模式
 * @return 成功切换的轴数量
 */
uint16_t Cia402Mode_all_to_csp(void)
{
    return Cia402Mode_multi_axis_switch(CIA402_MOO_CSP);
}

/**********************************************************************************
 * EtherCAT模式值接口
 **********************************************************************************/

/**
 * @brief 处理EtherCAT主站请求的模式切换
 * @param axis 轴号
 * @return 0=成功, -1=模式相同无需切换, 其他=错误码
 */
int8_t Cia402Mode_handle_ecat_request(uint16_t axis)
{
    (void)axis;
    /* Scheme-B (single-step): adapter consumes 0x6060 directly each cycle.
     * Keep this API for compatibility; no action required.
     */
    return 0;
}


/**
 * @brief 设置EtherCAT模式值并执行切换
 * @param axis 轴号
 * @param ecat_mode EtherCAT模式值(0x6060)
 * @return 0=成功, 其他=错误码
 */
int8_t Cia402Mode_set_ecat_mode(uint16_t axis, uint8_t ecat_mode)
{
    int8_t target_mode = ecat_mode_to_cia402_mode(ecat_mode);
    if (target_mode == CIA402_MOO_NONE) {
        return -4;  // 无效的模式值
    }
    
    return Cia402Mode_switch_to(axis, target_mode);
}

/**********************************************************************************
 * 条件查询接口
 **********************************************************************************/

/**
 * @brief 检查轴是否可以执行模式切换
 * @param axis 轴号
 * @return 1=可以切换, 0=不可以切换
 */
uint8_t Cia402Mode_can_switch(uint16_t axis)
{
    if (axis >= CIA402_PDS_MAX_INSTANCES) {
        return 0;
    }
    
    tDrvInsStsW drv_sts={0};
    drv_sts.all = sev_port_get_drv_sts(axis);
    
    /* 条件: 已上伺服(SOS=1)且无故障(FALT=0) */
    return (drv_sts.bit.SOS && !drv_sts.bit.FALT) ? 1 : 0;
}

/**
 * @brief 获取当前模式
 * @param axis 轴号
 * @return 当前模式,失败返回CIA402_MOO_NONE
 */
int8_t Cia402Mode_get_current(uint16_t axis)
{
    return get_current_stable_mode(axis);
}

/**
 * @brief 获取当前EtherCAT模式值
 * @param axis 轴号
 * @return 当前EtherCAT模式值,失败返回RESV_ECAT_MODE
 */
uint8_t Cia402Mode_get_ecat_current(uint16_t axis)
{
    int8_t mode = Cia402Mode_get_current(axis);
    return cia402_mode_to_ecat_mode(mode);
}


void Cia402Mode_clear_home_flag(Cia402ExtParams* c)
{
  c->m.hm.homeFinish=0;
}
