#include "cia402_port.h"
#include "cia402_adapter.h"
#include "ethercat_user.h"
#include "cia402_mode_policy.h"
#include "cia402_mode_cfg.h"
#include "cia402_mode_api.h"
#include <string.h>

#ifndef CIA402_MODE_STABLE_LIMIT
#define CIA402_MODE_STABLE_LIMIT   (0u)
#endif


#ifndef CIA402_MODE_REQUST_CMD
#define CIA402_MODE_REQUST_CMD    (-1)
#endif

typedef struct
{
    uint16_t error_code;
    uint16_t warn_code;
} Cia402AlarmOut;

static Cia402ModeLegacyExt s_mode_ext[CIA402_AXIS_COUNT]=
{{.pending_mode=-1},};
/*
 * This module intentionally contains NO project headers (ecatCia402.h, gSevDrv, pGS_Para...).
 * All project binding lives in cia402_port_*() implementations.
 */

void Cia402PdsInit(uint16_t axis)
{
  cia402_mode_cfg_axis_init(axis,s_mode_ext);
}

/* Static helper: apply mode transition results to PDS instance */
static void apply_mode_transition_results(ecat_pds_t* p_pds, const Cia402ModeOut* mout)
{
    /* Apply output results from mode transition */
    p_pds->out.action_flags |= mout->actions;
    if (mout->mode_req != 0u) {
        p_pds->out.mode_req = mout->mode_req;
    }

    if (mout->mode_display_6061 != -128) {
        p_pds->out.mode_display_6061 = mout->mode_display_6061;
    }
    if (mout->ecat_stsword_home_valid) {
        p_pds->out.ecat_stsword_home = mout->ecat_stsword_home;
        p_pds->out.ecat_stsword_home_valid = 1u;
    }
}

//req_mode     8  6  6  6  6
//drv_mode     8  8  8  6  6
//pending     -1  6  6 -1 -1
//stable       8  8  8  6  6
//cycle ܣ     8  8  8  6  6

//        req_mode(6060)   pending_mode(ext)   effective_mode_cmd_6060   drv_mode   stable_mode_cmd   0x6061           ʲô
//--------------------------------------------------------------------------------------------------------------------------------
//T0      8                -1                 8                        8          8                8       cycle(8)
//
//T1      6( ȶ   )         6                  (policy     ȸ 6)         8          8                8       transition(8->6)
//                                                                                                      ( ȴ drvȷ ϣ     cycle(6))
//
//T2      6                6                  6                        8          8                8       transition(8->6)
//                                                                                                      (       󣬲   cycle)
//
//T3      6                6                  6                        6          8 -> 6(    )      6       transition(8->6)
//                                                                                                      drvȷ         stable=6
//                                                                                                      cycle(6) ӱ    ڿ ʼ    
//
//T4      6                -1                 6                        6          6                6       cycle(6)

