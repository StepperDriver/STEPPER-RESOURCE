#include "cia402_mode_policy.h"
#include "cia402_ext_hm_write.h"
#include "cia402_prof_pos_port.h"
#include "cia402_port.h"
#include "cia402_homing_port.h"
#include "cia402_mode_cfg.h"
#include "cia402_mode_api.h"
#include "cia402_pds_hsm.h"
#include "cia402_prof_vel_port.h"
#include "ph_res.h"

#include "shm_io.h"
#include "cia402_port_cfg.h"


#ifndef CIA402_HM_FINISH_DELAYTIME
#define CIA402_HM_FINISH_DELAYTIME 8u
#endif

/* Project should define these sev_mode values to match legacy meaning.
   Defaults here are placeholders. */
#ifndef CIA402_SEV_MODE_FIX_PCTL
#define CIA402_SEV_MODE_FIX_PCTL  1u
#endif
#ifndef CIA402_SEV_MODE_STOP_VCTL
#define CIA402_SEV_MODE_STOP_VCTL 2u
#endif
#ifndef CIA402_SEV_MODE_TRA_PCTL
#define CIA402_SEV_MODE_TRA_PCTL  3u
#endif

#ifndef ECAT_HOMESTART_CMD
#define ECAT_HOMESTART_CMD 0x0010
#endif

#ifndef ECAT_HOMESTOP_CMD
#define ECAT_HOMESTOP_CMD 0x0100
#endif

#ifndef SEV_STS_MASK_RTSO
#define SEV_STS_MASK_RTSO        0x0001
#endif

#ifndef SEV_STS_MASK_RSS
#define SEV_STS_MASK_RSS        0x0010
#endif

#ifndef SEV_STS_MASK_FAULT
#define SEV_STS_MASK_FAULT        0x0040
#endif

#define ECAT_HOMEINPROGRESS_STS 0x0000                          //Homing procedure is in progress
#define ECAT_HOMEININTERRUPT_STS 0x0400                         //Homing procedure is interrupted or not started
#define ECAT_HOMEINATTAIN_STS 0x1000                            //Homing is attained, but target is not reached
#define ECAT_HOMEINCOMPLETE_STS 0x1400                          //Homing procedure is completed successfully
#define ECAT_HOMEINERRRUNING_STS 0x2000                         //Homing error occurred, velocity is not 0
#define ECAT_HOMEINERRSTOP_STS 0x2400                           //Homing error occurred, velocity is 0
#define ECAT_HOMEINALL_STS 0x3400                               //
#define ECAT_INTERHOMEINPROGRESS_STS 0x0003
/*
 * Full legacy migration target:
 * - 0x6060 filtering / veto logic lives in cia402_mode_transition() (Scheme-B).
 * - Per-mode INS request + 0x6061 publishing + legacy EcatStsWord_home lives in on_cycle().
 *
 * NOTE:
 * This repository snapshot does NOT include your original ECAT_SUSWORD bitfield definition.
 * Therefore we treat EcatStsWord_home as an opaque 16-bit word:
 *   - policy owns the word value and publishes it via Cia402ModeOut.ecat_stsword_home
 *   - port decides where/how to map it (TxPDO vendor status, OR into 0x6041 extension, etc.)
 *
 * When you paste the remaining mode-specific bit writes from ecatCia402.c, do it by
 * updating ext->ecat_stsword_home_shadow (or directly o->ecat_stsword_home) using your
 * project’s bit masks / union definition.
 */

/* -------------------------------------------------------------------------- */
/* Per-axis extension pointer */
static Cia402ModeLegacyExt* mode_ext(Cia402ModeCtx* c)
{
  return (Cia402ModeLegacyExt*)c->extend_ctl;
}

/* -------------------------------------------------------------------------- */
/* INS_MODE mapping (keep your project's original defines if they exist elsewhere).
 * If not defined, these fallbacks keep the file buildable, but you SHOULD override
 * them to the real internal mode values used by your servo core.
 */

/* CiA402 Controlword bits */
#define CIA402_CW_HALT_BIT     (1u << 8)

/* -------------------------------------------------------------------------- */
//给刚哥模式
static uint16_t cia402_mode_to_ins_req(int8_t mode_cmd_6060)
{
  switch (mode_cmd_6060) {
    case CIA402_MOO_PROFILE_POSITION: return (uint16_t)NEW_PROF_POS_INS_MODE;
    case CIA402_MOO_PROFILE_VELOCITY: return (uint16_t)NEW_PROF_VEL_INS_MODE;
    case CIA402_MOO_PROFILE_TORQUE:   return (uint16_t)NEW_PROF_TQR_INS_MODE;
    case CIA402_MOO_HOMING:           return (uint16_t)NEW_HOME_INS_MODE;
    //case CIA402_MOO_INTERP_POSITION:  return (uint16_t)INTEP_POS_INS_MODE;
    case CIA402_MOO_CSP:              return (uint16_t)NEW_SYN_POS_INS_MODE;
    case CIA402_MOO_CSV:              return (uint16_t)NEW_SYN_VEL_INS_MODE;
    case CIA402_MOO_CST:              return (uint16_t)NEW_SYN_TQR_INS_MODE;
    default:                          return (uint16_t)CIA402_MODE_REQ_NONE;
  }
}

static void legacy_publish_home_word(Cia402ModeCtx* c, Cia402ModeOut* o)
{
  Cia402ModeLegacyExt* ext = mode_ext(c);
  if (!ext) return;
  o->ecat_stsword_home = ext->ecat_stsword_home_shadow.ALL;
  o->ecat_stsword_home_valid = 1u;
}

static void legacy_clear_home_word(Cia402ModeCtx* c, Cia402ModeOut* o)
{
  Cia402ModeLegacyExt* ext = mode_ext(c);
  if (!ext) return;
  ext->ecat_stsword_home_shadow.ALL = 0u;
  legacy_publish_home_word(c, o);
}


static void pol_prof_pos_entry(Cia402ModeCtx* c, Cia402ModeOut* o, int8_t from_mode)
{
  Cia402ModeLegacyExt* ext = (Cia402ModeLegacyExt*)c->extend_ctl;
  
  if(cia402_port_pp_is_link_net_pcmd(c)!=PROF_POS_NET_SET_PCMD)//轮廓位置模式
  {
    o->posCmdBuf=0;
  }
  else
  {
    const int32_t tgt = cia402_port_get_target_position(c->axis);
    cia402_port_pp_set_pos_cmd_offset(c->axis, -tgt);//保证进入刚哥规划的时候是零开始的
    o->posCmdBuf=cia402_port_get_position_actual(c->axis);
  }
  
  ext->ext_snap.m.pp.ctl_word_lst=(uint16_t)c->controlword;
    
  o->ctl_act_func=0;
  
  o->mode_req = NEW_PROF_POS_INS_MODE;
  
  o->mode_display_6061 = (int8_t)CIA402_MOO_PROFILE_POSITION;
  
  Cia402Mode_clear_home_flag(&((Cia402ModeLegacyExt*)c->extend_ctl)->ext_snap);
}


/* -------------------------------------------------------------------------- */
/* Mode-specific callbacks (where you paste the remaining logic from ecatCia402.c) */

static void pol_prof_pos_cycle(Cia402ModeCtx* c, Cia402ModeOut* o)
{
   /* Full migration of PROFILE_POS_ECAT_MODE using function interfaces for project-specific variables.
   * This avoids direct references to legacy globals (gSevDrv/pGS_Para/pECAT_PDO_STR/pEcatPara...).
   *
   * NOTE: The bit definitions of "ModeFun/Halt" come from controlword (c->controlword),
   * and the home shadow word bit layout is owned by the project (see cia402_port_pp_home_shadow_*()).
   */
  Cia402ModeLegacyExt* ext = (Cia402ModeLegacyExt*)c->extend_ctl;
  uint16_t mode_tmp = (uint16_t)NEW_PROF_POS_INS_MODE;

  const Cia402ModeCfgBase* cfg = cia402_mode_cfg_get(ext, (int8_t)CIA402_MOO_PROFILE_POSITION);
  
  /* 1) psrc_sel == LINK_NET_PCMD => quick stop */
  if ((cia402_port_pp_is_link_net_pcmd(c)==LINK_NET_PCMD)) //周期同步位置
  {
    mode_tmp = (uint16_t)NEW_QUIK_STOP_INS_MODE;
    goto PP_DONE;
  }

  /* 2) Wait driver mode change ready (legacy: innDriverModeChg) */
  if (cia402_port_pp_driver_mode_change_ready(c->axis, (int8_t)CIA402_MOO_PROFILE_POSITION) == 0u) {
    /* legacy 'break' => do not update further this cycle */
    goto PP_DONE;
  }

  /* Controlword bits (legacy ECAT_CTLWORD) */
  const uint16_t cw = (uint16_t)c->controlword;
  ecat_ctl_word *cw_lst = (ecat_ctl_word *)&ext->ext_snap.m.pp.ctl_word_lst;
  
  const tDrvInsStsW sts ={c->sev_sts};
    
  const uint8_t modefun = (uint8_t)((cw >> 4) & 0x0Fu);   /* project must match mapping */
  uint8_t modefunLst = (uint8_t)((cw_lst->ALL>> 4) & 0x0Fu);   /* project must match mapping */
   
  const uint8_t halt    = (uint8_t)((cw >> 8) & 0x01u);   /* project must match mapping */
  uint16_t act_func=o->ctl_act_func;
  
  if((modefunLst&0x01u)==0x00&&((modefun&0x01u)==0x01))
  {
    act_func=0x02u;
  }
  else
  {
    if((modefun&0x01)==0)
      act_func=0;
  }
  
  if(sts.bit.RTSO==0)
  {
    if(cia402_port_pp_is_link_net_pcmd(c)!=PROF_POS_NET_SET_PCMD)//轮廓位置模式
    {
      o->posCmdBuf=0;
    }
    else
    {
      o->posCmdBuf=cia402_port_get_position_actual(c->axis);//下使能得同步位置
    }
  }
  //cw_lst->BIT.ModeFun=modefun;
  //const uint8_t act_func = (uint8_t)((modefun & 0x01u) << 1); /* legacy: (ModeFun&1)<<1 */
  
  const uint8_t drv_trs  = sts.bit.TRS;

  ext->ecat_stsword_home_shadow.BIT.RTarPos=drv_trs;

  /* set_new_pos_flag behavior */
  if (c->flag.bit.set_new_pos_flag != 0u) {
    ext->ecat_stsword_home_shadow.BIT.ModeFun=1;//测试1
  }

  if ((modefun & 0x01u) == 0u) {
    ext->ecat_stsword_home_shadow.BIT.ModeFun=0;
    c->flag.bit.set_new_pos_flag=0;
  }

  /* TNEST mapping (legacy mask_flag.TNEST) */
  cia402_port_pp_set_tnest(c->axis, (uint8_t)(((modefun & 0x02u) == 0u) ? 1u : 0u));//在线设置更新位置，测试2

  /* First-position latch when enabled */
  if ((act_func != 0u) && (c->flag.bit.set_new_pos_flag == 0u)) 
  {
    if(((modefun&0x02)!=0)||(((modefun&0x02)==0)&&(ext->ecat_stsword_home_shadow.BIT.RTarPos!=0)))//1.第一个在线更新，2.第二个不在线更新；点被打断，或者没有打断目标达到才接受位置
    {
      if ((modefun & 0x04u) == 0u) //绝对值
      {
        /* absolute: offset = -posCmdBuf */
        const int32_t buf = o->posCmdBuf;
        cia402_port_pp_set_pos_cmd_offset(c->axis, -buf);
      } 
      else //增量
      {
        /* relative: offset from reversed ppcmd */
        {
          int32_t rev = cia402_port_pp_calc_reverse_ppcmd(c->axis);
          if (cfg != NULL && cfg->ppcmd_dir != 0u) 
          {
            rev = -rev; /* project-defined invert */
          }
          cia402_port_pp_set_pos_cmd_offset(c->axis, rev);
        }
      }
      c->flag.bit.set_new_pos_flag=1;
    }
    
  }
  o->ctl_act_func=act_func;
  
  /* legacy: homeFinish=0 in PP */
  //cia402_port_pp_set_home_finish(c->axis, 0u);
  {
  //const Cia402ModeCfgHoming* home_cfg = cia402_mode_cfg_as_homing(ext, (int8_t)CIA402_MOO_HOMING);
  //home_cfg->homeFinish=0;
  }
  /* default PP running mode */
  mode_tmp = (uint8_t)NEW_PROF_POS_INS_MODE;

  /* Halt handling */
  if (halt != 0u) 
  {
    mode_tmp = (uint16_t)NEW_QUIK_STOP_INS_MODE;

    if (ext != NULL) {
      uint16_t usr_mode = c->usr_mode;
      if (usr_mode == NEW_QUIK_STOP_INS_MODE) {
        ext->pp_halt_delay_cnt++;
        
        if ((sts.bit.RSS== 0u) || (ext->pp_halt_delay_cnt > cia402_mode_cfg_as_prof_pos(ext, (int8_t)CIA402_MOO_PROFILE_POSITION)->halt_delay_limit)) {
          ext->pp_halt_flag = 1u;
        }

        if (ext->pp_halt_flag == 1u) {
          ext->pp_halt_delay_cnt = 0u;

          /* legacy: reset proPosDiff and align offset/buf if leaving to <= HOMING */
          cia402_port_pp_set_proPosDiff(c->axis, 0);

          //if ((int8_t)CIA402_MOO_PROFILE_POSITION <= HOMING_ECAT_MODE) 
          {
            const int32_t tgt = cia402_port_get_target_position(c->axis);
            const int32_t act = cia402_port_get_position_actual(c->axis);
            cia402_port_pp_set_pos_cmd_offset(c->axis, -tgt);
            o->posCmdBuf=act;
          }
        }
      }
    }
  }
  else 
  {
    if (ext != NULL) {
      ext->pp_halt_flag = 0u;
    }
  }

PP_DONE:
  ext->ext_snap.m.pp.ctl_word_lst=cw;
  o->mode_req = mode_tmp;
  o->mode_display_6061 = (int8_t)CIA402_MOO_PROFILE_POSITION;
  o->ecat_stsword_home = cia402_port_pp_home_shadow_get(ext);
  o->ecat_stsword_home_valid = 1u;
}

static void pol_prof_vel_entry(Cia402ModeCtx* c, Cia402ModeOut* o, int8_t from_mode)
{
  Cia402ModeLegacyExt* ext = (Cia402ModeLegacyExt*)c->extend_ctl;
  
  ext->ext_snap.m.pp.ctl_word_lst=(uint16_t)c->controlword;
  
  o->ctl_act_func=0;
  
  o->mode_req = NEW_PROF_VEL_INS_MODE;
  
  o->mode_display_6061 = (int8_t)CIA402_MOO_PROFILE_VELOCITY;
  
  Cia402Mode_clear_home_flag(&((Cia402ModeLegacyExt*)c->extend_ctl)->ext_snap);
}

static void pol_prof_vel_cycle(Cia402ModeCtx* c, Cia402ModeOut* o)
{
  /* Legacy: if Halt => quick stop else prof vel
   * Original ecatCia402.c: check EcatCtlWord.BIT.Halt flag
	
   */
   
  Cia402ModeLegacyExt* ext = mode_ext(c);
  const uint16_t axis = c->axis;
  const Cia402ExtPv* cfg = 0;
  uint16_t vel_sts;

  if (ext) {
    cfg = &ext->ext_snap.m.pv;
  }
  
  const uint16_t pv_halt    = (uint16_t)(c->controlword & (uint16_t)CIA402_CW_HALT_BIT);
  
  
  if ((pv_halt) != 0u) 
  {
    o->mode_req = (uint16_t)NEW_QUIK_STOP_INS_MODE;
    /* Legacy: in halt mode, preserve any existing home status word */
  } 
  else 
  {
    o->mode_req = (uint16_t)NEW_PROF_VEL_INS_MODE;
  }
  
  cia402_port_pv_cmd(axis);
  vel_sts=cia402_get_vel_sts(axis);

  ext->ecat_stsword_home_shadow.BIT.RTarPos=(vel_sts&0x0001);
  ext->ecat_stsword_home_shadow.BIT.ModeFun=((vel_sts>>1)&0x0001);

  o->mode_display_6061 = (int8_t)CIA402_MOO_PROFILE_VELOCITY;
  legacy_publish_home_word(c, o);
}

static void pol_prof_tqr_cycle(Cia402ModeCtx* c, Cia402ModeOut* o)
{
  o->mode_req = (uint16_t)NEW_PROF_TQR_INS_MODE;
  o->mode_display_6061 = (int8_t)CIA402_MOO_PROFILE_TORQUE;
  legacy_publish_home_word(c, o);
}

