#ifndef __LC_COMMON_H__
#define __LC_COMMON_H__

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/
#include "common.h"

#include "lua.h"
#include "lauxlib.h"
#include "lualib.h"
#include "lundump.h"
#include "sa_freertos.h"
#include "bsp_api.h"
#include "su_syslog.h"

/*********************
 *      DEFINES
 *********************/
#define SPACE_STR ""

// 将指针转换成数组以便观察
#define DEBUG_READ_BUFF_CHAR(WATCH, PDATA, LENG) \
    uint8_t (*(WATCH))[(LENG)] = (uint8_t (*)[(LENG)])(PDATA); UNUSED(WATCH);
#define DEBUG_READ_BREAK(WATCH)  (*(WATCH))[0] = (*(WATCH))[0]

#define ZERO_STRUCT(s) memset(&s, 0, sizeof(s))

// #define CHECK_MALLOC(x, func, arg) if (x == NULL) {if (func != NULL) {func(arg);} return RSLT_ERR_MALLOC_MEM; }

typedef void (*cleanup_func_t)(void*);
// 强制类型转换确保函数指针合法性
#define CHECK_MALLOC(x, func, arg) \
    if ((x) == NULL) \
    { \
        if (((cleanup_func_t)(func)) != NULL) \
        { \
            ((cleanup_func_t)(func))(arg); \
        } \
        return RSLT_ERR_MALLOC_MEM; \
    }

struct lc_task_handle;

#define SET_PROGRESS(prog, val) if (prog != NULL) {*(prog) = (val);}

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
