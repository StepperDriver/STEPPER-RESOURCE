#include "gs_press_easy_craft.h"

/*
 * The press/force-control code depends on the original servo and EtherCAT PDO
 * definitions. Keep it behind a generic feature switch so the Middle layer
 * still builds in projects that do not enable the press craft object dictionary.
 */
#ifndef GS_ENABLE_PRESS_EASY_CRAFT
#define GS_ENABLE_PRESS_EASY_CRAFT 1
#endif

#ifndef GS_ENABLE_PRESS_CRAFT
#define GS_ENABLE_PRESS_CRAFT GS_ENABLE_PRESS_EASY_CRAFT
#endif

#if (GS_ENABLE_PRESS_CRAFT == 1)

#include "SevObjMang.h"
#include "d_shm_api.h"

/*
 * This source must be compiled in the original firmware project where
 * pECAT_PDO_STR, pGS_Para, gSevDrv, SERVO_OBJ and ecat_craft_ctl_word_t are
 * already declared by the project headers. If your project declares those in a
 * dedicated header, include it here.
 *
 * Keep pECAT_PDO_STR access inside gs_press_craft_pdo_to_axis_ctl() and
 * gs_press_craft_axis_ctl_to_pdo().  The actual craft process functions only
 * operate on gs_axis_ctl_t.
 */

static uint8_t gs_press_src_match(const SERVO_OBJ *sev,
                                  const gs_axis_src_sel_t *src)
{
    return (uint8_t)((sev->pos.seq.prm.psrc_sel    == src->psrc_sel) &&
                     (sev->pos.seq.prm.vsrc_sel    == src->vsrc_sel) &&
                     (sev->pos.seq.prm.csrc_sel    == src->csrc_sel) &&
                     (sev->pos.seq.prm.cmd_src_sel == src->cmd_src_sel));
}

static void gs_press_apply_src(SERVO_OBJ *sev, const gs_axis_src_sel_t *src)
{
    sev->pos.seq.prm.psrc_sel    = src->psrc_sel;
    sev->pos.seq.prm.vsrc_sel    = src->vsrc_sel;
    sev->pos.seq.prm.csrc_sel    = src->csrc_sel;
    sev->pos.seq.prm.cmd_src_sel = src->cmd_src_sel;
}

static uint16_t gs_press_axis_ctl_to_sts_word(const gs_axis_ctl_t *axis_ctl)
{
    if (axis_ctl == (const gs_axis_ctl_t *)0)
    {
        return 0u;
    }

    return axis_ctl->press.sts.all;
}

static void gs_press_update_static_mode(SERVO_OBJ *sev,
                                        int16_t n_axis,
                                        const gs_axis_cfg_t *axis_cfg,
                                        gs_axis_ctl_t *axis_ctl,
                                        const ecat_craft_ctl_word_t *craft_ctl)
{
    (void)n_axis;

    if (axis_cfg->press.enable_static_mode == 0u)
    {
        return;
    }

    if ((craft_ctl->BIT.s_mode == axis_ctl->press.sts.bit.s_mode) ||
        (sev->pos.seq.sts_word.bit.RTSO != 0))
    {
        return;
    }

    if (gs_press_src_match(sev, &axis_cfg->press.eact_src) != 0u)
    {
        axis_ctl->press.sts.bit.s_mode = APP_MODE_EACT;
    }
    else if (gs_press_src_match(sev, &axis_cfg->press.force_src) != 0u)
    {
        axis_ctl->press.sts.bit.s_mode = APP_MODE_FORCE;
    }
    else
    {
        axis_ctl->press.sts.bit.s_mode = 0u;
    }

    switch (craft_ctl->BIT.s_mode)
    {
        case APP_MODE_EACT:
            gs_press_apply_src(sev, &axis_cfg->press.eact_src);
            break;

        case APP_MODE_FORCE:
            gs_press_apply_src(sev, &axis_cfg->press.force_src);
            break;

        default:
            gs_press_apply_src(sev, &axis_cfg->press.force_src);
            break;
    }

}

static void gs_press_easy_update_d_mode(SERVO_OBJ *sev,
                                        int16_t n_axis,
                                        gs_axis_ctl_t *axis_ctl,
                                        const ecat_craft_ctl_word_t *craft_ctl)
{
    (void)n_axis;


    sev->ebap.fpc.prm.ext_mode = craft_ctl->BIT.d_mode;

    if (craft_ctl->BIT.d_mode == 0u)
    {
        if ((axis_ctl->press.sts.bit.step == READY_PP_STAGE_FPCM) ||
            (axis_ctl->press.sts.bit.step == INIT_STAGE_FPCM))
        {
            axis_ctl->press.sts.bit.d_mode = craft_ctl->BIT.d_mode;
        }
    }
    else if (axis_ctl->press.sts.bit.step == CSP_EXM_STAGE_FPCM)
    {
        axis_ctl->press.sts.bit.d_mode = craft_ctl->BIT.d_mode;
    }

}

static void gs_press_easy_update_feedback(SERVO_OBJ *sev,
                                          int16_t n_axis,
                                          gs_axis_ctl_t *axis_ctl)
{
    if ((axis_ctl->press.sts.bit.step >= FFWD_PP_STAGE_FPCM) &&
        (axis_ctl->press.sts.bit.step <= FORCE_PV_STAGE_FPCM))
    {
        axis_ctl->press.tx_pml_flag = 0u;
    }

    if (sev->ebap.fpc.pml_flag != 0u)
    {
        axis_ctl->press.tx_pml_flag = 1u;
    }

    axis_ctl->press.tx_pre_hold_flag = sev->ebap.fpc.pre_hold_flag;

    axis_ctl->press.sts.bit.stop_flag = sev->ebap.fpc.stop_flag;
    axis_ctl->press.sts.bit.lppress   = sev->ebap.fpc.pre_reach_flag;

    axis_ctl->press.tx_inner_press_fed =
        sev->cur.adc.pre_in - sev->cur.adc.prm.pre_ofst;

    axis_ctl->press.tx_ctl_cnt = sev->ebap.fpc.force_hold_cnt2;

    // axis_ctl->press.tx_pml_flag is mirrored to PDO by the synchronization layer.
    // axis_ctl->press.tx_pre_hold_flag is mirrored to PDO by the synchronization layer.
    axis_ctl->press.tx_work_mode = gs_press_axis_ctl_to_sts_word(axis_ctl);

    // axis_ctl->press.tx_inner_press_fed is mirrored to PDO by the synchronization layer.
   // axis_ctl->press.tx_ctl_cnt is mirrored to PDO by the synchronization layer.
    //axis_ctl->press.sts.all     = axis_ctl->press.tx_work_mode;
}

int16_t gs_press_easy_craft_process(void *p_sev,
                                    int16_t n_axis,
                                    const gs_axis_cfg_t *axis_cfg,
                                    gs_axis_ctl_t *axis_ctl)
{
    SERVO_OBJ *sev = (SERVO_OBJ *)p_sev;
    ecat_craft_ctl_word_t craft_ctl;
    ecat_craft_ctl_word_t craft_ctl_last;

    if ((sev == (SERVO_OBJ *)0) ||
        (axis_cfg == (const gs_axis_cfg_t *)0) ||
        (axis_ctl == (gs_axis_ctl_t *)0))
    {
        return false;
    }

    craft_ctl.ALL = axis_ctl->press.rx_craft_control_word;

    #if (OBSERVE_ECAT_FORCE_OBJ==1)
            sev->prft.prm.prob_pos_max=craft_ctl.ALL;
    #endif

    axis_ctl->press.ctl_word = craft_ctl.ALL;

    axis_ctl->press.sts.bit.step = sev->ebap.fpc.work_mode;

    /* Force-control internal mode changes frequently; keep display stable. */
    axis_ctl->press.mode_display = IDLE_INS_MODE;

    sev->ebap.fpc.usr_retra_flag = craft_ctl.BIT.retra;

    gs_press_update_static_mode(sev, n_axis, axis_cfg, axis_ctl, &craft_ctl);
    gs_press_easy_update_d_mode(sev, n_axis, axis_ctl, &craft_ctl);
    gs_press_easy_update_feedback(sev, n_axis, axis_ctl);

    #if (OBSERVE_ECAT_FORCE_OBJ==1)
            sev->prft.prm.pfit_pos_min=axis_ctl->press.tx_work_mode;
    #endif

    craft_ctl_last.ALL = axis_ctl->press.ctl_word_last;
    if ((craft_ctl.BIT.tqrCtl == 1u) &&
        (craft_ctl_last.BIT.tqrCtl == 0u))
    {
        if (axis_ctl->press.sts.bit.step == READY_PP_STAGE_FPCM)
        {
            sev->ebap.fpc.en_opera_flag = 1;
        }
    }

    axis_ctl->press.ctl_word_last = craft_ctl.ALL;
    
#if (APP_OBSERVE_OPEN == 1)
    sev->prft.qua_insp_data[0] = gs_press_axis_ctl_to_sts_word(axis_ctl);
    sev->prft.qua_insp_data[1] = axis_ctl->press.flow_step;
#endif
    
    return true;
}