static void pol_homing_entry(Cia402ModeCtx* c, Cia402ModeOut* o, int8_t to_mode)
{
  Cia402ModeLegacyExt* ext = mode_ext(c);
  const uint16_t axis = c->axis;

  const int16_t  homeMethod=cia402_hm_get_home_type(axis);
  if(homeMethod!=35)//35号回零不能进，进就报错
  {
    o->mode_req = NEW_HOME_INS_MODE;
  }
  else {
    o->mode_req = NEW_SYN_POS_INS_MODE;
  }
  
  o->mode_display_6061 = (int8_t)CIA402_MOO_HOMING;
}

static void pol_homing_exit(Cia402ModeCtx* c, Cia402ModeOut* o, int8_t to_mode)
{
  Cia402ModeLegacyExt* ext = mode_ext(c);
  const uint16_t axis = c->axis;

  /* Snapshot homing block (parameters + runtime state) */
  Cia402ExtHm *hm;
 
  hm = &ext->ext_snap.m.hm;
  
  hm->HomeStep=0;
  hm->haltDelayCount=0;
  o->ctl_act_func=0;

  cia402_port_hm_set_home_n35_flag(axis,0);//35号回零退出得置0，不然位置模式下一直清啊
}

static void pol_homing_cycle(Cia402ModeCtx* c, Cia402ModeOut* o)
{
  /* Target: migrate legacy EcatHomeHdl_0() logic into policy.
   * - Read homing parameters/state from c->ext_snap.m.hm (snapshot)
   * - Read project signals via cia402_homing_port.h functions
   * - Commit updated homing runtime state back into live extend_ctl block
   * - Publish vendor home statusword via legacy_publish_home_word()
   */

  Cia402ModeLegacyExt* ext = mode_ext(c);
  const uint16_t axis = c->axis;

  /* Snapshot homing block (parameters + runtime state) */
  Cia402ExtHm hm = {0};
  //if (c->ext_valid) 
  {
    hm = ext->ext_snap.m.hm;
  }

  /* Bind legacy inputs from port */
  const uint16_t innStsWord = c->sev_sts;
  const uint16_t sevMode    = c->sev_mode;
  const uint16_t usrMode    =c->usr_mode;
  const uint16_t HomeCtl    = (uint16_t)(c->controlword & (uint16_t)ECAT_HOMESTART_CMD);
  const uint16_t HomeHalt   = (uint16_t)(c->controlword & (uint16_t)ECAT_HOMESTOP_CMD);
  const int16_t  homeMethod=cia402_hm_get_home_type(axis);
  hm.inn_statusword_shadow = innStsWord;
  hm.sev_mode_shadow       = sevMode;

  /* Legacy vendor home statusword container == pEcatStsWord->ALL */
  ecat_sts_word homeALL={0};
  if (ext) {
    homeALL.ALL = ext->ecat_stsword_home_shadow.ALL;
  }

  if(HomeHalt)
  {
     hm.HomeStep=2;

      if((usrMode)==(uint16_t)NEW_QUIK_STOP_INS_MODE)
      {
        hm.haltDelayCount++;                 
        if((hm.haltDelayCount>HALT_DELAY_LIMIT)||((innStsWord&SEV_STS_MASK_RSS)==SEV_STS_MASK_RSS))
        {
          hm.haltFlag=1;
          homeALL.BIT.RTarPos=1;
        }
      }
  }

  
  /* ---- BEGIN: migrated legacy switch(phomePara->HomeStep) ---- */
  switch(hm.HomeStep)
  {
  case 0:
    {
      if((HomeCtl==ECAT_HOMESTART_CMD)&&
         (hm.HomeStartMaskBit==0))/* no-halt edge */
      {
        hm.HomeStep=1;
        hm.HomeStop=0;
        homeALL.ALL &= (uint16_t)(~ECAT_HOMEINALL_STS); /* clear all home sts */
        hm.homeFinish=0;
      }
      else
      {
        ;
      }

      hm.HomeStartMaskBit=HomeCtl;
      
      if((hm.homeFinish==1)&&((innStsWord&SEV_STS_MASK_RTSO)==SEV_STS_MASK_RTSO))//同时避免回零后规划补偿没法清掉,同时出现反馈没法 清掉情况，就是因为在固定位置模式下还没清掉就切成规划停止模式，所以回零完成后不要一下就切，所以得加这个
      {
        homeALL.ALL |= (uint16_t)ECAT_HOMEINCOMPLETE_STS;
      }
      else
      {
        if(homeMethod!=35)
        {
          o->mode_req = (uint16_t)NEW_QUIK_STOP_INS_MODE;
        }
      }

      if(hm.HomeStop==1)
      {
        o->mode_req = (uint16_t)NEW_QUIK_STOP_INS_MODE;
      }
     
      break;
    }
  case 1:
    {
      if(homeMethod==35)
      {
        hm.HomeStep=100;
      }
      else
      {
        hm.HomeStep++;
      }
      break;
    }
  case 2:
    {
      o->mode_req = (uint16_t)NEW_QUIK_STOP_INS_MODE;
      if((usrMode)==(uint16_t)NEW_QUIK_STOP_INS_MODE)
      {
        homeALL.ALL |= (uint16_t)ECAT_HOMEINPROGRESS_STS;
        if((innStsWord&(uint16_t)ECAT_INTERHOMEINPROGRESS_STS)==(uint16_t)ECAT_INTERHOMEINPROGRESS_STS)
        {
          hm.HomeStep++;
        }
      }

      if(HomeCtl!=ECAT_HOMESTART_CMD)
      {
         homeALL.ALL |= (uint16_t)ECAT_HOMEINERRRUNING_STS;
         hm.HomeStep=0;
         hm.HomeStop=1;
      }
      break;
    }
  case 3:
    {
      o->mode_req = (uint16_t)NEW_HOME_INS_MODE;
      if((usrMode)==(uint16_t)NEW_HOME_INS_MODE)
      {
        homeALL.ALL |= (uint16_t)ECAT_HOMEINPROGRESS_STS;
        if((innStsWord&(uint16_t)ECAT_INTERHOMEINPROGRESS_STS)==(uint16_t)ECAT_INTERHOMEINPROGRESS_STS)
        {
          hm.HomeStep++;
        }
      }

      if(HomeCtl!=ECAT_HOMESTART_CMD)
      {
         homeALL.ALL |= (uint16_t)ECAT_HOMEINERRRUNING_STS;
         hm.HomeStep=0;
         hm.HomeStop=1;
      }
      break;
    }
  case 4:
    {
      o->mode_req = (uint16_t)NEW_HOME_INS_MODE;
      
      if(cia402_hm_get_home_finish_flag(axis)==1)
      {
        homeALL.ALL |= (uint16_t)ECAT_HOMEINPROGRESS_STS;
        if((innStsWord&(uint16_t)ECAT_INTERHOMEINPROGRESS_STS)==(uint16_t)ECAT_INTERHOMEINPROGRESS_STS)
        {
          hm.HomeStep++;
        }
      }

      if(HomeCtl!=ECAT_HOMESTART_CMD)
      {
         homeALL.ALL |= (uint16_t)ECAT_HOMEINERRRUNING_STS;
         hm.HomeStep=0;
         hm.HomeStop=1;
      }
      break;
    }
  case 5:
    {
//      o->mode_req = (uint16_t)NEW_HOME_INS_MODE;
//      if((usrMode)==(uint16_t)NEW_FIX_POS_INS_MODE)
//      {
//        homeALL |= (uint16_t)ECAT_HOMEINPROGRESS_STS;
//        if((innStsWord&(uint16_t)ECAT_INTERHOMEINPROGRESS_STS)==(uint16_t)ECAT_INTERHOMEINPROGRESS_STS)
//        {
//          hm.HomeStep++;
//        }
//      }
//
//      if(HomeCtl!=ECAT_HOMESTART_CMD)
//      {
//         homeALL |= (uint16_t)ECAT_HOMEINERRRUNING_STS;
//         hm.HomeStep=0;
//         hm.HomeStop=1;
//      }
      
      hm.HomeStep++;
      break;
    }
  case 6:
    {
      if(homeMethod!=35)
      {
          o->mode_req = (uint16_t)NEW_HOME_INS_MODE;
      }
      else
      {
          o->mode_req =NEW_FIX_POS_INS_MODE;
      }
        
      

      if(cia402_hm_get_fix_pos_flag(axis)==1)
      {
        //if((int32_t)cia402_hm_get_pos_ctl_err(axis)==0)
        {
          hm.home_finish_delay++;
        }

        if(hm.home_finish_delay>CIA402_HM_FINISH_DELAYTIME)
        {
          hm.HomeStep++;
          hm.home_finish_delay=0;
          int32_t cur_single_val=0,multipleVal=0;
          cur_single_val			=	(uint32_t)(*(g_axis_fpga_map[axis].pfpga_enc_single[0] + 1)) << 16;
          cur_single_val			=	cur_single_val + (*g_axis_fpga_map[axis].pfpga_enc_single[0]);
          ecatWriteObj(0x2022, 01, 4u, 0u, (uint8_t *)&cur_single_val, NULL);
          
          multipleVal			=	(uint32_t)(*(g_axis_fpga_map[axis].pfpga_enc_multi[0] + 1)) << 16;
          multipleVal			=	multipleVal + (*g_axis_fpga_map[axis].pfpga_enc_multi[0]);
          ecatWriteObj(0x2022, 02, 4u, 0u, (uint8_t *)&multipleVal, NULL);
          

          //cur_single_val			=	(uint32_t)(*(g_axis_fpga_map[axis].pfpga_enc_single[1] + 1)) << 16;
          //cur_single_val			=	cur_single_val + (*g_axis_fpga_map[axis].pfpga_enc_single[1]);
          //ecatWriteObj(0x2022, 03, 4u, 0u, (uint8_t *)&cur_single_val, NULL);
          
          //multipleVal			=	(uint32_t)(*(g_axis_fpga_map[axis].pfpga_enc_multi[1] + 1)) << 16;
          //multipleVal			=	multipleVal + (*g_axis_fpga_map[axis].pfpga_enc_multi[1]);
          //ecatWriteObj(0x2022, 04, 4u, 0u, (uint8_t *)&multipleVal, NULL);
          gs_device_t *dev = gs_device_root();

          ProbeSysFpgaPos(&dev->dev_probe[axis],0);

           CIA402_PORT_SET_TAR_POS_OFFSET(axis, 0);

        }
      }

     if((HomeCtl!=ECAT_HOMESTART_CMD)||((usrMode!=(uint16_t)NEW_HOME_INS_MODE)&&(homeMethod!=35))||
        ((innStsWord&(uint16_t)ECAT_INTERHOMEINPROGRESS_STS)!=(uint16_t)ECAT_INTERHOMEINPROGRESS_STS))
      {
         homeALL.ALL |= (uint16_t)ECAT_HOMEINERRRUNING_STS;
         hm.HomeStep=0;
         hm.HomeStop=1;
         hm.home_finish_delay=0;
      }
      break;
    }
  case 7:
    {
        hm.homeFinish=1;
        homeALL.ALL |= (uint16_t)ECAT_HOMEINCOMPLETE_STS;
        hm.HomeStep=0;
        break;
    }
  case 100:
    {
      o->mode_req = (uint16_t)NEW_SYN_POS_INS_MODE;
      if(usrMode==NEW_SYN_POS_INS_MODE)
      {
         homeALL.ALL |= (uint16_t)ECAT_HOMEINPROGRESS_STS;
        if((innStsWord&ECAT_INTERHOMEINPROGRESS_STS)==ECAT_INTERHOMEINPROGRESS_STS)
        {
          {
            hm.HomeStep++;
            o->mode_req =NEW_FIX_POS_INS_MODE;
          }
          cia402_port_hm_set_home_n35_flag(axis,1);
        }
      }
      
      if(HomeCtl!=ECAT_HOMESTART_CMD)
      {
         homeALL.ALL |= (uint16_t)ECAT_HOMEINERRRUNING_STS;
         hm.HomeStep=0;
         hm.HomeStop=1;
      }
      break;
    }
  case 101:
    {
      o->mode_req =NEW_FIX_POS_INS_MODE;
      if(cia402_hm_get_fix_pos_flag(axis)==1)
      {
        hm.HomeStep=6;
      }
      
      if(HomeCtl!=ECAT_HOMESTART_CMD)
      {
         homeALL.ALL |= (uint16_t)ECAT_HOMEINERRRUNING_STS;
         hm.HomeStep=0;
         hm.HomeStop=1;
      }
      break;
    }
  default:
    {
      hm.HomeStep=0;
      break;
    }
  }
  /* ---- END: migrated legacy switch ---- */

  /* Mode display always homing while this policy is active */
  o->mode_display_6061 = (int8_t)CIA402_MOO_HOMING;

  /* Publish and store home statusword */

  if((hm.HomeStep>1)&&(innStsWord&SEV_STS_MASK_FAULT))
  {
    homeALL.ALL|=ECAT_HOMEINERRRUNING_STS;
  }


  if (ext) {
    ext->ecat_stsword_home_shadow.ALL = homeALL.ALL;
  }
  cia402_hm_set_home_statusword(ext, homeALL.ALL);
  
  legacy_publish_home_word(c, o);

  /* Commit updated homing runtime state back into live extend_ctl block */
  if (c->extend_ctl != 0) {
    
    cia402_ext_begin_write(&ext->ext_snap);
    ext->ext_snap.m.hm = hm;
    cia402_ext_end_write(&ext->ext_snap);
  }
}

static void pol_interp_pos_cycle(Cia402ModeCtx* c, Cia402ModeOut* o)
{
  /* Legacy: Interpolated Position Mode
   * Original ecatCia402.c uses INTEP_POS_INS_MODE internally
   * But displays PROFILE_POS_ECAT_MODE (mode 1) in 0x6061
   *
   * This maintains compatibility with controllers that expect mode 1
   * for profile position functionality.
   */
  //o->mode_req = (uint8_t)INTEP_POS_INS_MODE;
  /* Legacy: 6061 often published as profile position (1) instead of 7 */
  o->mode_display_6061 = (int8_t)CIA402_MOO_PROFILE_POSITION;

  /* Clear home completion flag when entering interpolated position */
  Cia402ModeLegacyExt* ext = mode_ext(c);
  if (ext) {
    /* Original: pEcatPara->HomePara[n_axis].homeFinish=0 */
  }

  legacy_publish_home_word(c, o);
}


static void pol_csp_entry(Cia402ModeCtx* c, Cia402ModeOut* o, int8_t from_mode)
{
  Cia402ModeLegacyExt* ext = (Cia402ModeLegacyExt*)c->extend_ctl;
  
  ext->ext_snap.m.pp.ctl_word_lst=(uint16_t)c->controlword;
  
  o->mode_req = NEW_SYN_POS_INS_MODE;
  
  o->mode_display_6061 = (int8_t)CIA402_MOO_CSP;
  
  Cia402Mode_clear_home_flag(&((Cia402ModeLegacyExt*)c->extend_ctl)->ext_snap);
}

static void pol_csp_cycle(Cia402ModeCtx* c, Cia402ModeOut* o)
{
  /* Legacy: Cyclic Synchronous Position Mode
   * Original ecatCia402.c: special handling after homing completion
   *
   * When transitioning from HOMING -> CSP, the controller expects
   * to see mode 6 (HOMING) for a brief period (8-10 cycles) before
   * switching to mode 8 (CSP). This ensures the controller sees
   * the home completion before the mode change.
   */
  Cia402ModeLegacyExt* ext = mode_ext(c);
  o->mode_req = (uint8_t)NEW_SYN_POS_INS_MODE;

  /* Legacy: after leaving homing, display 6 for a short delay, then switch to 8 */
  if (ext && ext->mode_chg_flag) {
    const Cia402ModeCfgCsp* csp_cfg = cia402_mode_cfg_as_csp(ext, (int8_t)CIA402_MOO_CSP);
    const uint16_t delay_limit = (csp_cfg->home_to_csp_display_delay != 0u) ? csp_cfg->home_to_csp_display_delay : 10u;
    if (ext->comp_delay_mode_cnt < delay_limit) {
      ext->comp_delay_mode_cnt++;
      /* Still display HOMING mode during transition */
      o->mode_display_6061 = (int8_t)CIA402_MOO_HOMING;
    } else {
      /* Transition complete, now display CSP mode */
      ext->mode_chg_flag = 0u;
      ext->comp_delay_mode_cnt = 0u;
      o->mode_display_6061 = (int8_t)CIA402_MOO_CSP;
    }
  } else {
    /* Normal CSP mode display */
    o->mode_display_6061 = (int8_t)CIA402_MOO_CSP;
  }

  /* Clear home completion flag when in CSP mode */
  if (ext) {
    /* Original: pEcatPara->HomePara[n_axis].homeFinish=0 */
  }

  legacy_publish_home_word(c, o);
}

static void pol_csv_entry(Cia402ModeCtx* c, Cia402ModeOut* o, int8_t from_mode)
{
  Cia402ModeLegacyExt* ext = (Cia402ModeLegacyExt*)c->extend_ctl;
  
  ext->ext_snap.m.pp.ctl_word_lst=(uint16_t)c->controlword;
  
  o->mode_req = NEW_SYN_VEL_INS_MODE;
  
  o->mode_display_6061 = (int8_t)CIA402_MOO_CSV;
  
  Cia402Mode_clear_home_flag(&((Cia402ModeLegacyExt*)c->extend_ctl)->ext_snap);
}

static void pol_csv_cycle(Cia402ModeCtx* c, Cia402ModeOut* o)
{
  o->mode_req = (uint8_t)NEW_SYN_VEL_INS_MODE;
  o->mode_display_6061 = (int8_t)CIA402_MOO_CSV;
  legacy_publish_home_word(c, o);
}


static void pol_cst_entry(Cia402ModeCtx* c, Cia402ModeOut* o, int8_t from_mode)
{
  Cia402ModeLegacyExt* ext = (Cia402ModeLegacyExt*)c->extend_ctl;
  
  ext->ext_snap.m.pp.ctl_word_lst=(uint16_t)c->controlword;
  
  o->mode_req = NEW_SYN_TQR_INS_MODE;
  
  o->mode_display_6061 = (int8_t)CIA402_MOO_CST;
  
  Cia402Mode_clear_home_flag(&((Cia402ModeLegacyExt*)c->extend_ctl)->ext_snap);
}

static void pol_cst_cycle(Cia402ModeCtx* c, Cia402ModeOut* o)
{
  o->mode_req = (uint8_t)NEW_SYN_TQR_INS_MODE;
  o->mode_display_6061 = (int8_t)CIA402_MOO_CST;
  legacy_publish_home_word(c, o);
}

/* -------------------------------------------------------------------------- */
/* Policy table */

static const Cia402ModePolicy g_pol_prof_pos = {
  .name = "prof_pos",
  .enter_actions = 0u,
  .exit_actions  = 0u,
  .on_enter = pol_prof_pos_entry,
  .on_cycle = pol_prof_pos_cycle,
  .on_exit  = 0
};

static const Cia402ModePolicy g_pol_prof_vel = {
  .name = "prof_vel",
  .enter_actions = 0u,
  .exit_actions  = 0u,
  .on_enter = pol_prof_vel_entry,
  .on_cycle = pol_prof_vel_cycle,
  .on_exit  = 0
};

static const Cia402ModePolicy g_pol_prof_tqr = {
  .name = "prof_tqr",
  .enter_actions = 0u,
  .exit_actions  = 0u,
  .on_enter = 0,
  .on_cycle = pol_prof_tqr_cycle,
  .on_exit  = 0
};

static const Cia402ModePolicy g_pol_homing = {
  .name = "homing",
  .enter_actions = 0u,
  .exit_actions  = 0u,
  .on_enter = pol_homing_entry,
  .on_cycle = pol_homing_cycle,
  .on_exit  = pol_homing_exit,
};

static const Cia402ModePolicy g_pol_interp_pos = {
  .name = "interp_pos",
  .enter_actions = 0u,
  .exit_actions  = 0u,
  .on_enter = 0,
  .on_cycle = pol_interp_pos_cycle,
  .on_exit  = 0
};

static const Cia402ModePolicy g_pol_csp = {
  .name = "csp",
  /*
   * CSP position synchronization is NOT armed here.
   * Mode-entry and servo-enable are different events:
   * keeping 0x6060=CSP across disable/re-enable does not re-enter this policy.
   *
   * CIA402_PDS_ACTF_SYNC_POS_CMD_BUF is therefore generated only by
   * CiA402 Transition 4 (Switched On -> Operation Enabled), guaranteeing
   * exactly one synchronization request for every servo enable.
   */
  /* Do not clear the enable-position sync while CSP entry is pending. */
  .enter_actions = 0u,
  .exit_actions  = CIA402_PDS_ACTF_CANCEL_POS_SYNC,
  .on_enter = pol_csp_entry,
  .on_cycle = pol_csp_cycle,
  .on_exit  = 0
};

static const Cia402ModePolicy g_pol_csv = {
  .name = "csv",
  .enter_actions = 0u,
  .exit_actions  = 0u,
  .on_enter = pol_csv_entry,
  .on_cycle = pol_csv_cycle,
  .on_exit  = 0
};

static const Cia402ModePolicy g_pol_cst = {
  .name = "cst",
  .enter_actions = 0u,
  .exit_actions  = 0u,
  .on_enter = pol_cst_entry,
  .on_cycle = pol_cst_cycle,
  .on_exit  = 0
};

static void pol_idle_entry(Cia402ModeCtx* c, Cia402ModeOut* o, int8_t from_mode)
{
  //o->mode_req = (uint16_t)NEW_QUIK_STOP_INS_MODE;
  //o->mode_display_6061 = (int8_t)0;
  //保持上一次的
  legacy_publish_home_word(c, o);
}

static const Cia402ModePolicy g_pol_idle = {
  .name = "idle",
  .enter_actions = 0u,
  .exit_actions  = 0u,
  .on_enter = pol_idle_entry,
  .on_cycle = 0,
  .on_exit  = 0
};

const Cia402ModePolicy* cia402_mode_get_policy(int8_t mode_cmd_6060)
{
  switch ((int)mode_cmd_6060) {
    case CIA402_MOO_PROFILE_POSITION: return &g_pol_prof_pos;
    case CIA402_MOO_PROFILE_VELOCITY: return &g_pol_prof_vel;
    case CIA402_MOO_PROFILE_TORQUE:   return &g_pol_prof_tqr;
    case CIA402_MOO_HOMING:           return &g_pol_homing;
    case CIA402_MOO_INTERP_POSITION:  return &g_pol_interp_pos;
    case CIA402_MOO_CSP:              return &g_pol_csp;
    case CIA402_MOO_CSV:              return &g_pol_csv;
    case CIA402_MOO_CST:              return &g_pol_cst;
    default:                          return &g_pol_idle;
  }
}
//驱动 statusword  →  逻辑处理  →  ecat_stsword_home_shadow  →  最终 0x6041
/* -------------------------------------------------------------------------- */
/* Scheme-B: transition + veto */
//effective_mode_cmd_6060：policy 仲裁后的“允许模式”（允许=to，不允许=from）作为一种仲裁选择from还是to，6060模式最终给到刚哥模式
void cia402_mode_transition(Cia402ModeCtx* c, Cia402ModeOut* o, int8_t from_mode, int8_t to_mode)
{
  /* Default: accept requested mode change */
  o->effective_mode_cmd_6060 = to_mode;

  /* ---- Legacy veto/filter hook ----
   * This implements the mode change logic from ecatCia402.c:
   *   if(setModeDisplayTmp != setModeDisplay) { ... }
   *
   * Key behaviors:
   *   - leaving HOMING is delayed for homeDelayLimit cycles (prevents flickering)
   *   - when HOMING -> CSP is accepted, enable mode_chg_flag for delayed 6061 display
   *   - clear legacy home status word (EcatStsWord_home) on any accepted mode change
   *   - handle halt logic when switching modes
   */
  {
    Cia402ModeLegacyExt* ext = mode_ext(c);
    if (ext) {
      /* Set default delay limit if not initialized */
      if (ext->homeDelayLimit == 0u) {
        ext->homeDelayLimit = 10u; /* override by project if needed */
      }

      /* Delay leaving HOMING mode to ensure home status is stable */
      if (from_mode == CIA402_MOO_HOMING && to_mode != CIA402_MOO_HOMING) 
      {
        if (ext->homeDelay < ext->homeDelayLimit) 
        {
          ext->homeDelay++;
          o->effective_mode_cmd_6060 = from_mode; /* veto - stay in HOMING */
        } 
        else 
        {
          ext->homeDelay = 0u; /* allow transition */
        }
      } 
      else 
      {
        ext->homeDelay = 0u;
      }

      /* Check if mode change was accepted */
      if (o->effective_mode_cmd_6060 != from_mode) {
        /* Accepted change: clear legacy home status word */
        ext->ecat_stsword_home_shadow.ALL= 0u;

        /* Special handling: HOMING -> CSP transition enables delayed mode display
         * This allows controllers to see home completion before mode switch
         */
        if (from_mode == CIA402_MOO_HOMING && o->effective_mode_cmd_6060 == CIA402_MOO_CSP) {
          ext->mode_chg_flag = 1u;
          ext->comp_delay_mode_cnt = 0u;
        } else {
          ext->mode_chg_flag = 0u;
          ext->comp_delay_mode_cnt = 0u;
        }
      }
    }
  }

  /* If vetoed, do nothing else (no exit/enter callbacks). Still publish legacy word. */
  if (o->effective_mode_cmd_6060 == from_mode) {
    legacy_publish_home_word(c, o);
    return;
  }

  /* Reset mode_req so the default setter at the end always fires unless
   * an on_enter callback explicitly sets it to a different value. */
  o->mode_req = 0u;

  /* Get policies for source and destination modes */
  const Cia402ModePolicy* fromp = cia402_mode_get_policy(from_mode);
  const Cia402ModePolicy* top   = cia402_mode_get_policy(o->effective_mode_cmd_6060);

  /* Call exit callback of old mode */
  if (fromp) {
    o->actions |= fromp->exit_actions;
    
    {
      const Cia402ModeLegacyExt* ext = mode_ext(c);
      const Cia402ModeCfgBase* cfg = cia402_mode_cfg_get(ext, from_mode);
      if (cfg) o->actions |= cfg->exit_actions;
    }
    if (fromp->on_exit) 
      fromp->on_exit(c, o, o->effective_mode_cmd_6060);
  }

  /* Call enter callback of new mode */
  if (top) {
    o->actions |= top->enter_actions;
    
     {
      const Cia402ModeLegacyExt* ext = mode_ext(c);
      const Cia402ModeCfgBase* cfg = cia402_mode_cfg_get(ext, o->effective_mode_cmd_6060);
      if (cfg) o->actions |= cfg->enter_actions;//配置动态修改也可以，两种方式
    }

    if (top->on_enter) 
      top->on_enter(c, o, from_mode);
  }

  /* Set default INS mode request based on effective 6060 value */
  if (o->mode_req == 0u) {
    o->mode_req = cia402_mode_to_ins_req(o->effective_mode_cmd_6060);
  }

  /* Publish default 0x6061 for the first cycle after transition
   * (can be overridden by on_cycle callback in subsequent cycles) */
  if (o->mode_display_6061 == -128) {
    o->mode_display_6061 = o->effective_mode_cmd_6060;
  }

  /* Publish legacy home status word */
  legacy_publish_home_word(c, o);
}

void cia402_mode_cycle(const Cia402ModePolicy* p, Cia402ModeCtx* c, Cia402ModeOut* o)
{
  if (!p || !c || !o) return;
  
 
  if (p->on_cycle) p->on_cycle(c, o);

  /* Default 0x6061: mirror effective 0x6060 if policy didn't set */
  if (o->mode_display_6061 == -128) {
    o->mode_display_6061 = c->mode_cmd_6060;
  }

  /* Default INS mode_req: map from effective 6060 if not set */
  if (o->mode_req == 0u) {
    o->mode_req = cia402_mode_to_ins_req(c->mode_cmd_6060);
  }

  /* Always publish legacy home word (shadow) unless policy already did */
  if (!o->ecat_stsword_home_valid) {
    legacy_publish_home_word(c, o);
  }
}
