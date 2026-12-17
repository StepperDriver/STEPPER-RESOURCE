#include "cia402_pds_hsm.h"
#include "cia402_port.h"
#include "cia402_mode_policy.h"
#include "cia402_mode_api.h"

typedef enum
{
    CIA402_TR_NONE = 0,   /* no transition */

    CIA402_TR_2 = 2,    /* Switch On Disabled  -> Ready to Switch On */
    CIA402_TR_3 = 3,    /* Ready to Switch On -> Switched On */
    CIA402_TR_4 = 4,    /* Switched On        -> Operation Enabled */
    CIA402_TR_5 = 5,    /* Operation Enabled -> Switched On */
    CIA402_TR_6 = 6,    /* Switched On        -> Ready to Switch On */
    CIA402_TR_7 = 7,    /* Ready to Switch On -> Switch On Disabled */

    CIA402_TR_8 = 8,    /* Operation Enabled -> Quick Stop Active */
    CIA402_TR_9 = 9,    /* Quick Stop Active -> Operation Enabled */
    CIA402_TR_10 = 10,
    CIA402_TR_11 = 11,
    CIA402_TR_12 = 12,

    CIA402_TR_13 = 13,   /* any state -> Fault Reaction Active */
    CIA402_TR_14 = 14,
    CIA402_TR_15 = 15,
    CIA402_TR_16 = 16

} cia402_transition_en;
/* -------------------------------------------------------------------------- */
/* HSM signals                                                                 */
/* -------------------------------------------------------------------------- */

enum
{
  CIA402_SIG_CYCLE = Q_USER_SIG, /* run one cycle (inputs already latched) */
  CIA402_SIG_FORCE_FAULT_REACTION,
  CIA402_SIG_FORCE_SWITCH_ON_DISABLED,
};

/* -------------------------------------------------------------------------- */
/* Forward declarations                                                        */
/* -------------------------------------------------------------------------- */

static QState cia402_pds_top(QHsm *const me, QEvt const *const e);
static QState cia402_pds_switch_on_disabled(QHsm *const me, QEvt const *const e);
static QState cia402_pds_ready_to_switch_on(QHsm *const me, QEvt const *const e);
static QState cia402_pds_switched_on(QHsm *const me, QEvt const *const e);
static QState cia402_pds_operation_enabled(QHsm *const me, QEvt const *const e);
static QState cia402_pds_quick_stop_active(QHsm *const me, QEvt const *const e);
static QState cia402_pds_fault_reaction_active(QHsm *const me, QEvt const *const e);
static QState cia402_pds_fault(QHsm *const me, QEvt const *const e);

/* helpers */
static uint8_t cia402_is_enable_operation(uint16_t cw)
{
  return (uint8_t)(((cw & CONTROLWORD_COMMAND_ENABLEOPERATION_MASK) == CONTROLWORD_COMMAND_ENABLEOPERATION) ? 1u : 0u);
}

static uint8_t cia402_is_disable_operation(uint16_t cw)
{
  return (uint8_t)(((cw & CONTROLWORD_COMMAND_DISABLEOPERATION_MASK) == CONTROLWORD_COMMAND_DISABLEOPERATION) ? 1u : 0u);
}

static uint8_t cia402_is_shutdown(uint16_t cw)
{
  return (uint8_t)(((cw & CONTROLWORD_COMMAND_SHUTDOWN_MASK) == CONTROLWORD_COMMAND_SHUTDOWN) ? 1u : 0u);
}

static uint8_t cia402_is_switch_on(uint16_t cw)
{
  return (uint8_t)(((cw & CONTROLWORD_COMMAND_SWITCHON_MASK) == CONTROLWORD_COMMAND_SWITCHON) ? 1u : 0u);
}

static uint8_t cia402_is_disable_voltage(uint16_t cw)
{
  return (uint8_t)(((cw & CONTROLWORD_COMMAND_DISABLEVOLTAGE_MASK) == CONTROLWORD_COMMAND_DISABLEVOLTAGE) ? 1u : 0u);
}

static uint8_t cia402_is_quick_stop(uint16_t cw)
{
  return (uint8_t)(((cw & CONTROLWORD_COMMAND_QUICKSTOP_MASK) == CONTROLWORD_COMMAND_QUICKSTOP) ? 1u : 0u);
}

static uint8_t cia402_is_fault_reset(uint16_t cw)
{
  return (uint8_t)(((cw & CONTROLWORD_COMMAND_FAULTRESET_MASK) == CONTROLWORD_COMMAND_FAULTRESET) ? 1u : 0u);
}

static uint16_t cia402_get_fault_reset_delay(const ecat_pds_t *me)
{
  if(me->in.gantry_master)
  {
    if(me->in.reset_alarm_time_limit != 0u)
      return me->in.reset_alarm_time_limit;

    return (uint16_t)CIA402_PDS_RESET_ALARM_TIME_LIMIT;
  }
  return CIA402_PDS_RESET_ALARM_TIME_LIMIT;
}

static uint16_t cia402_get_alarm_pulse_period(const ecat_pds_t *me)
{
  if(me->in.alarm_pulse_out_time != 0u)
    return me->in.alarm_pulse_out_time;

  return (uint16_t)CIA402_PDS_ALARM_PULSE_OUT_TIME;
}

/* -------------------------------------------------------------------------- */
/* Public API                                                                  */
/* -------------------------------------------------------------------------- */

void Cia402PdsHsm_ctor(ecat_pds_t *me)
{
  memset(me, 0, sizeof(*me));
  QHsm_ctor(&me->super, Q_STATE_CAST(&cia402_pds_switch_on_disabled));

  /* default outputs */
  me->out.cia_state = STATE_SWITCH_ON_DISABLED;
  me->out.statusword.ALL = STATUSWORD_STATE_SWITCHEDONDISABLED;
  me->out.act_cmd = ECAT_INTERSERVOFF_CMD;
  me->out.reset_out = 0u;
  me->out.mode_req = CIA402_MODE_REQ_NONE;
  me->out.mode_display_6061 = -128;
  me->out.ecat_stsword_home = 0u;
  me->out.ecat_stsword_home_valid = 0u;
  me->out.last_transition = CIA402_TR_NONE;
  me->out.action_flags = CIA402_PDS_ACTF_NONE;

  /* mode policy init */
  me->stable_mode_cmd = CIA402_MOO_NONE;
  me->last_mode_cmd = CIA402_MOO_NONE;
  me->mode_stable_cnt = 0u;
}

void Cia402PdsHsm_init(ecat_pds_t *me)
{
  QHsm_init(&me->super);
}


void Cia402PdsHsm_force_fault_reaction(ecat_pds_t *me)
{
  QEvt evt = { CIA402_SIG_FORCE_FAULT_REACTION };
  QHsm_dispatch(&me->super, &evt);
}

void Cia402PdsHsm_force_switch_on_disabled(ecat_pds_t *me)
{
  QEvt evt = { CIA402_SIG_FORCE_SWITCH_ON_DISABLED };
  QHsm_dispatch(&me->super, &evt);
}

void Cia402PdsHsm_process(ecat_pds_t *me, const Cia402PdsInputs *in, Cia402PdsOutputs *out)
{
  /* latch inputs */
  me->in = *in;

  /* clear one-cycle outputs */
  me->out.last_transition = CIA402_TR_NONE;
  me->out.action_flags = CIA402_PDS_ACTF_NONE;
  //me->out.mode_req = CIA402_MODE_REQ_NONE;//保持上次模式
  me->out.mode_req=me->mode_out.mode_req;////保持上次模式
  
  /* run one cycle */
  QEvt evt = { CIA402_SIG_CYCLE };
  QHsm_dispatch(&me->super, &evt);

  if(out)
    *out = me->out;
  
  
}

/* -------------------------------------------------------------------------- */
/* HSM state handlers                                                          */
/* -------------------------------------------------------------------------- */

static QState cia402_pds_top(QHsm *const me, QEvt const *const e)
{
  (void)me;
  (void)e;
  /* top has no super state */
  return Q_RET_HANDLED;
}

static QState cia402_pds_switch_on_disabled(QHsm *const hsm, QEvt const *const e)
{
  ecat_pds_t *me = (ecat_pds_t *)hsm;

  switch(e->sig)
  {
    case Q_ENTRY_SIG:
      me->out.cia_state = STATE_SWITCH_ON_DISABLED;
      me->out.statusword.ALL = STATUSWORD_STATE_SWITCHEDONDISABLED;
      me->out.act_cmd = ECAT_INTERSERVOFF_CMD;
      me->out.reset_out = 0u;
      me->out.mode_req = CIA402_MODE_REQ_NONE;
      return Q_RET_HANDLED;

    case CIA402_SIG_FORCE_SWITCH_ON_DISABLED:
      return Q_RET_HANDLED;

    case CIA402_SIG_FORCE_FAULT_REACTION:
      me->out.last_transition = CIA402_TR_13;
      return Q_TRAN(&me->super,&cia402_pds_fault_reaction_active);

    case CIA402_SIG_CYCLE:
      me->out.cia_state = STATE_SWITCH_ON_DISABLED;
      me->out.statusword.ALL = STATUSWORD_STATE_SWITCHEDONDISABLED;
      me->out.act_cmd = ECAT_INTERSERVOFF_CMD;
      me->out.reset_out = 0u;
      me->out.mode_req = CIA402_MODE_REQ_NONE;

      if(me->in.sev_sts.bit.FALT)
      {
        me->out.last_transition = CIA402_TR_13;
        return Q_TRAN(&me->super,&cia402_pds_fault_reaction_active);
      }

      if(cia402_is_shutdown(me->in.controlword.ALL))
      {
        me->out.last_transition = CIA402_TR_2;
        return Q_TRAN(&me->super,&cia402_pds_ready_to_switch_on);
      }
      return Q_RET_HANDLED;

    case Q_EMPTY_SIG:
      return Q_SUPER(&me->super,&cia402_pds_top);

    default:
      return Q_SUPER(&me->super,&cia402_pds_top);
  }
}

static QState cia402_pds_ready_to_switch_on(QHsm *const hsm, QEvt const *const e)
{
  ecat_pds_t *me = (ecat_pds_t *)hsm;

  switch(e->sig)
  {
    case Q_ENTRY_SIG:
      me->out.cia_state = STATE_READY_TO_SWITCH_ON;
      me->out.statusword.ALL = STATUSWORD_STATE_READYTOSWITCHON;
      me->out.act_cmd = ECAT_INTERSERVOFF_CMD;
      me->out.reset_out = 0u;
      me->out.mode_req = CIA402_MODE_REQ_NONE;
      return Q_RET_HANDLED;

    case CIA402_SIG_FORCE_SWITCH_ON_DISABLED:
      return Q_TRAN(&me->super,&cia402_pds_switch_on_disabled);

    case CIA402_SIG_FORCE_FAULT_REACTION:
      me->out.last_transition = CIA402_TR_13;
      return Q_TRAN(&me->super,&cia402_pds_fault_reaction_active);

    case CIA402_SIG_CYCLE:
      me->out.cia_state = STATE_READY_TO_SWITCH_ON;
      me->out.statusword.ALL = STATUSWORD_STATE_READYTOSWITCHON;
      me->out.act_cmd = ECAT_INTERSERVOFF_CMD;
      me->out.reset_out = 0u;
      me->out.mode_req = CIA402_MODE_REQ_NONE;

      if(me->in.sev_sts.bit.FALT)
      {
        me->out.last_transition = CIA402_TR_13;
        return Q_TRAN(&me->super,&cia402_pds_fault_reaction_active);
      }

      if(cia402_is_switch_on(me->in.controlword.ALL))
      {
        me->out.last_transition = CIA402_TR_3;
        return Q_TRAN(&me->super,&cia402_pds_switched_on);
      }

      if(cia402_is_disable_voltage(me->in.controlword.ALL)||cia402_is_quick_stop(me->in.controlword.ALL))
      {
        me->out.last_transition = CIA402_TR_7;
        return Q_TRAN(&me->super,&cia402_pds_switch_on_disabled);
      }

      return Q_RET_HANDLED;

    case Q_EMPTY_SIG:
      return Q_SUPER(&me->super,&cia402_pds_top);

    default:
      return Q_SUPER(&me->super,&cia402_pds_top);
  }
}

static QState cia402_pds_switched_on(QHsm *const hsm, QEvt const *const e)
{
  ecat_pds_t *me = (ecat_pds_t *)hsm;

  switch(e->sig)
  {
    case Q_ENTRY_SIG:
      me->out.cia_state = STATE_SWITCHED_ON;
      me->out.statusword.ALL = STATUSWORD_STATE_SWITCHEDON;
      me->out.act_cmd = ECAT_INTERSERVOFF_CMD;
      me->out.reset_out = 0u;
      me->out.mode_req = CIA402_MODE_REQ_NONE;
      return Q_RET_HANDLED;

    case CIA402_SIG_FORCE_SWITCH_ON_DISABLED:
      return Q_TRAN(&me->super,&cia402_pds_switch_on_disabled);

    case CIA402_SIG_FORCE_FAULT_REACTION:
      me->out.last_transition = CIA402_TR_13;
      return Q_TRAN(&me->super,&cia402_pds_fault_reaction_active);

    case CIA402_SIG_CYCLE:
      me->out.cia_state = STATE_SWITCHED_ON;
      me->out.statusword.ALL = STATUSWORD_STATE_SWITCHEDON;
      me->out.act_cmd = ECAT_INTERSERVOFF_CMD;
      me->out.reset_out = 0u;
      me->out.mode_req = CIA402_MODE_REQ_NONE;

      if(me->in.sev_sts.bit.FALT)
      {
        me->out.last_transition = CIA402_TR_13;
        return Q_TRAN(&me->super,&cia402_pds_fault_reaction_active);
      }

      /* Enable operation request: issue Servo ON until RTSO feedback is ready, then enter OP enabled. */
      if(cia402_is_enable_operation(me->in.controlword.ALL))
      {
        me->out.act_cmd = ECAT_INTERSERVON_CMD;

        if(me->in.sev_sts.bit.RTSO)
        {
          me->out.last_transition = CIA402_TR_4;
          me->out.action_flags |= CIA402_PDS_ACTF_SYNC_POS_CMD_BUF;
          return Q_TRAN(&me->super,&cia402_pds_operation_enabled);
        }
        return Q_RET_HANDLED;
      }

      if(cia402_is_shutdown(me->in.controlword.ALL))
      {
        me->out.last_transition = CIA402_TR_6;
        return Q_TRAN(&me->super,&cia402_pds_ready_to_switch_on);
      }

      /* Disable voltage OR quick stop command: go to switch on disabled (legacy behavior). */
      if(cia402_is_disable_voltage(me->in.controlword.ALL) || cia402_is_quick_stop(me->in.controlword.ALL))
      {
        me->out.last_transition = CIA402_TR_10;
        return Q_TRAN(&me->super,&cia402_pds_switch_on_disabled);
      }

      return Q_RET_HANDLED;

    case Q_EMPTY_SIG:
      return Q_SUPER(&me->super,&cia402_pds_top);

    default:
      return Q_SUPER(&me->super,&cia402_pds_top);
  }
}

static QState cia402_pds_operation_enabled(QHsm *const hsm, QEvt const *const e)
{
  ecat_pds_t *me = (ecat_pds_t *)hsm;

  switch(e->sig)
  {
    case Q_ENTRY_SIG:
      me->out.cia_state = STATE_OPERATION_ENABLED;
      me->out.statusword.ALL = STATUSWORD_STATE_OPERATIONENABLED;
      me->out.act_cmd = ECAT_INTERSERVON_CMD;
      me->out.reset_out = 0u;
      me->out.mode_req = CIA402_MODE_REQ_NONE;
      return Q_RET_HANDLED;

    case CIA402_SIG_FORCE_SWITCH_ON_DISABLED:
      return Q_TRAN(&me->super,&cia402_pds_switch_on_disabled);

    case CIA402_SIG_FORCE_FAULT_REACTION:
      me->out.last_transition = CIA402_TR_13;
      return Q_TRAN(&me->super,&cia402_pds_fault_reaction_active);

    case CIA402_SIG_CYCLE:
    {
      me->out.cia_state = STATE_OPERATION_ENABLED;
      me->out.statusword.ALL = STATUSWORD_STATE_OPERATIONENABLED;
      me->out.reset_out = 0u;
      //me->out.mode_req = CIA402_MODE_REQ_NONE;////保持上次模式

      if(me->in.sev_sts.bit.FALT)
      {
        me->out.last_transition = CIA402_TR_13;
        return Q_TRAN(&me->super,&cia402_pds_fault_reaction_active);
      }

      /* Default: keep servo ON in OP enabled. Allow legacy gating by EtherCAT AL state. */
      if(me->in.al_status == 0u)
      {
        me->out.act_cmd = ECAT_INTERSERVON_CMD;
      }
      else
      {
        if(me->in.al_status != (uint16_t)ECAT_STATEMACHINE_OP)
        {
          /* legacy: AL <= 1 keeps enable (modbus enable condition), AL > 1 forces disable */
          if(me->in.al_status > 1u)
            me->out.act_cmd = ECAT_INTERSERVOFF_CMD;
          else
            me->out.act_cmd = ECAT_INTERSERVON_CMD;
        }
        else
        {
          me->out.act_cmd = ECAT_INTERSERVON_CMD;
        }
      }

      if(cia402_is_enable_operation(me->in.controlword.ALL))
      {
        ///* stay in OP enabled */
        //return Q_RET_HANDLED;
      }
      else
      {
          /* If enable-operation is not asserted, request servo OFF while waiting for RTSO feedback. */
          me->out.act_cmd = ECAT_INTERSERVOFF_CMD;
      }

      if (me->in.sev_sts.bit.SOS)
      {
          if (me->in.modeDisplay > HOMING_ECAT_MODE)//
          {
              me->out.statusword.ALL |= STATUSWORD_CTLCMD_RECEIVE;
          }
          me->in.pos_loop_allow = 1;
      }
      else
      {
          if (me->in.sev_sts.bit.RTSO == 0u)
          {
              if (me->in.gantry_en == 0)
              {
                  cia402_clear_home_step();
              }

              if (me->in.setModeDisplay > HOMING_ECAT_MODE)
              {
                  me->out.statusword.ALL &= (~STATUSWORD_CTLCMD_RECEIVE);
              }

              me->ciaPosLoopDelay++;
              if (me->ciaPosLoopDelay >= CIA_POS_LOOP_ALLOW_DELAYTIME)
              {
                  me->ciaPosLoopDelay = 0;
                  me->in.pos_loop_allow = 0;
              }

              /* Disable operation -> Switched on (with project-specific gate). */
              if (cia402_is_disable_operation(me->in.controlword.ALL))
              {
                  me->out.action_flags |= CIA402_PDS_ACTF_CLR_INTER_MODE;//interClrMode.ALL=0
                  me->out.action_flags |= CIA402_PDS_ACTF_CLR_POS_CMD_OFFSET;

                  if (me->in.pos_loop_allow == 0u)//ciaPosLoopAllow
                  {
                      me->out.last_transition = CIA402_TR_5;
                      return Q_TRAN(&me->super, &cia402_pds_switched_on);
                  }

                  /* keep in OP enabled (legacy behavior) */
                  return Q_RET_HANDLED;
              }

              if (cia402_is_quick_stop(me->in.controlword.ALL))
              {
                  me->out.action_flags |= CIA402_PDS_ACTF_CLR_INTER_MODE;
                  me->out.action_flags |= CIA402_PDS_ACTF_CLR_POS_CMD_OFFSET;

                  me->out.last_transition = CIA402_TR_11;
                  return Q_TRAN(&me->super, &cia402_pds_quick_stop_active);
              }

              if (cia402_is_shutdown(me->in.controlword.ALL))
              {
                  me->out.action_flags |= CIA402_PDS_ACTF_CLR_INTER_MODE;
                  me->out.action_flags |= CIA402_PDS_ACTF_CLR_POS_CMD_OFFSET;

                  me->out.last_transition = CIA402_TR_8;
                  return Q_TRAN(&me->super, &cia402_pds_ready_to_switch_on);
              }

              if (cia402_is_disable_voltage(me->in.controlword.ALL))
              {
                  me->out.action_flags |= CIA402_PDS_ACTF_CLR_INTER_MODE;
                  me->out.action_flags |= CIA402_PDS_ACTF_CLR_POS_CMD_OFFSET;

                  me->out.last_transition = CIA402_TR_9;
                  return Q_TRAN(&me->super, &cia402_pds_switch_on_disabled);
              }
          }
      }

      return Q_RET_HANDLED;
    }

    case Q_EMPTY_SIG:
      return Q_SUPER(&me->super,&cia402_pds_top);

    default:
      return Q_SUPER(&me->super,&cia402_pds_top);
  }
}

static QState cia402_pds_quick_stop_active(QHsm *const hsm, QEvt const *const e)
{
  ecat_pds_t *me = (ecat_pds_t *)hsm;

  switch(e->sig)
  {
    case Q_ENTRY_SIG:
      me->out.cia_state = STATE_QUICK_STOP_ACTIVE;
      me->out.statusword.ALL = STATUSWORD_STATE_QUICKSTOPACTIVE;
      me->out.act_cmd = ECAT_INTERSERVOFF_CMD;
      me->out.reset_out = 0u;
      me->out.mode_req = NEW_QUIK_STOP_INS_MODE;//mode_tmp

      /* reset timers */
      me->rss_timeout = 0u;
      me->rss_timeout_flag = 0u;

      return Q_RET_HANDLED;

    case CIA402_SIG_FORCE_SWITCH_ON_DISABLED:
      return Q_TRAN(&me->super,&cia402_pds_switch_on_disabled);

    case CIA402_SIG_FORCE_FAULT_REACTION:
      me->out.last_transition = CIA402_TR_13;
      return Q_TRAN(&me->super,&cia402_pds_fault_reaction_active);

    case CIA402_SIG_CYCLE:
      me->out.cia_state = STATE_QUICK_STOP_ACTIVE;
      me->out.statusword.ALL = STATUSWORD_STATE_QUICKSTOPACTIVE;
      me->out.act_cmd = ECAT_INTERSERVOFF_CMD;
      me->out.reset_out = 0u;
      me->out.mode_req = NEW_QUIK_STOP_INS_MODE;

      if(me->in.sev_sts.bit.FALT)
      {
        me->out.last_transition = CIA402_TR_13;
        return Q_TRAN(&me->super,&cia402_pds_fault_reaction_active);
      }

      /* Transition 12: disable voltage takes precedence, when quick stop is complete. */
      if(cia402_is_disable_voltage(me->in.controlword.ALL))
      {
          /* Timeout helper: even if RSS never becomes 0 (encoder error, etc.), still proceed to FAULT. */
          me->rss_timeout++;
          if (me->rss_timeout > (uint32_t)CIA402_PDS_RSS_DELAY_LIMIT)
          {
              me->rss_timeout = 0u;
              me->rss_timeout_flag = 1u;
          }

        if((me->in.sev_sts.bit.RSS == 0u) || (me->rss_timeout_flag == 1u))
        {
          me->out.last_transition = CIA402_TR_12;
          return Q_TRAN(&me->super,&cia402_pds_switch_on_disabled);
        }
        return Q_RET_HANDLED;
      }

      /* project-specific: halt option code behavior */
      if(me->in.halt_option_code < 5u)
      {
          /* Timeout helper: even if RSS never becomes 0 (encoder error, etc.), still proceed to FAULT. */
          me->rss_timeout++;
          if (me->rss_timeout > (uint32_t)CIA402_PDS_RSS_DELAY_LIMIT)
          {
              me->rss_timeout = 0u;
              me->rss_timeout_flag = 1u;
          }

        if((me->in.sev_sts.bit.RSS == 0u)||(me->rss_timeout_flag ==1u))//ﲻ
        {
          me->out.last_transition = CIA402_TR_12;
          return Q_TRAN(&me->super,&cia402_pds_switch_on_disabled);
        }
      }
      else
      {
        if(cia402_is_enable_operation(me->in.controlword.ALL))
        {
          if(me->in.sev_sts.bit.RSS == 0u)//ﲻ
          {
            me->out.last_transition = CIA402_TR_16;
            return Q_TRAN(&me->super,&cia402_pds_operation_enabled);
          }
        }
      }

      return Q_RET_HANDLED;

    case Q_EMPTY_SIG:
      return Q_SUPER(&me->super,&cia402_pds_top);

    default:
      return Q_SUPER(&me->super,&cia402_pds_top);
  }
}

static QState cia402_pds_fault_reaction_active(QHsm *const hsm, QEvt const *const e)
{
  ecat_pds_t *me = (ecat_pds_t *)hsm;

  switch(e->sig)
  {
    case Q_ENTRY_SIG:
      me->out.cia_state = STATE_FAULT_REACTION_ACTIVE;
      me->out.statusword.ALL = STATUSWORD_STATE_FAULTREACTIONACTIVE;
      me->out.act_cmd = ECAT_INTERSERVOFF_CMD;
      me->out.reset_out = 0u;
      me->out.mode_req = CIA402_MODE_REQ_NONE;

      /* reset timers */
      me->rss_timeout = 0u;
      me->rss_timeout_flag = 0u;
      return Q_RET_HANDLED;

    case CIA402_SIG_FORCE_SWITCH_ON_DISABLED:
      return Q_TRAN(&me->super,&cia402_pds_switch_on_disabled);

    case CIA402_SIG_FORCE_FAULT_REACTION:
      return Q_RET_HANDLED;

    case CIA402_SIG_CYCLE:
      me->out.cia_state = STATE_FAULT_REACTION_ACTIVE;
      me->out.statusword.ALL = STATUSWORD_STATE_FAULTREACTIONACTIVE;
      me->out.act_cmd = ECAT_INTERSERVOFF_CMD;
      me->out.reset_out = 0u;
      me->out.mode_req = CIA402_MODE_REQ_NONE;

      /* Timeout helper: even if RSS never becomes 0 (encoder error, etc.), still proceed to FAULT. */
      me->rss_timeout++;
      if(me->rss_timeout > (uint32_t)CIA402_PDS_RSS_DELAY_LIMIT)
      {
        me->rss_timeout = 0u;
        me->rss_timeout_flag = 1u;
      }

      if((me->in.sev_sts.bit.RSS == 0u) || (me->rss_timeout_flag != 0u))
      {
        me->out.action_flags |= CIA402_PDS_ACTF_CLR_INTER_MODE;
        me->out.action_flags |= CIA402_PDS_ACTF_CLR_POS_CMD_OFFSET;

        me->out.last_transition = 14u;
        return Q_TRAN(&me->super,&cia402_pds_fault);
      }

      return Q_RET_HANDLED;

    case Q_EMPTY_SIG:
      return Q_SUPER(&me->super,&cia402_pds_top);

    default:
      return Q_SUPER(&me->super,&cia402_pds_top);
  }
}

static QState cia402_pds_fault(QHsm *const hsm, QEvt const *const e)
{
  ecat_pds_t *me = (ecat_pds_t *)hsm;

  switch(e->sig)
  {
    case Q_ENTRY_SIG:
      me->out.cia_state = STATE_FAULT;
      me->out.statusword.ALL = STATUSWORD_STATE_FAULT;
      me->out.act_cmd = ECAT_INTERSERVOFF_CMD;
      me->out.reset_out = 0u;
      me->out.mode_req = CIA402_MODE_REQ_NONE;
      return Q_RET_HANDLED;

    case CIA402_SIG_FORCE_SWITCH_ON_DISABLED:
      return Q_TRAN(&me->super,&cia402_pds_switch_on_disabled);

    case CIA402_SIG_FORCE_FAULT_REACTION:
      return Q_RET_HANDLED;

    case CIA402_SIG_CYCLE:
    {
      const uint8_t cw_reset = cia402_is_fault_reset(me->in.controlword.ALL);
      const uint16_t timeOut = cia402_get_fault_reset_delay(me);
      const uint16_t pulse_period = cia402_get_alarm_pulse_period(me);

      me->out.cia_state = STATE_FAULT;
      me->out.statusword.ALL = STATUSWORD_STATE_FAULT;
      me->out.act_cmd = ECAT_INTERSERVOFF_CMD;
      me->out.mode_req = CIA402_MODE_REQ_NONE;

      /* default: pass-through the master's fault reset bit */
      me->out.reset_out = cw_reset;

      /* Leave FAULT -> switch on disabled only when drive fault is cleared. */
      if(((cw_reset != 0u) && (me->in.sev_sts.bit.FALT == 0u)) || ((me->reset_flg != 0u) && (me->in.sev_sts.bit.FALT == 0u)))
      {
        me->reset_alarm_timeout++;
        if(me->reset_alarm_timeout > timeOut)
        {
          me->reset_cnt = 0u;
          me->reset_flg = 0u;
          me->reset_alarm_timeout = 0u;
          me->clear_alm_count = 0u;
          me->clear_alm_pulse = 0u;

          me->out.reset_out = 0u;
          me->out.last_transition = CIA402_TR_15;
          return Q_TRAN(&me->super,&cia402_pds_switch_on_disabled);
        }
      }

      /* Stretch the reset pulse once master releases reset (legacy behaviour). */
      if((cw_reset == 0u) && (me->reset_flg != 0u))
      {
        if(me->reset_cnt < 0xFFu)
          me->reset_cnt++;

        me->clear_alm_pulse = 1u;

        if(me->reset_cnt < 8u)
          me->out.reset_out = 1u;
        else
          me->out.reset_out = 0u;
      }

      /* If the drive is still in fault while master asserts reset, output a pulse train. */
      if((me->in.sev_sts.bit.FALT != 0u) && (cw_reset != 0u))
      {
        me->reset_flg = 1u;

        if(me->clear_alm_count < 0xFFFFu)
          me->clear_alm_count++;

        if(me->clear_alm_count > pulse_period)
        {
          me->clear_alm_count = 0u;

          if(me->clear_alm_pulse == 0u)
          {
            me->out.reset_out = 1u;
            me->clear_alm_pulse = 1u;
          }
          else
          {
            me->out.reset_out = 0u;
            me->clear_alm_pulse = 0u;
          }
        }
        else
        {
          /* keep current pulse level (default low until pulse is started) */
          if(me->clear_alm_pulse == 0u)
            me->out.reset_out = 0u;
          else
            me->out.reset_out = 1u;
        }
      }

      return Q_RET_HANDLED;
    }

    case Q_EMPTY_SIG:
      return Q_SUPER(&me->super,&cia402_pds_top);

    default:
      return Q_SUPER(&me->super,&cia402_pds_top);
  }
}