static void gs_press_flexible_update_step(SERVO_OBJ *sev,
                                          int16_t n_axis,
                                          gs_axis_ctl_t *axis_ctl)
{
    (void)n_axis;

    switch (sev->ebap.fpc.work_mode)
    {
        case INIT_STAGE_FPCM:
        case READY_PP_STAGE_FPCM:
            axis_ctl->press.sts.bit.step = sev->ebap.fpc.work_mode;
            break;

        case FFWD_PP_STAGE_FPCM:
        case PROB_PV_STAGE_FPCM:
            axis_ctl->press.sts.bit.step = 1u;
            break;

        case FORCE_PPRE_STAGE_FPCM:
        case FORCE_PV_STAGE_FPCM:
            axis_ctl->press.sts.bit.step = 2u;
            if (sev->ebap.fpc.stop_flag != 0u)
            {
                axis_ctl->press.sts.bit.step = 3u;
            }
            break;

        case RETRA_PP_STAGE_FPCM:
        case RETRA_PP_DELAY_STAGE_FPCM:
        case STOP_PV_STAGE_FPCM:
        case STOP_EXM_STAGE_FPCM:
        case RETRA_PP_RUN_STAGE_FPCM:
        case 12:
            if (axis_ctl->press.sts.bit.step == 3u)
            {
                axis_ctl->press.sts.bit.step = 3u;
            }
            break;

        default:
            break;
    }

}

static void gs_press_flexible_update_feedback(SERVO_OBJ *sev,
                                              int16_t n_axis,
                                              gs_axis_ctl_t *axis_ctl)
{
    if (sev->ebap.fpc.pml_flag != 0u)
    {
        axis_ctl->press.tx_pml_flag = 1u;
    }

    if (sev->ebap.fpc.work_mode == CSP_EXM_STAGE_FPCM)
    {
        axis_ctl->press.sts.bit.step = 0u;
        axis_ctl->press.sts.bit.d_mode = 1u;
    }
    else
    {
        axis_ctl->press.sts.bit.d_mode = 0u;
    }

    axis_ctl->press.sts.bit.lppress = sev->ebap.fpc.pre_reach_flag;

    axis_ctl->press.tx_inner_press_fed =
        sev->cur.adc.pre_in -sev->cur.adc.prm.pre_ofst;

    axis_ctl->press.tx_work_mode =
        gs_press_axis_ctl_to_sts_word(axis_ctl);

    axis_ctl->press.tx_pre_hold_flag =
        sev->ebap.fpc.pre_hold_flag;

    // axis_ctl->press.tx_pml_flag is mirrored to PDO by the synchronization layer.
    // axis_ctl->press.tx_pre_hold_flag is mirrored to PDO by the synchronization layer.
    // axis_ctl->press.tx_inner_press_fed is mirrored to PDO by the synchronization layer.
    //axis_ctl->press.sts.all     = axis_ctl->press.tx_work_mode;
}

