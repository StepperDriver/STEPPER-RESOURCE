#ifndef __LC_TASK_H__
#define __LC_TASK_H__

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/
#include "lc_common.h"
#include "lm_thread.h"
#include "lc_debug.h"
#include "lc_task_cfg.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/
typedef enum
{
    LC_TASK_STATE_INIT = 0,
    LC_TASK_STATE_RUN,
    LC_TASK_STATE_PRE_STOP,
    LC_TASK_STATE_STOP,
    // LC_TASK_STATE_BLOCK,
    // LC_TASK_STATE_SUSPEND, // 该状态未启用

} lc_task_status_t;

//typedef void (*task_thread_cb_t)(void *);

typedef enum
{
    LC_TASK_CREATE_STATUS_RUN = 0,
    LC_TASK_CREATE_STATUS_SUSPEND = 1,
} lc_task_create_status_t;

typedef enum
{
    LC_OPTIMIZE_TYPE_RELEASE = 0,
    LC_OPTIMIZE_TYPE_DEBUG,
} lc_optimize_type_t;

typedef struct lc_task_context
{
    TASK_CONTEXT_BASE_DEF
    lc_task_status_t status;
    int8_t *exec_path;
    bool first_hook; //debug模式下第一次进入hook函数暂停
    uint8_t *optimize; //优化模式
    lc_db_ctrl_t *db_ctrl;
    lc_task_cfg_t *task_cfg;

} lc_task_context_t;


typedef struct lc_task_handle
{
    lua_State        *term_L; // 命令行终端L
    lua_State        *mgr_L; // 管理任务L
    lc_task_context_t task[CFG_TASK_MAX_NUM];

} lc_task_manager_t;

/**********************
 *  GLOBAL VARIABLES
 **********************/
// extern lc_task_manager_t g_task_mgr;

/**********************
 *  GLOBAL PROTOTYPES
 **********************/
int8_t          *default_execfile_path(uint16_t task_id);

lc_task_manager_t *lc_task_init();
// void             lc_task_refresh_status(uint16_t task_id);
void             lc_task_set_debug_mode(uint16_t task_id, uint16_t mode);
uint16_t         lc_task_get_debug_mode(uint16_t task_id);

int16_t          lc_task_create(uint16_t task_id, int8_t *exec_path, lc_task_create_status_t status);
int16_t          lc_task_start(uint16_t task_id);
// int16_t          lc_task_resume(uint16_t task_id);
// int16_t          lc_task_suspend(uint16_t task_id);
int16_t          lc_task_stop(uint16_t task_id);

int16_t          lc_task_create_start_all(int8_t **exec_path_arr, uint16_t *progress);
int16_t          lc_task_stop_all(uint16_t *progress);

// int16_t lc_task_set_hook_immediate(lc_task_context_t *task_ctx);
int16_t lc_task_set_optimize_debug();
int16_t lc_task_set_optimize_release();

/**********************
 *      MACROS
 **********************/


#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif
