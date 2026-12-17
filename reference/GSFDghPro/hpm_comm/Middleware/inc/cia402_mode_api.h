/**********************************************************************************
 * 文件名: cia402_mode_api.h
 * 描述: CiA402 模式切换 API 接口 - 正式生产代码
 * 作者: Auto AI Assistant
 * 日期: 2026-02-14
 **********************************************************************************/

#ifndef CIA402_MODE_API_H
#define CIA402_MODE_API_H

#include "d_bsp_api.h"
#include "cia402_mode_policy.h"

DRIVER_HEADER

#define		RESV_ECAT_MODE							0
#define		PROFILE_POS_ECAT_MODE					1
#define		VELOCITY_ECAT_MODE						2
#define		PROFILE_VELOCITY_ECAT_MODE				3
#define		PROFILE_TORQUE_ECAT_MODE				4
#define		HOMING_ECAT_MODE						6
#define		INTERP_POS_ECAT_MODE					7
#define		CYC_SYN_POS_ECAT_MODE					8
#define		CYC_SYN_VEL_ECAT_MODE					9
#define		CYC_SYN_TQR_ECAT_MODE					10

#define         CUSTOM_PATTERN_QUICNSTOP                                -127
#define         CUSTOM_PATTERN_IDLE                                0
#define         CUSTOM_PATTERN_NONE                                -1


#ifndef CIA402_MODE_REQ_NONE
#define CIA402_MODE_REQ_NONE 0u
#endif

#ifndef CIA402_MODE_REQ_SAFE
#define CIA402_MODE_REQ_SAFE -1u
#endif

//新模式请求
#ifndef NEW_IDLE_INS_MODE
#define NEW_IDLE_INS_MODE 0u
#endif
#ifndef NEW_QUIK_STOP_INS_MODE
#define NEW_QUIK_STOP_INS_MODE 11u
#endif
#ifndef NEW_PROF_POS_INS_MODE
#define NEW_PROF_POS_INS_MODE 10u
#endif
#ifndef NEW_PROF_VEL_INS_MODE
#define NEW_PROF_VEL_INS_MODE 7u
#endif
#ifndef NEW_PROF_TQR_INS_MODE
#define NEW_PROF_TQR_INS_MODE 12u
#endif
#ifndef NEW_HOME_INS_MODE
#define NEW_HOME_INS_MODE 16u
#endif
   
#ifndef NEW_SYN_POS_INS_MODE
#define NEW_SYN_POS_INS_MODE 10u
#endif
#ifndef NEW_SYN_VEL_INS_MODE
#define NEW_SYN_VEL_INS_MODE 8u
#endif
#ifndef NEW_SYN_TQR_INS_MODE
#define NEW_SYN_TQR_INS_MODE 12u
#endif

#ifndef NEW_FIX_POS_INS_MODE
#define NEW_FIX_POS_INS_MODE		9
#endif

#define HALT_DELAY_LIMIT      			100000  //1000个周期

// position & velocity(POSCLD) control task mode define
typedef	enum
{
	STOP_VCTL_SERVO			=	0,													// stop in velocity mode 
	OPEN_VCTL_SERVO			=	1,													// open loop velocity control mode (no position control loop)
	CLOSED_VCTL_SERVO		=	2,													// closed loop velocity control mode (with position control in outside controller)
	FIX_PCTL_SERVO			=	3,													// fixed position control mode
	TRA_PCTL_SERVO			=	4,													// track position control mode
	TQR_DISCHG_SERVO		=	5,													// torque discharge control mode
    HOME_VCTL_SERVO         =   6,                                                  // home velocity control mode
    PAUSE_PCTL_SERVO        =   7,                                                  // pause position control mode
    PRES_FCTL_SERVO         =   8,                                                  // pressure closed loop control mode
    REV_SERVO_MODE			=	0x8000
}tSeqServoMode;


// position command input source select
typedef	enum
{
    EMBED_APP_PCMD			=	0,													// position command come from app in PC
    DSP_MAKER_PCMD			=	1,													// position command come from position command maker in DSP
	LINK_NET_PCMD			=	2,													// position command come from bus network
    PULSE_DIR_PCMD			=	3,													// position command come from pulse direction
    PT_INTERP_PCMD          =   4,                                                  // position command come from pt generator
    IO_POINT_SET_PCMD       =   5,                                                  // position command come from io point position set
    IO_TASK_SET_PCMD        =   6,                                                  // position command come from io task position command
    PC_POINT_SET_PCMD       =   7,                                                  // position command come from PC & CTRL by net
    NET_SYNC_INTERP_PCMD    =   8,                                                  // position command come from sync interpolation mode
    PROF_POS_NET_SET_PCMD   =   9,                                                  // position command come from ethercat net interface
    EXCI_SIG_PCMD           =   10,                                                 // position command come from exitation signal source module
	REV_PCMD_SEL			=	0x8000
}tSeqPcmdSel;

// instruction work mode define use for general controller instruction input
#define 			 IDLE_INS_MODE			0										// idle work mode in control word instruction
#define				HOME_INS_MODE			1										// homing work mode in control word instruction
#define				INTEP_POS_INS_MODE		2										// interpolated position work mode in control word instruction
#define				PROF_VEL_INS_MODE		3										// Profile velocity work mode in control word instruction
#define				PROF_TQR_INS_MODE		4										// Profile torque work mode in control word instruction
#define				SYN_POS_INS_MODE		5										// Cyclic synchronous position work mode in control instruction															
#define				SYN_VEL_INS_MODE		6										// Cyclic synchronous velocity work mode in control instruction
#define				SYN_TQR_INS_MODE		7										// Cyclic synchronous torque work mode in control instruction
#define				QUIK_STOP_INS_MODE		8		
/**********************************************************************************
 * 基础模式切换接口
 **********************************************************************************/

/**
 * @brief 执行模式切换(带基础条件检查)
 * @param axis 轴号
 * @param from_mode 源模式
 * @param to_mode 目标模式
 * @return 0=成功, -1=轴号无效, -2=获取状态失败, -3=不满足切换条件
 */
int8_t Cia402Mode_switch_with_check(uint16_t axis, int8_t from_mode, int8_t to_mode);

/**
 * @brief 切换到指定模式(自动检测当前模式)
 * @param axis 轴号
 * @param target_mode 目标模式
 * @return 0=成功, 其他=错误码
 */
int8_t Cia402Mode_switch_to(uint16_t axis, int8_t target_mode);

/**********************************************************************************
 * 常用模式切换快捷函数
 **********************************************************************************/

/**
 * @brief 从回零模式切换到CSP模式
 * @param axis 轴号
 * @return 0=成功, 其他=错误码
 */
int8_t Cia402Mode_homing_to_csp(uint16_t axis);

/**
 * @brief 切换到CSP模式
 * @param axis 轴号
 * @return 0=成功, 其他=错误码
 */
int8_t Cia402Mode_switch_to_csp(uint16_t axis);

/**
 * @brief 切换到CSV模式
 * @param axis 轴号
 * @return 0=成功, 其他=错误码
 */
int8_t Cia402Mode_switch_to_csv(uint16_t axis);

/**
 * @brief 切换到Profile Position模式
 * @param axis 轴号
 * @return 0=成功, 其他=错误码
 */
int8_t Cia402Mode_switch_to_profile_position(uint16_t axis);

/**
 * @brief 切换到Profile Velocity模式
 * @param axis 轴号
 * @return 0=成功, 其他=错误码
 */
int8_t Cia402Mode_switch_to_profile_velocity(uint16_t axis);

/**
 * @brief 切换到Homing模式
 * @param axis 轴号
 * @return 0=成功, 其他=错误码
 */
int8_t Cia402Mode_switch_to_homing(uint16_t axis);

/**********************************************************************************
 * 多轴操作接口
 **********************************************************************************/

/**
 * @brief 所有轴切换到指定模式
 * @param target_mode 目标模式
 * @return 成功切换的轴数量
 */
uint16_t Cia402Mode_multi_axis_switch(int8_t target_mode);

/**
 * @brief 所有轴切换到CSP模式
 * @return 成功切换的轴数量
 */
uint16_t Cia402Mode_all_to_csp(void);

/**********************************************************************************
 * EtherCAT模式值接口
 **********************************************************************************/

/**
 * @brief 处理EtherCAT主站请求的模式切换
 * @param axis 轴号
 * @return 0=成功, -1=模式相同无需切换, 其他=错误码
 */
int8_t Cia402Mode_handle_ecat_request(uint16_t axis);

/**
 * @brief 设置EtherCAT模式值并执行切换
 * @param axis 轴号
 * @param ecat_mode EtherCAT模式值(0x6060)
 * @return 0=成功, 其他=错误码
 */
int8_t Cia402Mode_set_ecat_mode(uint16_t axis, uint8_t ecat_mode);

/**********************************************************************************
 * 条件查询接口
 **********************************************************************************/

/**
 * @brief 检查轴是否可以执行模式切换
 * @param axis 轴号
 * @return 1=可以切换, 0=不可以切换
 */
uint8_t Cia402Mode_can_switch(uint16_t axis);

/**
 * @brief 获取当前模式
 * @param axis 轴号
 * @return 当前模式,失败返回CIA402_MOO_NONE
 */
int8_t Cia402Mode_get_current(uint16_t axis);

/**
 * @brief 获取当前EtherCAT模式值
 * @param axis 轴号
 * @return 当前EtherCAT模式值,失败返回RESV_ECAT_MODE
 */
uint8_t Cia402Mode_get_ecat_current(uint16_t axis);


void Cia402Mode_clear_home_flag(Cia402ExtParams* c);

DRIVER_FOOTER

#endif /* CIA402_MODE_API_H */