static void gs_press_flexible_flow(SERVO_OBJ *sev,
                                   int16_t n_axis,
                                   const gs_axis_cfg_t *axis_cfg,
                                   gs_axis_ctl_t *axis_ctl,
                                   const ecat_craft_ctl_word_t *craft_ctl)
{
    int32_t i32Val;
    ecat_craft_ctl_word_t craft_ctl_old;

    (void)n_axis;

    craft_ctl_old.ALL = axis_ctl->press.ctl_word_last;

    switch (axis_ctl->press.flow_step)
    {
        case PRESS_CRAFT_FLOW_STEP_ONE:
            if ((craft_ctl_old.BIT.tqrCtl == 0u) &&
                (craft_ctl->BIT.tqrCtl == 1u))
            {
                i32Val = sev->ebap.fpc.acc_cood_pos_rt;
                //sev->ebap.fpc.prm.ffwd_pos_cmd = i32Val;//用gl逻辑
                //sev->ebap.fpc.prm.vcmd_sw_pos_thd = i32Val;
                //sev->ebap.fpc.prm.retra_pos_cmd = i32Val;

                //axis_ctl->press.act_func = 0u;

                axis_ctl->press.flow_step = PRESS_CRAFT_FLOW_STEP_TWO;
                axis_ctl->press.tx_pml_flag = 0u;
            }

            if ((craft_ctl->BIT.retra == 1u) &&
                (sev->ebap.fpc.work_mode <= READY_PP_STAGE_FPCM))
            {
                axis_ctl->press.flow_step = PRESS_CRAFT_FLOW_STEP_POS;
            }
            else if ((craft_ctl->BIT.retra == 0u) &&
                     (axis_ctl->press.pre_first != 0u))
            {
                sev->ebap.fpc.prm.ext_mode = AUTO_FP_MODE_FPEM;
            }
            break;

        case PRESS_CRAFT_FLOW_STEP_TWO:
            if (sev->ebap.fpc.work_mode == READY_PP_STAGE_FPCM)
            {
                axis_ctl->press.flow_step = PRESS_CRAFT_FLOW_STEP_FOUR;
            }
            else if (sev->ebap.fpc.work_mode == CSP_EXM_STAGE_FPCM)
            {
                sev->ebap.fpc.prm.ext_mode = AUTO_FP_MODE_FPEM;
                axis_ctl->press.flow_step = PRESS_CRAFT_FLOW_STEP_THREE;
            }
            else
            {
                axis_ctl->press.flow_step = PRESS_CRAFT_FLOW_STEP_ONE;
            }
            break;

        case PRESS_CRAFT_FLOW_STEP_THREE:
            if (sev->ebap.fpc.work_mode == READY_PP_STAGE_FPCM)
            {
                axis_ctl->press.flow_step = PRESS_CRAFT_FLOW_STEP_FOUR;
            }

            if (craft_ctl->BIT.retra == 1u)
            {
                axis_ctl->press.flow_step = PRESS_CRAFT_FLOW_STEP_QUIT;
            }
            break;

        case PRESS_CRAFT_FLOW_STEP_FOUR:
            //axis_ctl->press.act_func = 2u;
            sev->ebap.fpc.en_opera_flag=1;

            axis_ctl->press.flow_step = PRESS_CRAFT_FLOW_STEP_FIVE;
            axis_ctl->press.pre_first = 1u;
            break;

        case PRESS_CRAFT_FLOW_STEP_FIVE:
            //axis_ctl->press.act_func = 2u;
            if (sev->ebap.fpc.work_mode == RETRA_PP_RUN_STAGE_FPCM)
            {
                //sev->ebap.fpc.prm.retra_pos_cmd = sev->ebap.fpc.acc_cood_pos_rt;
                axis_ctl->press.flow_step = PRESS_CRAFT_FLOW_STEP_SIX;
            }

            if (craft_ctl->BIT.retra == 1u)
            {
                axis_ctl->press.flow_step = PRESS_CRAFT_FLOW_STEP_QUIT;
            }
            break;

        case PRESS_CRAFT_FLOW_STEP_SIX:
            if (sev->ebap.fpc.work_mode == READY_PP_STAGE_FPCM)
            {
                axis_ctl->press.flow_step = PRESS_CRAFT_FLOW_STEP_ONE;
            }

            if (craft_ctl->BIT.retra == 1u)
            {
                axis_ctl->press.flow_step = PRESS_CRAFT_FLOW_STEP_POS;
            }
            break;

        case PRESS_CRAFT_FLOW_STEP_POS:
            sev->ebap.fpc.prm.ext_mode = CSP_FP_MODE_FPEM;
            axis_ctl->press.flow_step = PRESS_CRAFT_FLOW_STEP_SEVEN;
            break;

        case PRESS_CRAFT_FLOW_STEP_SEVEN:
            if (sev->ebap.fpc.work_mode == CSP_EXM_STAGE_FPCM)
            {
                axis_ctl->press.flow_step = PRESS_CRAFT_FLOW_STEP_ONE;
            }
            break;

        case PRESS_CRAFT_FLOW_STEP_QUIT:
            axis_ctl->press.mode_set = QUIK_STOP_INS_MODE;
            if (sev->pos.seq.prm.sev_mode == STOP_VCTL_SERVO)
            {
                axis_ctl->press.flow_step = PRESS_CRAFT_FLOW_STEP_POS;
            }
            break;

        default:
            axis_ctl->press.flow_step =
                (axis_cfg->press.flexible_reset_step != 0u) ?
                axis_cfg->press.flexible_reset_step : PRESS_CRAFT_FLOW_STEP_ONE;
            break;
    }

}

int16_t gs_press_flexible_craft_process(void *p_sev,
                                        int16_t n_axis,
                                        const gs_axis_cfg_t *axis_cfg,
                                        gs_axis_ctl_t *axis_ctl)
{
    SERVO_OBJ *sev = (SERVO_OBJ *)p_sev;
    ecat_craft_ctl_word_t craft_ctl;

    if ((sev == (SERVO_OBJ *)0) ||
        (axis_cfg == (const gs_axis_cfg_t *)0) ||
        (axis_ctl == (gs_axis_ctl_t *)0))
    {
        return false;
    }

    craft_ctl.ALL = axis_ctl->press.rx_craft_control_word;

    #if (OBSERVE_ECAT_FORCE_OBJ==1)
            sev->prft.prm.prob_pos_max=craft_ctl.ALL;
    #endif

    axis_ctl->press.ctl_word = craft_ctl.ALL;
    axis_ctl->press.mode_display = IDLE_INS_MODE;

    sev->ebap.fpc.usr_retra_flag = craft_ctl.BIT.pr_stop;

    gs_press_flexible_update_step(sev, n_axis, axis_ctl);

    if (sev->pos.seq.sts_word.bit.RTSO == 0u)
    {
        axis_ctl->press.flow_step = PRESS_CRAFT_FLOW_STEP_ONE;
    }


    gs_press_flexible_flow(sev, n_axis, axis_cfg, axis_ctl, &craft_ctl);

    axis_ctl->press.ctl_word_last = craft_ctl.ALL;

    gs_press_flexible_update_feedback(sev, n_axis, axis_ctl);

    #if (OBSERVE_ECAT_FORCE_OBJ==1)
            sev->prft.prm.pfit_pos_min=axis_ctl->press.tx_work_mode;
    #endif
#if (APP_OBSERVE_OPEN == 1)
    sev->prft.qua_insp_data[0] = gs_press_axis_ctl_to_sts_word(axis_ctl);
    sev->prft.qua_insp_data[1] = axis_ctl->press.flow_step;
#endif

    return true;
}

gs_axis_press_craft_process_t gs_press_craft_select_process(uint16_t press_craft_type)
{
    switch (press_craft_type)
    {
        case GS_PRESS_CRAFT_TYPE_EASY:
            return gs_press_easy_craft_process;

        case GS_PRESS_CRAFT_TYPE_FLEXIBLE:
            return gs_press_flexible_craft_process;

        case PRESS_CRAFT_FLOW_ZR:
        default:
            return (gs_axis_press_craft_process_t)0;
    }
}

#else

int16_t gs_press_easy_craft_process(void *p_sev,
                                    int16_t n_axis,
                                    const gs_axis_cfg_t *axis_cfg,
                                    gs_axis_ctl_t *axis_ctl)
{
    (void)p_sev;
    (void)n_axis;
    (void)axis_cfg;
    (void)axis_ctl;
    return true;
}

int16_t gs_press_flexible_craft_process(void *p_sev,
                                        int16_t n_axis,
                                        const gs_axis_cfg_t *axis_cfg,
                                        gs_axis_ctl_t *axis_ctl)
{
    (void)p_sev;
    (void)n_axis;
    (void)axis_cfg;
    (void)axis_ctl;
    return true;
}

gs_axis_press_craft_process_t gs_press_craft_select_process(uint16_t press_craft_type)
{
    (void)press_craft_type;
    return (gs_axis_press_craft_process_t)0;
}

#endif /* GS_ENABLE_PRESS_CRAFT */
