#ifndef GS_PRESS_EASY_CRAFT_H
#define GS_PRESS_EASY_CRAFT_H

#include "gs_axis_cfg.h"

#ifndef GS_ENABLE_PRESS_EASY_CRAFT
#define GS_ENABLE_PRESS_EASY_CRAFT                              1
#endif

/* New generic switch; keep GS_ENABLE_PRESS_EASY_CRAFT for old build scripts. */
#ifndef GS_ENABLE_PRESS_CRAFT
#define GS_ENABLE_PRESS_CRAFT GS_ENABLE_PRESS_EASY_CRAFT
#endif

#ifdef __cplusplus
extern "C" {
#endif

  
#define PRESS_CRAFT_FLOW_STEP_ZERO                              0
#define PRESS_CRAFT_FLOW_STEP_END                               8
#define PRESS_CRAFT_FLOW_STEP_ONE                               1
#define PRESS_CRAFT_FLOW_STEP_TWO                               2
#define PRESS_CRAFT_FLOW_STEP_THREE                             3
#define PRESS_CRAFT_FLOW_STEP_FOUR                              4
#define PRESS_CRAFT_FLOW_STEP_FIVE                              5
#define PRESS_CRAFT_FLOW_STEP_SIX                               6
#define PRESS_CRAFT_FLOW_STEP_SEVEN                             7

#define PRESS_CRAFT_FLOW_STEP_POS                               100
#define PRESS_CRAFT_FLOW_STEP_QUIT                              101

#define PRESS_CRAFT_FLOW_PRESS_REACH                            7

#define APP_MODE_EACT   1
#define APP_MODE_FORCE  2
typedef union
{
  uint16_t ALL;
  struct
  {
    uint16_t tqrCtl:1;
    uint16_t retra :1;
    uint16_t pr_stop:1;
    uint16_t rsv_1:1;
    uint16_t s_mode:4;
    uint16_t d_mode:4;
    uint16_t rsv:4;
  }BIT;
}ecat_craft_ctl_word_t;


typedef union
{
  uint16_t ALL;
  struct
  {
    uint16_t step:4;
    uint16_t s_mode:4;
    uint16_t d_mode:4;
    uint16_t stop_flag:1;
    uint16_t lppress:1;
    uint16_t rsv:2;
  }BIT;
}ecat_craft_sts_word_t;

/*
 * Press/force-control extension hook for EcatSevMachine.
 *
 * EcatSevMachine only calls get_axis_api(axis)->press_craft_process(...).
 * The concrete process can be selected during axis_api initialization:
 *   - gs_press_easy_craft_process     : migrated pressEasyCraft logic
 *   - gs_press_flexible_craft_process : migrated pressFlexibleCraft logic
 */
int16_t gs_press_easy_craft_process(void *p_sev,
                                    int16_t n_axis,
                                    const gs_axis_cfg_t *axis_cfg,
                                    gs_axis_ctl_t *axis_ctl);

int16_t gs_press_flexible_craft_process(void *p_sev,
                                        int16_t n_axis,
                                        const gs_axis_cfg_t *axis_cfg,
                                        gs_axis_ctl_t *axis_ctl);

gs_axis_press_craft_process_t gs_press_craft_select_process(uint16_t press_craft_type);

/*
 * PDO synchronization boundary.  Pressure craft process functions only use
 * gs_axis_ctl_t.  These helpers are the only place that maps the original
 * pECAT_PDO_STR craft PDO fields to/from axis_ctl.
 */
#if (GS_ENABLE_PRESS_CRAFT == 1)
void gs_press_craft_pdo_to_axis_ctl(int16_t n_axis, gs_axis_ctl_t *axis_ctl);
void gs_press_craft_axis_ctl_to_pdo(int16_t n_axis, const gs_axis_ctl_t *axis_ctl);
#else
static inline void gs_press_craft_pdo_to_axis_ctl(int16_t n_axis, gs_axis_ctl_t *axis_ctl)
{
    (void)n_axis;
    (void)axis_ctl;
}

static inline void gs_press_craft_axis_ctl_to_pdo(int16_t n_axis, const gs_axis_ctl_t *axis_ctl)
{
    (void)n_axis;
    (void)axis_ctl;
}
#endif

#ifdef __cplusplus
}
#endif

#endif /* GS_PRESS_EASY_CRAFT_H */
