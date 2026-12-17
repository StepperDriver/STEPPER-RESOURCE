/*
 * ecat_cmd_est.h
 *
 * EtherCAT CSP 指令预估 / 丢帧补偿
 * 移植自 Cortex-M3 工程 ecatslv.c: ecatCmdEstiMate() / ecatCmdCompensate()
 *
 * 原理：
 *   - 每收到一帧过程数据（PDI 中断，SM2 事件），用相邻两帧目标位置之差
 *     估计"每通信周期的位置增量" vel_esi。
 *   - Sync0 到来时如果本周期没有收到新帧（主站丢帧 / 帧晚到），
 *     不再用旧的输出缓冲重新映射，而是用 上一目标位置 + vel_esi 外推一个目标位置，
 *     避免伺服侧出现"一拍停顿"造成的速度跌落和冲击。
 *   - 只在实际速度绝对值 > vel_switch 时生效，停机时自动关闭，防止外推导致抖动。
 *
 * 调用关系（全部在 SSC 中断里，不进主循环）：
 *   PDI_Isr  -> PDO_OutputMapping -> ecat_cmd_est_on_frame()
 *   Sync0_Isr-> PDO_InputMapping  -> ecat_cmd_est_try_compensate()
 *                                    返回 0 时照常 APPL_OutputMapping()
 *   APPL_StartOutputHandler (SAFEOP->OP) -> ecat_cmd_est_start()
 *   APPL_StopOutputHandler  (OP->SAFEOP) -> ecat_cmd_est_stop()
 *   ecat_fb_err_notify (总线故障)        -> ecat_cmd_est_reset()
 *
 * 未使能时 ecat_cmd_est_try_compensate() 恒返回 0，行为与移植前完全一致。
 */
#ifndef ECAT_CMD_EST_H
#define ECAT_CMD_EST_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* 使能后 0x10F1:02 Sync Error Counter Limit 改成的值。
 * Cortex 取 128；每丢一帧计数 +3、每正常一帧 -1，
 * 128 约等于容忍连续 42 帧丢失，外推这么久已经不可信，现场可按需调小。 */
#define ECAT_CMD_EST_SYNC_ERR_LIMIT         128u

/* 预估器状态机 */
typedef enum
{
    ECAT_CMD_EST_STAGE_EMPTY = 0,   /* 无历史样本 */
    ECAT_CMD_EST_STAGE_ONE   = 1,   /* 已有 1 个样本 */
    ECAT_CMD_EST_STAGE_RUN   = 2    /* 已有 2 个以上样本，可以预估 */
} ecat_cmd_est_stage_en;

/* 单轴运行态（原 Cortex ecat_ctl_t 中与预估相关的部分，去掉了未使用的字段） */
typedef struct st_ecat_cmd_est
{
    uint8_t  est_enable;        /* 1: 该轴开启预估补偿 */
    uint8_t  stage;         /* ecat_cmd_est_stage_en，原 posFlag */
    uint16_t rsv;

    int32_t  lst_pos;       /* 上一个目标位置样本 */
    int32_t  cur_pos;       /* 当前目标位置样本（补偿后为补偿值） */
    int32_t  vel_esi;       /* 估计的每通信周期位置增量 */
    int32_t  vel_switch;    /* |实际速度| 大于该值才预估/补偿，原 ecatCmdPosCompSwitch */

    uint32_t comp_cnt;      /* 累计补偿次数，调试观测用 */
} ecat_cmd_est_t;

/*---------------------------------------------------------------------------
 * 非中断上下文接口
 *-------------------------------------------------------------------------*/

/* 上电初始化：全部轴关闭、状态清零 */
void    ecat_cmd_est_init(void);

/* SAFEOP->OP：从共享内存加载使能配置并清样本，任意一轴使能返回 1 */
uint8_t ecat_cmd_est_start(void);

/* OP->SAFEOP：关闭并清样本 */
void    ecat_cmd_est_stop(void);

/* 只清样本不改使能（总线报错时调用，对应原 EcatAlarmHandler 清 posFlag） */
void    ecat_cmd_est_reset(void);

/* 观测用 */
const ecat_cmd_est_t *ecat_cmd_est_get(uint16_t axis);

/*---------------------------------------------------------------------------
 * 中断上下文接口
 *-------------------------------------------------------------------------*/

/* PDI 中断中，HW_EscReadIsr() 读完输出过程数据之后调用（原 ecatCmdEstiMate） */
void    ecat_cmd_est_on_frame(void);

/* PDO_InputMapping() 中替代无条件的 APPL_OutputMapping()（原 ecatCmdCompensate）
 *
 * dc_active        : bDcSyncActive
 * sync0_value      : u16SmSync0Value（Sync0 与 SM 周期比，只支持 1）
 * p_sync0_counter  : &u16SmSync0Counter（在临界区内取快照）
 *
 * 返回 1：判定本周期丢帧且已处理（已补偿或无需补偿），调用方不要再映射旧输出；
 * 返回 0：本周期有新帧或功能未开启，调用方照常 APPL_OutputMapping()。 */
uint8_t ecat_cmd_est_try_compensate(uint8_t dc_active,
                                    uint16_t sync0_value,
                                    const uint16_t *p_sync0_counter);


#ifdef __cplusplus
}
#endif

#endif /* ECAT_CMD_EST_H */