void Cia402PdsAdapter_step(uint16_t axis)
{
    if (axis >= CIA402_AXIS_COUNT) {
        return;
    }
    ecat_pds_t * p_pds=ecat_hsm_get_instance(axis);

    /* Scheme-B: provide per-axis extension storage for migrated legacy mode code.
     * This stores mode-specific state like homeDelay, mode_chg_flag, etc.
     */
    
    p_pds->extend_ctl = (void*)&s_mode_ext[axis];
    p_pds->axis_id = axis;

    /* Collect inputs from project via port layer */
    Cia402PdsInputs in;
    in.controlword.ALL           = cia402_port_get_controlword(axis);
    in.sev_sts.all               = sev_port_get_drv_sts(axis);
    in.modeDisplay               = cia402_port_get_drv_mode(axis);
    in.setModeDisplay            = cia402_port_get_set_mode_display(axis);
    in.halt_option_code          = cia402_port_get_quickstop_option_code(axis);
    in.pos_loop_allow            = cia402_port_get_pos_loop_allow(axis);
    in.al_status                 = cia402_port_get_al_status(axis);

    /* Optional fields for legacy reset behavior */
    in.gantry_master             = cia402_port_get_gantry_master(axis);
    in.reset_alarm_time_limit    = cia402_port_get_reset_alarm_time_limit(axis);
    in.alarm_pulse_out_time     = cia402_port_get_alarm_pulse_out_time(axis);

    /* Run PDS HSM cycle with mode policy framework embedded */
    Cia402PdsOutputs out;
    Cia402PdsHsm_process(p_pds, &in, &out);

    
    /* ---------------- OP enabled exit reset ----------------
     * If we just exited STATE_OPERATION_ENABLED, reset mode gating and debounce state
     * so next entry can re-sync stable mode to drv_mode cleanly.
     */
    {
        Cia402ModeLegacyExt* ext = (Cia402ModeLegacyExt*)p_pds->extend_ctl;
        if (ext != NULL) {
            if ((ext->last_cia_state == STATE_OPERATION_ENABLED) &&
                (out.cia_state != STATE_OPERATION_ENABLED))
            {
                ext->pending_mode = -1;

                p_pds->stable_mode_cmd = CIA402_MOO_NONE;
                p_pds->last_mode_cmd   = CIA402_MOO_NONE;
                p_pds->mode_stable_cnt = 0u;
            }
            ext->last_cia_state = out.cia_state;
        }
    }
    
    /* ---------------- Mode policy cycle (per-period) ----------------
     * Scheme-B: single adapter step per cycle.
     * Gating rule: ONLY run cia402_mode_cycle() when drv_mode confirms the mode is active.
     */
    if (out.cia_state >= 0)//STATE_SWITCHED_ON)
    {
        int8_t drv_mode_fact=0;
        const int8_t req_mode = (int8_t)in.setModeDisplay;
        const int8_t drv_mode = (int8_t)in.modeDisplay;
        int8_t stable = p_pds->stable_mode_cmd;
        Cia402ModeLegacyExt* ext = (Cia402ModeLegacyExt*)p_pds->extend_ctl;
        int8_t pending = (ext != NULL) ? ext->pending_mode : CIA402_MODE_REQUST_CMD;

//        /* First-time init: prefer drv_mode as stable if it looks valid, else use request. */
//        if (p_pds->stable_mode_cmd == CIA402_MOO_NONE) {
//            stable = drv_mode;
//            p_pds->stable_mode_cmd = stable;
//            p_pds->last_mode_cmd = req_mode;
//            p_pds->mode_stable_cnt = 0u;
//            pending = -1;
//            if (ext != NULL) ext->pending_mode = -1;
//        }由于sts_word里面omss更新很快，导致后面req_mode == stable，进入函数没法执行，只有周期函数执行

        /* Debounce request (0x6060) */
        if (req_mode != p_pds->last_mode_cmd) 
        {
            p_pds->last_mode_cmd = req_mode;
            p_pds->mode_stable_cnt = 0u;

            pending = CIA402_MODE_REQUST_CMD;
        } 
        else 
        {
            if (p_pds->mode_stable_cnt < 255u) 
              p_pds->mode_stable_cnt++;
        }    
            
        Cia402ModeCtx* mctx = &p_pds->mode_ctx;
        Cia402ModeOut* mout = &p_pds->mode_out;
        mctx->axis = axis;
        mctx->controlword = in.controlword.ALL;
        mctx->sev_mode = sev_port_get_sev_mode(axis);//驱动器内部用的，现在没有用
        mctx->usr_mode=sev_port_get_usr_mode(axis);
        
        
        
        switch(in.setModeDisplay)
        {
          case	PROFILE_VELOCITY_ECAT_MODE:
          {
            out.ctl_omss			=		PROF_VEL_INS_MODE;
            
            if(mctx->usr_mode==NEW_PROF_VEL_INS_MODE)
              drv_mode_fact=PROFILE_VELOCITY_ECAT_MODE;
            break;
          }
          case	HOMING_ECAT_MODE:
          {
             out.ctl_omss			=		HOME_INS_MODE;
             
             //if(mctx->usr_mode==NEW_HOME_INS_MODE)
             
              drv_mode_fact=drv_mode;//回零模式不行，只能这样，因为回零模式中间调了一堆模式

              if(in.modeDisplay==CUSTOM_PATTERN_QUICNSTOP)
              {
                drv_mode_fact=HOMING_ECAT_MODE;
                in.modeDisplay=HOMING_ECAT_MODE;
              }
            break;
          }
          case      PROFILE_POS_ECAT_MODE:
          {
            out.ctl_omss			=		INTEP_POS_INS_MODE;
            
            if(mctx->usr_mode==NEW_PROF_POS_INS_MODE)
              drv_mode_fact=PROFILE_POS_ECAT_MODE;
            break;
          }
        case CYC_SYN_POS_ECAT_MODE:
          {
             out.ctl_omss			=		SYN_POS_INS_MODE;
             
             if(mctx->usr_mode==NEW_SYN_POS_INS_MODE)
              drv_mode_fact=CYC_SYN_POS_ECAT_MODE;
            break;
          }
         case CYC_SYN_VEL_ECAT_MODE:
          {
            out.ctl_omss			=		SYN_VEL_INS_MODE;
            
            if(mctx->usr_mode==NEW_SYN_VEL_INS_MODE)
              drv_mode_fact=CYC_SYN_VEL_ECAT_MODE;
            break;
          } 
         case CYC_SYN_TQR_ECAT_MODE:
          {
            out.ctl_omss			=		SYN_TQR_INS_MODE;
            
            if(mctx->usr_mode==NEW_SYN_TQR_INS_MODE)
              drv_mode_fact=CYC_SYN_TQR_ECAT_MODE;
            break;
          }
        default:
          {
            drv_mode_fact=RESV_ECAT_MODE;
            break;
          }
        }
        
//        mctx->op_enabled = (uint8_t)(in.sev_sts.bit.SOS ? 1u : 0u);
//        mctx->fault = (uint8_t)(in.sev_sts.bit.FALT ? 1u : 0u);
//        mctx->trs_flag=(uint8_t)(in.sev_sts.bit.TRS? 1u : 0u);
        
        mctx->sev_sts=in.sev_sts.all;
        mctx->extend_ctl = p_pds->extend_ctl;


        mout->actions = 0u;
        //mout->mode_req = CIA402_MODE_REQ_NONE;//保持上次模式
        mout->effective_mode_cmd_6060 = stable;
        //mout->mode_display_6061 = -128;
        mout->ecat_stsword_home = 0u;
        mout->ecat_stsword_home_valid = 0u;
        
        /* 1) If no pending transition, and request is stable, start a transition. */
        if ((pending < 0) &&
            (p_pds->mode_stable_cnt >= (uint8_t)CIA402_MODE_STABLE_LIMIT))
        {
            pending = req_mode;
            if (ext != NULL) ext->pending_mode = pending;
            p_pds->mode_stable_cnt = 0u;
        }

        /* 2) If pending, keep requesting transition; do NOT run target mode cycle until drv confirms. */
        if (pending>=0)
        {
            mctx->mode_cmd_6060 = stable;
            
            cia402_mode_transition(mctx, mout, stable, pending);

            /* apply transition side effects this cycle */
            if (mout->actions != 0u) {
                out.action_flags |= (uint32_t)mout->actions;
            }
            if (mout->mode_req != 0u) {
                out.mode_req = mout->mode_req;
            }
            if (mout->ecat_stsword_home_valid) {
                out.ecat_stsword_home = mout->ecat_stsword_home;
                out.ecat_stsword_home_valid = 1u;
            }

             /* switch complete only when drv_mode matches pending */
            if (drv_mode_fact == pending) {
                stable = pending;
                p_pds->stable_mode_cmd = stable;
                /* publish 0x6061 on completion (optional; policy may also set it) */
                out.mode_display_6061 = stable;
            } else {
                out.mode_display_6061 = in.setModeDisplay;
                /* not complete: keep 0x6061 unchanged; skip mode_cycle */
                goto CIA402_MODE_POLICY_DONE;
            }
        }

        /* 3) Run per-cycle only when drv confirms active mode */
        if (drv_mode_fact == stable)//后续加入pending由于，sts_word反馈太快了，而且不是真实的，受ctl_word控制的，真实模式usr_mode
        {
            mctx->mode_cmd_6060 = stable;
            mctx->mode_active_6061 = stable;
  
            const Cia402ModePolicy* pol = cia402_mode_get_policy(mctx->mode_cmd_6060);
            cia402_mode_cycle(pol, mctx, mout);

            if (mout->actions != 0u) {
                out.action_flags |= (uint32_t)mout->actions;
            }
            if (mout->mode_req != 0u) {
                out.mode_req = mout->mode_req;
            }
            if (mout->mode_display_6061 != -128) {
                  out.mode_display_6061 = mout->mode_display_6061;
            }
            if (mout->ecat_stsword_home_valid) {
                out.ecat_stsword_home = mout->ecat_stsword_home;
                out.ecat_stsword_home_valid = 1u;
            }
        }
    }

CIA402_MODE_POLICY_DONE:


/* Set remote bit if control source is EtherCAT */
    if(sev_port_get_ctl_source(axis)==0)
    {
      out.statusword.BIT.Remote=1;
    }

    out.statusword.BIT.run=getDevRuning(axis);

     /* Apply legacy vendor status word (home status bits) if policy updated it */
    if (out.ecat_stsword_home_valid) 
    {
        out.statusword.ALL=out.statusword.ALL|out.ecat_stsword_home;
    }
    
    /* Push outputs to project via port layer */
    cia402_port_set_statusword(axis, out.statusword.ALL);

    if(out.mode_req==NEW_IDLE_INS_MODE)
    {
      out.mode_display_6061 = in.setModeDisplay;
    }
    
    
    /* Apply mode display (0x6061) if policy updated it */
    if (out.mode_display_6061 != -128) {
        cia402_port_set_mode_display_6061(axis, out.mode_display_6061);
    }
    
//    if(out.mode_display_6061==0)
//      out.mode_display_6061 = in.setModeDisplay;
    
    /* Send internal command (servo ON/OFF) + reset pulse */
    sev_port_set_cmd(axis, ((p_pds->mode_out.ctl_act_func)|(out.act_cmd)|(out.reset_out<<2)|(out.ctl_omss<<4)));

    /* Apply mode request to internal servo core */
    if (out.mode_req != CIA402_MODE_REQ_SAFE) {
        cia402_port_set_mode_req(axis, out.mode_req);
    }

    /* Execute action flags (clear modes, sync position buffer, etc.) */
    if (out.action_flags != 0u) {
        cia402_port_apply_action_flags(axis, out.action_flags);
    }

    /*
     * Run CSP enable-position alignment in the CiA402 state cycle.
     * SYNC arms it; CANCEL disarms it; CLR also clears the offset.
     */
    cia402_port_csp_pos_sync_process(axis);

    
    /* Store CiA402 state for project reference */
    cia402_port_set_cia_state_mirror(axis, out.cia_state);
}

