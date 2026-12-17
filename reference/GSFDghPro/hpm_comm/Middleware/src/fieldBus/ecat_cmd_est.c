/*
 * ecat_cmd_est.c
 *
 * EtherCAT CSP 指令预估 / 丢帧补偿，移植自 Cortex-M3 ecatCmdEstiMate / ecatCmdCompensate。
 * 与原实现的差异见文件末尾说明。
 */
#include "ecat_cmd_est.h"
#include "ecat_cmd_est_cfg.h"
#include "ethercat_user.h"      /* g_ecat_instance.ctl.cmd_est[] */
#include "cia402_port_cfg.h"
/* 任意轴使能标志，中断里先看它，未使能时零开销返回 */
static volatile uint8_t s_est_any_enable = 0u;

/*===========================================================================*/
/* 内部工具                                                                  */
/*===========================================================================*/
static inline ecat_cmd_est_t *est_of(uint16_t axis)
{
    return &g_ecat_instance.ctl.cmd_est[axis];
}

/* 32 位位置环绕差值：等价于 Cortex 里 ECAT_CMD_ESTIMATE_POS_MASK/COMP 的处理 */
static inline int32_t est_pos_diff(int32_t now, int32_t last)
{
    return (int32_t)((uint32_t)now - (uint32_t)last);
}

static inline int32_t est_pos_add(int32_t pos, int32_t inc)
{
    return (int32_t)((uint32_t)pos + (uint32_t)inc);
}

/* |实际速度| > 阈值 */
static inline uint8_t est_is_moving(uint16_t axis, const ecat_cmd_est_t *p)
{
    int64_t v = (int64_t)ECAT_CMD_EST_GET_VEL_ACT(axis);   /* 用 64 位避免 INT32_MIN 取反溢出 */
    if (v < 0)
    {
        v = -v;
    }
    return (v > (int64_t)p->vel_switch) ? 1u : 0u;
}

/*===========================================================================*/
/* 非中断上下文接口                                                          */
/*                                                                           */
/* 不需要关中断：stage / enable / s_est_any_enable 都是单字节原子写，         */
/* 中断里只要 stage 不是 RUN 就不会补偿，stage==EMPTY 时预估只会重新采样。    */
/*===========================================================================*/

/* 清历史样本：stage 先写，后面几个值不管中断是否看到都无影响 */
void ecat_cmd_est_reset(void)
{
    for (uint16_t axis = 0u; axis < (uint16_t)ECAT_CMD_EST_AXIS_NUM; axis++)
    {
        est_of(axis)->stage   = (uint8_t)ECAT_CMD_EST_STAGE_EMPTY;
        est_of(axis)->vel_esi = 0;
    }
}

void ecat_cmd_est_init(void)
{
    s_est_any_enable = 0u;
    for (uint16_t axis = 0u; axis < (uint16_t)ECAT_CMD_EST_AXIS_NUM; axis++)
    {
        est_of(axis)->est_enable     = 0u;
        est_of(axis)->vel_switch = (int32_t)ECAT_CMD_EST_VEL_SWITCH_DEFAULT;
        est_of(axis)->comp_cnt   = 0u;
    }
    ecat_cmd_est_reset();
}

/* SAFEOP->OP：先清样本，再按配置开使能，最后打开总开关 */
uint8_t ecat_cmd_est_start(void)
{
    uint8_t any = 0u;

    ecat_cmd_est_reset();
    for (uint16_t axis = 0u; axis < (uint16_t)ECAT_CMD_EST_AXIS_NUM; axis++)
    {
        ecat_cmd_est_t *p = est_of(axis);
        p->vel_switch = ECAT_CMD_EST_GET_VEL_SWITCH_CFG(axis);
        p->est_enable     = (ECAT_CMD_EST_GET_ENABLE_CFG(axis) != 0u) ? 1u : 0u;
        any |= p->est_enable;
    }
    s_est_any_enable = any;

    return any;
}

/* OP->SAFEOP：先关总开关，中断立即不再介入 */
void ecat_cmd_est_stop(void)
{
    s_est_any_enable = 0u;
    ecat_cmd_est_reset();
}

const ecat_cmd_est_t *ecat_cmd_est_get(uint16_t axis)
{
    return (axis < (uint16_t)ECAT_CMD_EST_AXIS_NUM) ? est_of(axis) : (const ecat_cmd_est_t *)0;
}

/*===========================================================================*/
/* 中断上下文接口                                                            */
/*===========================================================================*/

/* 原 ecatCmdEstiMate()。
 * 注意：此时 APPL_OutputMapping 还没执行（HPM 版已挪到 PDO_InputMapping），
 * 读到的目标位置是"上一次 Sync0 映射的值或补偿值"，与 Cortex 时序一致。 */
void ecat_cmd_est_on_frame(void)
{
    if (s_est_any_enable == 0u)
    {
        return;
    }

    for (uint16_t axis = 0u; axis < (uint16_t)ECAT_CMD_EST_AXIS_NUM; axis++)
    {
        ecat_cmd_est_t *p = est_of(axis);
        int32_t target;

        if (p->est_enable == 0u)
        {
            continue;
        }

        target = ECAT_CMD_EST_GET_TAR_POS(axis);

        switch (p->stage)
        {
        case ECAT_CMD_EST_STAGE_EMPTY:
            p->vel_esi = 0;
            p->cur_pos = target;
            p->stage   = (uint8_t)ECAT_CMD_EST_STAGE_ONE;
            break;

        case ECAT_CMD_EST_STAGE_ONE:
            /* 只做样本填充，不输出估计值（见文件末尾说明 1） */
            p->lst_pos = p->cur_pos;
            p->cur_pos = target;
            p->vel_esi = 0;
            p->stage   = (uint8_t)ECAT_CMD_EST_STAGE_RUN;
            break;

        case ECAT_CMD_EST_STAGE_RUN:
        {
            int32_t diff;
            uint8_t moving;

            p->lst_pos = p->cur_pos;
            p->cur_pos = target;
            diff   = est_pos_diff(p->cur_pos, p->lst_pos);
            moving = est_is_moving(axis, p);

            if (moving == 0u)
            {
                /* 低速/停止：关闭预估，防止停机时外推引起抖动 */
                p->vel_esi = 0;
            }
            else if (diff != 0)
            {
                p->vel_esi = diff;
            }
            else
            {
                /* 运动中 diff==0：通常是上一拍补偿值恰好等于本帧目标，
                 * 或 Sync0 抢在 PDI 前面，保持上一次估计值（与 Cortex 相同） */
            }
            break;
        }

        default:
            p->stage = (uint8_t)ECAT_CMD_EST_STAGE_EMPTY;
            break;
        }

        ECAT_CMD_EST_OBSERVE(axis, p);

        //pGS_SHMDATA->region[0].wd_region.obe_fieldbus_var1=p->vel_esi;
    }

    
}

/* 原 ecatCmdCompensate()，并把"是否丢帧"的判定一起收进来 */
uint8_t ecat_cmd_est_try_compensate(uint8_t dc_active,
                                    uint16_t sync0_value,
                                    const uint16_t *p_sync0_counter)
{
    ECAT_CMD_EST_CRIT_DECL;
    uint8_t missed;

    /* 未使能 / 非 DC 模式 / 未开启 SM-Sync0 序列监视 / Sync1 分频模式：不介入 */
    if ((s_est_any_enable == 0u) || (dc_active == 0u) ||
        (sync0_value != 1u) || (p_sync0_counter == (const uint16_t *)0))
    {
        return 0u;
    }

    ECAT_CMD_EST_ENTER_CRITICAL();

    /* SSC 5.13 的 Sync0_Isr 先把计数器 +1 再调 PDO_InputMapping：
     *   PDI 清 0 -> 本次 Sync0 +1 = 1  : 本周期收到新帧
     *   本周期没有 PDI                 : 计数器 >= 2（饱和在 u16SmSync0Value+1）
     * Cortex 用的 SSC 5.11 是先映射后 +1，所以那边判断的是 != 0。 */
    missed = (*p_sync0_counter > 1u) ? 1u : 0u;

    //仿真
    //static int16_t test_observe=0;
    //if(test_observe==0)
    //{
    //  test_observe=1;
    //  missed=0;
    //}
    //else {
    //  test_observe=0;
    //  missed=1;
    //}
    
    if (missed != 0u)
    {
        for (uint16_t axis = 0u; axis < (uint16_t)ECAT_CMD_EST_AXIS_NUM; axis++)
        {
            ecat_cmd_est_t *p = est_of(axis);
            int32_t comp;

            if ((p->est_enable == 0u) ||
                (p->stage != (uint8_t)ECAT_CMD_EST_STAGE_RUN) ||
                (ECAT_CMD_EST_GET_MODE(axis) != (int8_t)ECAT_CMD_EST_CSP_MODE))
            {
                continue;
            }

            /* 这里必须用实际速度判断，不能用 vel_esi：
             * 停机时目标不再变化但 vel_esi 可能还很大，用它判断会一直外推形成振荡 */
            if (est_is_moving(axis, p) == 0u)
            {
                continue;
            }

            comp = est_pos_add(ECAT_CMD_EST_GET_TAR_POS(axis), p->vel_esi);

            p->lst_pos = p->cur_pos;
            p->cur_pos = comp;

            ECAT_CMD_EST_SET_TAR_POS(axis, comp);
            ECAT_CMD_EST_PUSH_CMD(axis);

           

            p->comp_cnt++;

            //pGS_SHMDATA->region[axis].wd_region.obe_fieldbus_var2=p->comp_cnt;
        }
    }

    ECAT_CMD_EST_EXIT_CRITICAL();

    /* 丢帧时无论是否补偿都不要再映射旧的输出缓冲，否则会覆盖补偿值 */
    return missed;
}

/*
 * 与 Cortex-M3 原实现的差异说明
 *
 * 1. Cortex 的 case 1 只在差值超过 2^31（位置环绕）时才给 vel_esi 赋值，
 *    不环绕时 vel_esi 保持 0，这更像是笔误。这里统一为：第二个样本只填充历史，
 *    vel_esi = 0，第三个样本起才输出估计值，实际效果与原来不环绕的情况一致。
 * 2. 位置环绕改为 32 位无符号模运算，与原来 int64 + 2^32 掩码的结果相同，
 *    lst/cur 也从 int64 改为 int32。
 * 3. 删除了未使用的 cmd_offset / vel_esi_old / acc_esi / pos_esi / llst_pos。
 * 4. Cortex 只处理 0 轴，这里按 ECAT_AXIS_NUM 循环；判断是否丢帧的逻辑是全局的。
 * 5. 原来用函数指针在 ecatCmdEstiMate / ecatIdle 之间切换，这里改为 enable 标志，
 *    进入 OP 时从共享内存加载，不需要再保证函数指针初始化顺序。
 * 6. 丢帧判定适配 SSC 5.13 的计数器时序（见 ecat_cmd_est_try_compensate 注释），
 *    并且只在 u16SmSync0Value == 1（Sync0 周期 = 通信周期）时生效。
 */
