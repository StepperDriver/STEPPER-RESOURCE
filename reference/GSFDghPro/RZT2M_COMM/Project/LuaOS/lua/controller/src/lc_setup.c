/*********************
 *      INCLUDES
 *********************/
#include "lc_setup.h"

#include "bsp.h"
#include "qspi_flash.h"
#include "file_utils.h"

#include "sa_freertos.h"
#include "timers.h"
#include "su_panic.h"
#include "su_safestd.h"
#include "sa_sys_init.h"
#include "sp_pthread.h"
#include "le_cache.h"
#include "lc_task.h"
#include "lc_terminal.h"
#include "lc_cmd.h"
#include "lc_debug.h"
#include "lc_task_cfg.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  STATIC VARIABLES
 **********************/
static lc_task_manager_t *s_task_mgr_p = NULL;

/**********************
 *  GLOBAL VARIABLES
 **********************/

/**********************
 *  STATIC FUNCTIONS
 **********************/

// 延时启动的回调函数
static void task_delay_start_cb(TimerHandle_t xTimer)
{
    uint32_t task_id = (uint32_t)pvTimerGetTimerID(xTimer);

    lc_task_create(task_id, s_task_mgr_p->task[task_id].task_cfg->file_path, LC_TASK_CREATE_STATUS_RUN);
    // if (lc_task_create(task_id, s_task_mgr_p->task[task_id].task_cfg->file_path) == RSLT_SUCCESS)
    // {
    //     lc_task_start(task_id);
    // }
}

// 任务启动
static void task_start_mode_handle()
{
    TimerHandle_t xTimer[CFG_TASK_MAX_NUM];
    lc_task_cfg_t *task_cfg;

    for (int16_t i = 0; i < CFG_TASK_MAX_NUM; i++)
    {
        task_cfg = s_task_mgr_p->task[i].task_cfg;
        if (task_cfg->start_mode == LC_TASK_CFG_START_MODE_AUTO)
        {
            if (task_cfg->delay_time == 0)
            {
                lc_task_create(i, task_cfg->file_path, LC_TASK_CREATE_STATUS_RUN);
                // if (lc_task_create(i, task_cfg->file_path) != RSLT_SUCCESS)
                // {
                //     continue;
                // }
                // lc_task_start(i);
            }
            else
            {
                TickType_t xTimerPeriod = pdMS_TO_TICKS(task_cfg->delay_time);
                xTimer[i] = xTimerCreate("DelayStartTimer", xTimerPeriod, pdFALSE, (void *)i, task_delay_start_cb);
                if(xTimer[i] != NULL)
                {
                    xTimerStart(xTimer[i], 0);
                }
            }
        }
    }
}

/**********************
 *  GLOBAL FUNCTIONS
 **********************/
int16_t lc_setup()
{

    luaL_init(CFG_TASK_TOTAL_MEM_SIZE);
    #if CFG_LUA_USE_ROTABLE && CFG_LUA_USE_ROTABLE_CACHE
    rotable_cache_init();
    #endif

    s_task_mgr_p = lc_task_init();
    lc_db_init(s_task_mgr_p);
    lc_task_cfg_init(s_task_mgr_p);

    lc_terminal_init(s_task_mgr_p);
    lc_cmd_init(s_task_mgr_p);

    task_start_mode_handle();

    return RSLT_SUCCESS;
}

