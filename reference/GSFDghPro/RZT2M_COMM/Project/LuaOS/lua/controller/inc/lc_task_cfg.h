#ifndef __LC_TASK_CFG_H__
#define __LC_TASK_CFG_H__

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/
#include "lc_common.h"

/*********************
 *      DEFINES
 *********************/
#define LC_TASK_CONFIG_VERSION 1

#define LC_TASK_CFG_MAGIC       "TSKCFG\0"
#define LC_TASK_CFG_MAGIC_LEN   7

/**********************
 *      TYPEDEFS
 **********************/
typedef enum
{
    LC_TASK_CFG_START_MODE_MANUAL   = 0,
    LC_TASK_CFG_START_MODE_AUTO     = 1,

} lc_task_cfg_start_mode_t;

// 任务配置结构体
typedef struct 
{
    int8_t file_path[CFG_PATH_MAX_LEN];  // Lua脚本路径
    uint8_t start_mode;         // 启动模式
    uint32_t delay_time;        // 延时启动时间，单位：ms
    uint8_t rsvd[31];          // 预留空间，用于未来扩展
} lc_task_cfg_t;

// 配置文件头部信息
typedef struct 
{
    int8_t magic[LC_TASK_CFG_MAGIC_LEN];           // 文件标识 "TSKCFG\0"
    uint8_t version;           // 版本号
    uint8_t rsvd[32];          // 预留空间
} lc_task_cfg_header_t;

#define LC_TASK_CFG_LEN         sizeof(lc_task_cfg_t)
#define LC_TASK_CFG_HEADER_LEN  sizeof(lc_task_cfg_header_t)

/**********************
 *  GLOBAL VARIABLES
 **********************/

/**********************
 *  GLOBAL PROTOTYPES
 **********************/
int32_t lc_task_cfg_init(struct lc_task_handle *task_handle_p);
int32_t lc_task_cfg_sync_to_flash();


/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif

