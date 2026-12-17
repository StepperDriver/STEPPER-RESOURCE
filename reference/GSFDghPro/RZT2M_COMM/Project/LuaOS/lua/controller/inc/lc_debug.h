#ifndef __LC_DEBUG_H__
#define __LC_DEBUG_H__

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/
#include "lc_common.h"
#include "FreeRTOS.h"
#include "queue.h"
#include "su_link_list.h"
#include "lc_cmd.h"


/*********************
 *      DEFINES
 *********************/
#define LC_DB_CMD_QUEUE_LEN     10

// #define INITIATIVE_TERM_THREAD_STR     "Initiative termination"

/**********************
 *      TYPEDEFS
 **********************/
struct lc_task_context;
struct lc_task_handle;

extern int db_var_ref_key;

typedef enum
{
    LC_DB_STATUS_RUNNING            = 0,
    LC_DB_STATUS_STEP_IN            = 1,
    LC_DB_STATUS_STEP_OUT           = 2,
    LC_DB_STATUS_STEP_OVER          = 3,
    // 之后的定义即代码停止类状态，循环处理指令的请求
    LC_DB_STATUS_ENTRY_STOP         = 4,
    LC_DB_STATUS_RUN_STOP           = 5,
    LC_DB_STATUS_STEP_IN_STOP       = 6,
    LC_DB_STATUS_STEP_OUT_STOP      = 7,
    LC_DB_STATUS_STEP_OVER_STOP     = 8,
    LC_DB_STATUS_BREAKPOINT_STOP    = 9,

    LC_DB_STATUS_INVALID            = 0xFFFF // 无效状态
} lc_db_status_t;
typedef struct
{
    QueueHandle_t req;
    QueueHandle_t resp;
    link_list_t*  bp_list;
    uint16_t status;
    uint16_t stack_depth; // 栈深度

    struct mtx hook_mtx;
    bool modified_hook;
    // bool is_running_hook;

    int16_t step_over_cnt;
    int16_t step_out_cnt;
} lc_db_ctrl_t;

typedef int16_t (*db_cmd_handler_cb_t)(lua_State *, lua_Debug *, lc_db_ctrl_t *, int8_t *, int8_t **);

typedef struct
{
    lc_db_ctrl_t ctrl[CFG_TASK_MAX_NUM];
    db_cmd_handler_cb_t rhandler_cb[LC_CMD_DEBUG_ID_END - LC_CMD_DEBUG_ID_START + 1];
    db_cmd_handler_cb_t whandler_cb[LC_CMD_DEBUG_ID_END - LC_CMD_DEBUG_ID_START + 1];
} lc_db_mng_t;

typedef enum
{
    LC_DB_HOOK_MOD_NONE = 0,
    LC_DB_HOOK_MOD_LITE,
    LC_DB_HOOK_MOD_MID,
    LC_DB_HOOK_MOD_FULL,
} lc_db_hook_mod_t;

typedef enum
{
    LC_DB_BP_TYPE_LINE = 0,
    LC_DB_BP_TYPE_COND,
} lc_db_bp_type_t;

typedef enum
{
    LC_DB_VAR_TYPE_NONE             = LUA_TNONE,
    LC_DB_VAR_TYPE_NIL              = LUA_TNIL,
    LC_DB_VAR_TYPE_TBOOLEAN         = LUA_TBOOLEAN,
    LC_DB_VAR_TYPE_TLIGHTUSERDATA   = LUA_TLIGHTUSERDATA,
    LC_DB_VAR_TYPE_TNUMBER          = LUA_TNUMBER,
    LC_DB_VAR_TYPE_TSTRING          = LUA_TSTRING,
    LC_DB_VAR_TYPE_TTABLE           = LUA_TTABLE,
    LC_DB_VAR_TYPE_TFUNCTION        = LUA_TFUNCTION,
    LC_DB_VAR_TYPE_TUSERDATA        = LUA_TUSERDATA,
    LC_DB_VAR_TYPE_TTHREAD          = LUA_TTHREAD,
    LC_DB_VAR_TYPE_TROTABLE         = LUA_TROTABLE,
} lc_db_var_type_t;

// typedef struct
// {
//     uint16_t len;
//     int8_t *dat;
// } lc_db_string_t;

typedef struct
{
    int8_t *path;
    uint16_t line;
    uint8_t enable;
    uint8_t type;
    int8_t *condition;
} lc_db_bp_info_t;

typedef enum
{
    LC_DB_VAR_SCOPE_GLOBAL      = 30000,
    LC_DB_VAR_SCOPE_LOCAL       = 30001,
    LC_DB_VAR_SCOPE_UPVALUE     = 30002,
} lc_db_var_scope_t;

typedef struct
{
    uint16_t stack_depth; // 栈深度
    uint16_t stack_lvl; // 运行栈层级
    int8_t *path; // 路径
    uint32_t line; // 行号
    int8_t *func_name; // 函数名
} lc_db_resp_stack_info_t;

typedef struct
{
    uint16_t ref_id; // 变量标识符
    uint16_t index;  // 变量索引值
    uint16_t stack_lvl; // 运行栈层级
} lc_db_req_get_var_t;

typedef struct
{
    uint16_t ref_id;
    uint16_t stack_lvl;
    int8_t *name;
    int8_t *new_val;
} lc_db_req_set_var_t;

typedef struct
{
    uint16_t stack_lvl;
    int8_t *name;
} lc_db_req_get_watch_var_t;

typedef struct
{
    uint16_t stack_lvl;
    int8_t *name;
    int8_t *new_val;
} lc_db_req_set_watch_var_t;

typedef struct
{
    uint16_t ref_id;
    uint16_t num;
    int8_t type;
    int8_t *name;
    int8_t *val;
} lc_db_resp_var_t;

/**********************
 *  GLOBAL VARIABLES
 **********************/

/**********************
 *  GLOBAL PROTOTYPES
 **********************/
int16_t lc_db_init(struct lc_task_handle *task_handle_p);
int16_t lc_db_reset(uint16_t task_id);
int16_t lc_db_task_end_cb(uint16_t task_id);
// void lc_db_term_force_hook(lc_db_ctrl_t *db_ctrl, lua_State *L);
void lc_db_hook_modified_en(lc_db_ctrl_t *db_ctrl);
void lc_db_set_hook_mod(lc_db_ctrl_t *db_ctrl, lua_State *L, lc_db_hook_mod_t mod, bool start_en, bool end_dis);

BaseType_t lc_db_send_to_req(uint16_t task_id, void *packet, TickType_t wait);
BaseType_t lc_db_rece_from_resp(uint16_t task_id, void *packet, TickType_t wait);

void lc_db_hook_cb(lua_State *L, lua_Debug *ar);

// void lc_db_wait_hook_exit(lc_db_ctrl_t *db_ctrl);

void lc_db_insleep_handle(lua_State *L, struct lc_task_context *task_ctx);

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif
