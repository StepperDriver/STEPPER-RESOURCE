/*********************
 *      INCLUDES
 *********************/
#include "lc_terminal.h"
#include "lm_thread.h"
#include "lc_task.h"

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
int luaos_pmain (lua_State *L);

void terminal_main (void) 
{
    int32_t status;
    const char *error_msg;
    lua_State *L;

    L = luaL_newlimitedstate();
    if (L == NULL) 
    {
        syslog(LOG_ERR, "(Err: %d)Terminal: cannot create state.\n", RSLT_ERR_MALLOC_MEM);
        return ;
    }
    s_task_mgr_p->term_L = L;

    uxSetLuaState(L);

    lua_pushcfunction(L, &luaos_pmain);
    status = lua_pcall(L, 0, 1, 0);
    if (status != LUA_OK) 
    {
        error_msg = lua_tostring(L, -1);
        syslog(LOG_ERR, "(Err: %d)Terminal: %s.\n", RSLT_ERR_TERMINAL_RUN_ERR, error_msg);
    }

    luaL_closelimitedstate(L);
    s_task_mgr_p->term_L = NULL;
}

static void *terminal_start(void *arg)
{
    while (1)
    {
        terminal_main();
    }
}

/**********************
 *  GLOBAL FUNCTIONS
 **********************/
int16_t lc_terminal_init(struct lc_task_handle *task_handle_p)
{
    int16_t        rtn;
    pthread_t      pth_id;
    pthread_attr_t attr;

    s_task_mgr_p = task_handle_p;
    
    // Init thread attributes
    pthread_attr_init(&attr);
    pthread_attr_setname(&attr, "TerminalThread");
    pthread_attr_setstacksize(&attr, CFG_LUA_TASK_THREAD_STACK_SIZE);

    // Create thread
    rtn = pthread_create(&pth_id, &attr, terminal_start, NULL);
    if (rtn)
    {
        // panic("Cannot start lua");
        rtn = RSLT_ERR_TERMINAL_TASK_CREATE_FAIL;
    }
    else
    {
        rtn = RSLT_SUCCESS;
    }

    return rtn;
}