void Cia402PdsAdapter_force_mode_transition(uint16_t axis, int8_t from_mode, int8_t to_mode)
{
    if (axis >= CIA402_AXIS_COUNT) {
        return;
    }
    ecat_pds_t * p_pds = ecat_hsm_get_instance(axis);

    /* Scheme-B: provide per-axis extension storage */
    p_pds->extend_ctl = (void*)&s_mode_ext[axis];
    p_pds->axis_id = axis;

    /* Get current mode command (0x6060) from port */
    int8_t cmd = cia402_port_get_set_mode_display(axis);

    /* 1. 准备上下文结构 */
    Cia402ModeCtx *mctx=&p_pds->mode_ctx;
    Cia402ModeOut *mout=&p_pds->mode_out;

    /* 2. 设置输入参数 */
    mctx->axis = p_pds->axis_id;                              // 轴号
    mctx->mode_cmd_6060 = cmd;                             // 请求的模式 (0x6060)
    mctx->mode_active_6061 = p_pds->in.modeDisplay;   // 当前激活的模式 (0x6061)
    
//    mctx->op_enabled = 1u;                                // 运行使能标志
//    mctx->fault = (p_pds->in.sev_sts.all&0x0040 ? 1u : 0u);  // 故障标志
    mctx->sev_sts=p_pds->in.sev_sts.all;
    
    mctx->extend_ctl = p_pds->extend_ctl;                       // 扩展控制数据

    /* 3. 初始化输出结构 */
    mout->actions = 0u;                                   // 动作标志
    mout->mode_req = CIA402_MODE_REQ_NONE;                // 模式请求
    mout->effective_mode_cmd_6060 = cmd;                 // 有效的模式命令
    mout->mode_display_6061 = -128;                       // 0x6061 显示值 (-128表示不更新)
    mout->ecat_stsword_home = 0u;                        // home 状态字
    mout->ecat_stsword_home_valid = 0u;                    // home 状态字有效标志

    /* 4. 调用模式转换函数 */
    cia402_mode_transition(mctx, mout, from_mode, to_mode);

    /* 5. 应用输出结果 */
    p_pds->out.action_flags |= mout->actions;                 // 执行动作标志
    if (mout->mode_req != 0u) {
        p_pds->out.mode_req = mout->mode_req;                // 设置内部模式请求
    }
    if (mout->mode_display_6061 != -128) {
        p_pds->out.mode_display_6061 = mout->mode_display_6061;  // 更新 0x6061
    }
    if (mout->ecat_stsword_home_valid) {
        p_pds->out.ecat_stsword_home = mout->ecat_stsword_home;   // 更新 home 状态
        p_pds->out.ecat_stsword_home_valid = 1u;
    }
    p_pds->stable_mode_cmd = mout->effective_mode_cmd_6060;   // 锁存有效模式
}

void Cia402PdsAdapter_force_fault_reaction(uint16_t axis)
{
    if (axis >= CIA402_AXIS_COUNT) {
        return;
    }
    Cia402PdsHsm_force_fault_reaction(ecat_hsm_get_instance(axis));
}

void Cia402PdsAdapter_force_switch_on_disabled(uint16_t axis)
{
    if (axis >= CIA402_AXIS_COUNT) {
        return;
    }
    Cia402PdsHsm_force_switch_on_disabled(ecat_hsm_get_instance(axis));
}

const Cia402PdsOutputs* Cia402PdsAdapter_last_outputs(uint16_t axis)
{
    if (axis >= CIA402_AXIS_COUNT) {
        return (const Cia402PdsOutputs*)0;
    }
    ecat_pds_t * p_pds=ecat_hsm_get_instance(axis);
    
    return &p_pds->out;
}
