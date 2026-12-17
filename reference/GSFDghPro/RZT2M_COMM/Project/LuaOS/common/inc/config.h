#ifndef __CONFIG_H__
#define __CONFIG_H__

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/

/*********************
 *      DEFINES
 *********************/
#define CFG_VERSION_MAJOR       101
#define CFG_VERSION_MINOR       1
#define CFG_VERSION_PATCH       1

#define CFG_TASK_MAX_NUM        3

// Lua 编译文件类型配置
// 类型0对应的头结构信息: "\x1bLua" + 版本(0x53) + 格式(0) + 标准识别码 + 基础类型大小(4/4/4/8/8) + 验证值(0x5678-小端存储/370.5-IEEE754双精度)
#define CFG_COMPILER_TYPE_0     0
#define CFG_COMPILER_TYPE       CFG_COMPILER_TYPE_0 

//------------------------------------------------------------------------------
// 路径定义
//------------------------------------------------------------------------------
#define CFG_PATH_MAX_LEN                     (256)

#define CFG_TASK_SCRIPT_DIR                  "/scripts/"
// #define CFG_TASK_DEF_PROJ_DIR             "project"
// #define CFG_TASK_SETUP_CODE_FILE_NAME     "main.lua"
// #define CFG_TASK_SETUP_PATH_LEVEL 3
#define CFG_TASK_DEFAULT_CODE_FILE_BASE_NAME "task"
#define CFG_TASK_CODE_FILE_SUFFIX            ".lua"

#define CFG_SYSTEM_DIR                       "/system/"
#define CFG_TASK_CONFIG_FILE_PATH            CFG_SYSTEM_DIR "task_cfg.txt"

#define CFG_LOG_FILES_DIR                    "/log/"
#define CFG_LOG_A_FILE_PATH                  CFG_LOG_FILES_DIR "syslog_a.txt"
#define CFG_LOG_B_FILE_PATH                  CFG_LOG_FILES_DIR "syslog_b.txt"


//------------------------------------------------------------------------------
// 资源定义
//------------------------------------------------------------------------------
#define CFG_TASK_TOTAL_MEM_SIZE 0x20000

#define CFG_LUA_USE_ROTABLE	   1
#define CFG_LUA_USE_ROTABLE_CACHE	   1
#define CFG_LUA_USE_THREAD  1

#define CFG_PROCESSORS_NUM    1

//------------------------------------------------------------------------------
// 全局变量定义
//------------------------------------------------------------------------------
#define CFG_GLOBAL_VAR_MAX_NUM 500
   
//------------------------------------------------------------------------------
// 线程创建默认参数
//------------------------------------------------------------------------------
#define CFG_RTOS_THREAD_STACK_SIZE (0x2000 >> 2) // 默认线程8k字节
#define CFG_RTOS_THREAD_PRIORITY 2

#define CFG_LUA_TASK_THREAD_STACK_SIZE (0x4000 >> 2) // lua任务线程16k字节
#define CFG_LUA_TASK_THREAD_PRIORITY 2
#define CFG_LUA_TASK_THREAD_PRIORITY_MIN   1
#define CFG_LUA_TASK_THREAD_PRIORITY_MAX   configMAX_PRIORITIES-1


//------------------------------------------------------------------------------
// 线程本地存储
//------------------------------------------------------------------------------
#define CFG_THREAD_LOCAL_POINTERS_NUM 2
#if CFG_THREAD_LOCAL_POINTERS_NUM <= 1
#error "Please, review the 'Number of thread local storage pointers' settings in kconfig. Must be >= 2."
#endif
#define CFG_THREAD_LOCAL_POINTER_ID (CFG_THREAD_LOCAL_POINTERS_NUM - 1)


//------------------------------------------------------------------------------
// 日志定义
//------------------------------------------------------------------------------
#define LOG_FILE_MAX_SIZE   (16 * 1024) // 日志文件最大大小
#define LOG_STREAM_MAX_LEN  (4 * 1024)  // 日志流缓冲区最大长度

//------------------------------------------------------------------------------
// 通用定义
//------------------------------------------------------------------------------
// #define CFG_NON_LUA_MAIN_L_FLAG 0
// #define CFG_LUA_MAIN_L_FLAG 0x55AA



/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  GLOBAL VARIABLES
 **********************/

/**********************
 *  GLOBAL PROTOTYPES
 **********************/

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif
