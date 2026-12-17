/*********************
 *      INCLUDES
 *********************/
#include "lc_task.h"
#include "file_utils.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  STATIC VARIABLES
 **********************/
lc_task_manager_t s_task_mgr;
static uint8_t s_task_optimize = LC_OPTIMIZE_TYPE_RELEASE;
static struct mtx       s_task_mutex;
static int8_t *s_task_default_path[CFG_TASK_MAX_NUM];

/**********************
 *  GLOBAL VARIABLES
 **********************/

/**********************
 *  STATIC FUNCTIONS
 **********************/

// static int16_t read_task_file_content(int8_t *file_path, int8_t *content)
// {
//     FILE *fp;
//     int32_t file_size;

//     fp = fopen(file_path, "r");
//     if (fp == NULL)
//     {
//         return RSLT_ERR_FILE_OPEN_FAIL;
//     }

//     fseek(fp, 0, SEEK_END);
//     file_size = ftell(fp);
//     if (file_size == 0 || file_size >= LC_TASK_FILE_SIZE_MAX)
//     {
//         return RSLT_ERR_DATA_SIZE_ILLEGAL;
//     }

//     fseek(fp, 0, SEEK_SET);
//     if (fread(content, 1, file_size, fp) != file_size)
//     {
//         return RSLT_ERR_FILE_READ_FAIL;
//     }
//     content[file_size] = '\0';

//     fclose(fp);

//     return RSLT_SUCCESS;
// }

static int16_t task_default_path_init()
{
    int16_t i;

    // 启用默认脚本路径存在一定危险性，用户没有设置了不存在的脚本路径时，任务会去执行默认脚本，可能会引起误操作
    // 建议用户自行设置脚本路径，若使用默认脚本路径，请确保脚本路径正确且脚本内容安全
    // 为保证安全暂时注释掉默认脚本路径的生成，置为空指针
    // // int16_t path_len = strlen(CFG_TASK_SCRIPT_DIR) + strlen(CFG_TASK_DEF_PROJ_DIR) + strlen(CFG_TASK_SETUP_CODE_FILE_NAME) + 10;
    // int16_t path_len = strlen(CFG_TASK_SCRIPT_DIR) + strlen(CFG_TASK_DEFAULT_CODE_FILE_BASE_NAME) + strlen(CFG_TASK_CODE_FILE_SUFFIX) + 10;

    // for (i = 0; i < CFG_TASK_MAX_NUM; i++)
    // {
    //     s_task_default_path[i] = (int8_t *)malloc(path_len);
    //     if (s_task_default_path[i] == NULL)
    //     {
    //         return RSLT_ERR_MALLOC_MEM;
    //     }
    //     // snprintf(s_task_default_path[i], path_len, CFG_TASK_SCRIPT_DIR CFG_TASK_DEF_PROJ_DIR "%d/" CFG_TASK_SETUP_CODE_FILE_NAME , i);
    //     snprintf(s_task_default_path[i], path_len, CFG_TASK_SCRIPT_DIR CFG_TASK_DEFAULT_CODE_FILE_BASE_NAME "%d" CFG_TASK_CODE_FILE_SUFFIX , i);
    //     // s_task_default_path[i][path_len - 1] = '\0';
    // }

    for (i = 0; i < CFG_TASK_MAX_NUM; i++)
    {
        s_task_default_path[i] = NULL;
    }

    return RSLT_SUCCESS;
}

static void task_start_cb(void *arg)
{
    lc_task_context_t *task_ctx = (lc_task_context_t *)arg;

    if (*(task_ctx->optimize) == LC_OPTIMIZE_TYPE_DEBUG)
    {
        // 设置钩子函数，以便debug模式下在lua程序进入点暂停
        lc_db_set_hook_mod(task_ctx->db_ctrl, task_ctx->thread->L, LC_DB_HOOK_MOD_FULL, true, false);

        // debug模式下在lua程序进入点暂停
        task_ctx->first_hook = true;
    }
    else
    {
        task_ctx->first_hook = false;
    }
}

static void task_end_cb(void *arg)
{
    lc_task_context_t *task_ctx = (lc_task_context_t *)arg;

    mtx_lock(&s_task_mutex);
    task_ctx->status            = LC_TASK_STATE_STOP;
    mtx_unlock(&s_task_mutex);

    // 任务结束时，重置debug状态
    lc_db_task_end_cb(task_ctx->task_id);


}

static void task_err_cb(void *arg)
{
    lc_task_stop_all(NULL);
}

/**********************
 *  GLOBAL FUNCTIONS
 **********************/
// 根据任务id生成默认执行文件路径，返回指针的内存需手动释放
int8_t *default_execfile_path(uint16_t task_id)
{
    return s_task_default_path[task_id];
}

lc_task_manager_t *lc_task_init()
{
    int16_t    i;
    lua_State *L;
    int8_t *out_virtual_path = malloc(APP_OUTPUT_VIRTUAL_PATH_LEN);

    // // 确保工程目录已创建
    // f_mkdir(CFG_TASK_SCRIPT_DIR);

    // Create mutex
    mtx_init(&s_task_mutex, NULL, MUTEX_TYPE_RECURSIVE, 0);
    mtx_lock(&s_task_mutex);

    lm_thread_init();

    task_default_path_init();

    s_task_mgr.term_L = NULL;
    L = luaL_newlimitedstate();
    s_task_mgr.mgr_L = L;

    // 注册模块
    luaL_openlibs(L);

    for (i = 0; i < CFG_TASK_MAX_NUM; i++)
    {
        s_task_mgr.task[i].task_id         = i;
        s_task_mgr.task[i].task_mtx        = &s_task_mutex;
        s_task_mgr.task[i].status          = LC_TASK_STATE_STOP;

        s_task_mgr.task[i].thread = NULL;
        s_task_mgr.task[i].exec_path = NULL;
        // 任务结束回调函数放入注册表中，当任务结束时被调用
        // lua_pushlightuserdata(L, (void *)task_end_cb);
        // s_task_mgr.task[i].task_endcb_ref = luaL_ref(L, LUA_REGISTRYINDEX);
        // lua_pushlightuserdata(L, &s_task_mgr.task[i]);
        // s_task_mgr.task[i].task_endarg_ref = luaL_ref(L, LUA_REGISTRYINDEX);

        s_task_mgr.task[i].start_cb = task_start_cb;
        s_task_mgr.task[i].start_arg = &s_task_mgr.task[i];
        s_task_mgr.task[i].end_cb = task_end_cb;
        s_task_mgr.task[i].end_arg = &s_task_mgr.task[i];
        s_task_mgr.task[i].err_cb = task_err_cb;
        s_task_mgr.task[i].err_arg = &s_task_mgr.task[i];

        s_task_mgr.task[i].optimize = &s_task_optimize;
        s_task_mgr.task[i].first_hook = false;

        // snprintf(out_virtual_path, APP_OUTPUT_VIRTUAL_PATH_LEN, APP_OUTPUT_VIRTUAL_PATH "%d", i);
        // s_task_mgr.task[i].out_fp = fopen(out_virtual_path, "w+b");
        // safestd_add_specfd(s_task_mgr.task[i].out_fp);
    }

    mtx_unlock(&s_task_mutex);

    return &s_task_mgr;
}


// // 刷新任务状态，更新任务在执行过程中的运行与阻塞状态，系统线程进入阻塞时不会自动更新lua任务的状态为阻塞状态，只有调用本函数时才会更新
// void lc_task_refresh_status(uint16_t task_id)
// {
//     lc_task_context_t *task_context = &s_task_mgr.task[task_id];
//     int32_t status = -1;

//     mtx_lock(&s_task_mutex);
//     if (LC_TASK_STATE_RUN == task_context->status)
//     {
//         lm_thread_get_pthreads_status(task_context->thread->lth_id, &status);
//         if (PTHREAD_BLOCKED == status)
//         {
//             task_context->status = LC_TASK_STATE_BLOCK;
//         }
//     }
//     else if (LC_TASK_STATE_BLOCK == task_context->status)
//     {
//         lm_thread_get_pthreads_status(task_context->thread->lth_id, &status);
//         if (PTHREAD_RUNNING == status)
//         {
//             task_context->status = LC_TASK_STATE_RUN;
//         }
//     }
//     mtx_unlock(&s_task_mutex);
// }

// void lc_task_set_debug_mode(uint16_t task_id, uint16_t mode)
// {
//     s_task_mgr.task[task_id].optimize = mode;
// }

// uint16_t lc_task_get_debug_mode(uint16_t task_id)
// {
//     return s_task_mgr.task[task_id].optimize;
// }

int16_t lc_task_create(uint16_t task_id, int8_t *exec_path, lc_task_create_status_t status)
{
//    int16_t    rtn;
    int8_t    *file_path;
    lua_State *L = s_task_mgr.mgr_L;
    lc_task_context_t *task_ctx = &s_task_mgr.task[task_id];
//    int32_t    lth_id;
//    const int8_t *error_info;

    mtx_lock(&s_task_mutex);
    if (task_id >= CFG_TASK_MAX_NUM)
    {
        mtx_unlock(&s_task_mutex);
        syslog(LOG_ERR, "(Err: %d)Failed to create task%d.\n", RSLT_ERR_OUT_OF_RANGE, task_id);
        return RSLT_ERR_OUT_OF_RANGE;
        // return prompt_msg(RSLT_ERR_OUT_OF_RANGE, "Create task %d fail!\n", tesk_id);
    }
    if (LC_TASK_STATE_INIT == task_ctx->status)
    {
        mtx_unlock(&s_task_mutex);
        syslog(LOG_ERR, "(Err: %d)Failed to create task%d.\n", RSLT_ERR_TASK_REPEATED_INIT, task_id);
        return RSLT_ERR_TASK_REPEATED_INIT;
    }
    // if (LC_TASK_STATE_RUN == task_ctx->status || LC_TASK_STATE_BLOCK == task_ctx->status || LC_TASK_STATE_PRE_STOP == task_ctx->status)
    if (LC_TASK_STATE_RUN == task_ctx->status || LC_TASK_STATE_PRE_STOP == task_ctx->status)
    {
        mtx_unlock(&s_task_mutex);
        syslog(LOG_ERR, "(Err: %d)Failed to create task%d.\n", RSLT_ERR_TASK_RUNNING, task_id);
        return RSLT_ERR_TASK_RUNNING;
    }

    // 重置debug控制结构体
    lc_db_reset(task_id);


    // if (exec_path == NULL)
    // {
    //     file_path = default_execfile_path(task_id);
    //     if (file_path == NULL)
    //     {
    //         mtx_unlock(&s_task_mutex);
    //         syslog(LOG_ERR, "(Err: %d)Failed to create task%d.\n", RSLT_ERR_TASK_ENTRY_NOT_EXIST, task_id);
    //         return RSLT_ERR_TASK_ENTRY_NOT_EXIST;
    //     }
    // }
    // else
    // {
    //     file_path = exec_path;
    // }
    file_path = exec_path;

    // rtn = read_task_file_content(file_path, s_task_mgr.task[i].file);
    // if (rtn != RSLT_SUCCESS)
    // {
    //     return RSLT_SUCCESS;
    // }

    // 清除垃圾
//    lua_gc(L, LUA_GCCOLLECT, 0);

    // 清空栈
    lua_settop(L, 0);

    // 将当前任务的task_info放入注册表中，以便在lua钩子函数中使用
    lua_pushlightuserdata(L, &s_task_mgr.task[task_id]);
    lua_rawsetp(L, LUA_REGISTRYINDEX, &task_context_key);


    // 载入任务对应的lua文件并作为函数lm_thread_create的参数
    if (LC_TASK_CREATE_STATUS_RUN == status)
    {
        lua_pushcfunction(L, lm_thread_start);
    }
    else
    {
        lua_pushcfunction(L, lm_thread_create);
    }
    // rtn = luaL_loadfile(L, file_path);
    // if (rtn != LUA_OK)
    // {
    //     error_info = lua_tostring(L, -1);
    //     mtx_unlock(&s_task_mutex);
    //     switch (rtn)
    //     {
    //     case LUA_ERRSYNTAX:
    //         syslog(LOG_ERR, "(Err: %d)Failed to create task%d.Syntax error in file'%s': %s\n", \
    //                 RSLT_ERR_TASK_LOAD_FILE_FAIL, task_id, file_path, error_info);
    //         break;
    //     case LUA_ERRFILE:
    //         syslog(LOG_ERR, "(Err: %d)Failed to create task%d.File '%s' not found\n", \
    //                 RSLT_ERR_TASK_LOAD_FILE_FAIL, task_id, file_path);
    //         break;
    //     default :
    //         syslog(LOG_ERR, "(Err: %d)Failed to create task%d.Error loading file'%s': %s\n", \
    //                 RSLT_ERR_TASK_LOAD_FILE_FAIL, task_id, file_path, error_info);
    //         break;
    //     }
    //     return RSLT_ERR_TASK_LOAD_FILE_FAIL;
    // }
    lua_pushinteger(L, CFG_LUA_TASK_THREAD_STACK_SIZE);
    lua_pushinteger(L, CFG_LUA_TASK_THREAD_PRIORITY);
    // lua_pushinteger(L, CFG_LUA_TASK_THREAD_CPU);
    // lua_pushinteger(L, CFG_LUA_MAIN_L_FLAG);
    lua_pushstring(L, file_path);

    // 保存当前执行的主代码文件的名称
    if (task_ctx->exec_path != NULL)
    {
        free(task_ctx->exec_path);
        task_ctx->exec_path = NULL;
    }
    task_ctx->exec_path = (int8_t *)malloc(strlen(file_path) + 1);
    if (task_ctx->exec_path == NULL)
    {
        mtx_unlock(&s_task_mutex);
        syslog(LOG_ERR, "(Err: %d)Failed to create task%d.\n", RSLT_ERR_MALLOC_MEM, task_id);
        return RSLT_ERR_MALLOC_MEM;
    }
    strcpy(task_ctx->exec_path, file_path);

    // 执行函数
    if (lua_pcall(L, 3, 1, NULL) != LUA_OK)
    {
        mtx_unlock(&s_task_mutex);
        syslog(LOG_ERR, "(Err: %d)Failed to create task%d.Path: %s\n", RSLT_ERR_TASK_CREATE_FAIL, task_id, file_path);
        return RSLT_ERR_TASK_CREATE_FAIL;
    }
    // lth_id                               = lua_tointeger(L, -1);
    // task_ctx->thread = lm_thread_get_lthread(lth_id);

    // // 注册模块
    // luaL_openlibs(task_ctx->thread->L);

    if (LC_TASK_CREATE_STATUS_RUN == status)
    {
        task_ctx->status = LC_TASK_STATE_RUN;
    }
    else
    {
        task_ctx->status = LC_TASK_STATE_INIT;
    }

    mtx_unlock(&s_task_mutex);
    syslog(LOG_INFO, "Create task%d.Path: %s\n", task_id, file_path);
    if (LC_TASK_CREATE_STATUS_RUN == status)
    {
        syslog(LOG_INFO, "Run task%d.\n", task_id);
    }
    return RSLT_SUCCESS;
}

int16_t lc_task_start(uint16_t task_id)
{
    lua_State *L = s_task_mgr.mgr_L;
    lc_task_context_t *task_ctx = &s_task_mgr.task[task_id];

    mtx_lock(&s_task_mutex);
    if (task_id >= CFG_TASK_MAX_NUM)
    {
        mtx_unlock(&s_task_mutex);
        syslog(LOG_ERR, "(Err: %d)Failed to run task%d.\n", RSLT_ERR_OUT_OF_RANGE, task_id);
        return RSLT_ERR_OUT_OF_RANGE;
    }
    if (LC_TASK_STATE_STOP == task_ctx->status || LC_TASK_STATE_PRE_STOP == task_ctx->status)
    {
        mtx_unlock(&s_task_mutex);
        syslog(LOG_ERR, "(Err: %d)Failed to run task%d.\n", RSLT_ERR_TASK_NO_INIT, task_id);
        return RSLT_ERR_TASK_NO_INIT;
    }

    // 将函数与参数入栈
    lua_pushcfunction(L, lm_thread_resume);
    lua_pushinteger(L, task_ctx->thread->lth_id);

    // 执行函数
    if (lua_pcall(L, 1, 0, NULL) != LUA_OK)
    {
        mtx_unlock(&s_task_mutex);
        syslog(LOG_ERR, "(Err: %d)Failed to run task%d.\n", RSLT_ERR_LUA_FUNC_CALL_FAIL, task_id);
        return RSLT_ERR_LUA_FUNC_CALL_FAIL;
    }

    task_ctx->status = LC_TASK_STATE_RUN;

    mtx_unlock(&s_task_mutex);
    syslog(LOG_INFO, "Run task%d.\n", task_id);
    return RSLT_SUCCESS;
}

// int16_t lc_task_resume(uint16_t task_id)
// {
//     return lc_task_start(task_id);
// }

// int16_t lc_task_suspend(uint16_t task_id)
// {
//     lua_State *L = s_task_mgr.mgr_L;
//     lc_task_context_t *task_ctx = &s_task_mgr.task[task_id];

//     mtx_lock(&s_task_mutex);
//     if (task_id >= CFG_TASK_MAX_NUM)
//     {
//         mtx_unlock(&s_task_mutex);
//         syslog(LOG_ERR, "(Err: %d)Failed to suspend task%d.\n", RSLT_ERR_OUT_OF_RANGE, task_id);
//         return RSLT_ERR_OUT_OF_RANGE;
//     }
//     if (LC_TASK_STATE_STOP == task_ctx->status || LC_TASK_STATE_PRE_STOP == task_ctx->status)
//     {
//         mtx_unlock(&s_task_mutex);
//         syslog(LOG_ERR, "(Err: %d)Failed to suspend task%d.\n", RSLT_ERR_TASK_NO_INIT, task_id);
//         return RSLT_ERR_TASK_NO_INIT;
//     }

//     // 此处直接停止线程容易造成某些资源无法释放
//     // 将函数与参数入栈
//     lua_pushcfunction(L, lm_thread_suspend);
//     lua_pushinteger(L, task_ctx->thread->lth_id);

//     // 执行函数
//     if (lua_pcall(L, 1, 0, NULL) != LUA_OK)
//     {
//         mtx_unlock(&s_task_mutex);
//         syslog(LOG_ERR, "(Err: %d)Failed to suspend task%d.\n", RSLT_ERR_LUA_FUNC_CALL_FAIL, task_id);
//         return RSLT_ERR_LUA_FUNC_CALL_FAIL;
//     }

//     task_ctx->status = LC_TASK_STATE_SUSPEND;

//     mtx_unlock(&s_task_mutex);
//     syslog(LOG_INFO, "Suspend task%d.\n", task_id);
//     return RSLT_SUCCESS;
// }

int16_t lc_task_stop(uint16_t task_id)
{
    lua_State *L = s_task_mgr.mgr_L;
    lc_task_context_t *task_ctx = &s_task_mgr.task[task_id];

    mtx_lock(&s_task_mutex);
    if (task_id >= CFG_TASK_MAX_NUM)
    {
        mtx_unlock(&s_task_mutex);
        syslog(LOG_ERR, "(Err: %d)Failed to stop task%d.\n", RSLT_ERR_OUT_OF_RANGE, task_id);
        return RSLT_ERR_OUT_OF_RANGE;
    }

    if (LC_TASK_STATE_STOP == task_ctx->status)
    {
        mtx_unlock(&s_task_mutex);
        // syslog(LOG_INFO, "Task%d has stopped.\n", task_id);
        syslog(LOG_INFO, "Stop task%d.\n", task_id);
        return RSLT_SUCCESS;
    }
    else if (LC_TASK_STATE_PRE_STOP == task_ctx->status)
    {
        mtx_unlock(&s_task_mutex);
        // syslog(LOG_INFO, "Task%d is stopping.\n", task_id);
        syslog(LOG_INFO, "Stopping task%d.\n", task_id);
        return RSLT_SUCCESS;
    }
    else if (LC_TASK_STATE_INIT == task_ctx->status)
    {
        // 此处直接停止线程容易造成某些资源无法释放，但是对于未启动的任务，可以直接停止线程
        // 将函数与参数入栈
        lua_pushcfunction(L, lm_thread_stop);
        lua_pushinteger(L, task_ctx->thread->lth_id);

        // 执行函数
        if (lua_pcall(L, 1, 0, NULL) != LUA_OK)
        {
            mtx_unlock(&s_task_mutex);
            syslog(LOG_ERR, "(Err: %d)Failed to stop task%d.\n", RSLT_ERR_LUA_FUNC_CALL_FAIL, task_id);
            return RSLT_ERR_LUA_FUNC_CALL_FAIL;
        }

        task_ctx->status = LC_TASK_STATE_STOP;

        mtx_unlock(&s_task_mutex);
        syslog(LOG_INFO, "Stop task%d.\n", task_id);
        return RSLT_SUCCESS;
    }
    else
    {
        // task_ctx->status = LC_TASK_STATE_PRE_STOP;

        // 此处强制设置hook行触发，以便任务线程尽快停止
        // 任务正在运行则已确保task_ctx->thread->L没有被释放
        lc_db_set_hook_mod(task_ctx->db_ctrl, task_ctx->thread->L, LC_DB_HOOK_MOD_FULL, true, true);

        task_ctx->status = LC_TASK_STATE_PRE_STOP;

        mtx_unlock(&s_task_mutex);
        syslog(LOG_INFO, "Stopping task%d.\n", task_id);
        return RSLT_SUCCESS;
    }
}



int16_t lc_task_create_start_all(int8_t **exec_path_arr, uint16_t *progress)
{
    int16_t rtn;
    int16_t i;
    lc_task_context_t *task_ctx;

    // 提前判断是否有任务正在运行
    mtx_lock(&s_task_mutex);
    for (i = 0; i < CFG_TASK_MAX_NUM; i++)
    {
        task_ctx = &s_task_mgr.task[i];
        // if (LC_TASK_STATE_RUN == task_ctx->status || LC_TASK_STATE_BLOCK == task_ctx->status || LC_TASK_STATE_PRE_STOP == task_ctx->status)
        if (LC_TASK_STATE_RUN == task_ctx->status || LC_TASK_STATE_PRE_STOP == task_ctx->status)
        {
            mtx_unlock(&s_task_mutex);
            syslog(LOG_ERR, "(Err: %d)Failed to create task%d.\n", RSLT_ERR_TASK_RUNNING, i);
            return RSLT_ERR_TASK_RUNNING;
        }
    }
    mtx_unlock(&s_task_mutex);

    SET_PROGRESS(progress, 10);

    for (i = 0; i < CFG_TASK_MAX_NUM; i++)
    {
        rtn = lc_task_create(i, exec_path_arr[i], LC_TASK_CREATE_STATUS_SUSPEND);
        if (rtn != RSLT_SUCCESS)
        {
            // 失败则停止所有任务
            lc_task_stop_all(NULL);
            return rtn;
        }
        SET_PROGRESS(progress, 10 + 60 * (i + 1) / CFG_TASK_MAX_NUM);
    }

    for (i = 0; i < CFG_TASK_MAX_NUM; i++)
    {
        rtn = lc_task_start(i);
        if (rtn != RSLT_SUCCESS)
        {
            // 失败则停止所有任务
            lc_task_stop_all(NULL);
            return rtn;
        }
        SET_PROGRESS(progress, 70 + 30 * (i + 1) / CFG_TASK_MAX_NUM);
    }

    return RSLT_SUCCESS;
}

int16_t lc_task_stop_all(uint16_t *progress)
{
    int16_t rtn;
    int16_t i;

    syslog(LOG_INFO, "Request to stop all tasks.\n");

    SET_PROGRESS(progress, 10);
    for (i = 0; i < CFG_TASK_MAX_NUM; i++)
    {
        rtn = lc_task_stop(i);
        if (rtn != RSLT_SUCCESS)
        {
            return rtn;
        }

        SET_PROGRESS(progress, 10 + 90 * (i + 1) / CFG_TASK_MAX_NUM);
    }

    return RSLT_SUCCESS;
}

// // 设置任务尽快执行hook钩子函数
// int16_t lc_task_set_hook_immediate(lc_task_context_t *task_ctx)
// {
//     mtx_lock(&s_task_mutex);
//     if (LC_TASK_STATE_INIT == task_ctx->status || LC_TASK_STATE_RUN == task_ctx->status)
//     {
//         lc_db_set_hook_mod(task_ctx->db_ctrl, task_ctx->thread->L, LC_DB_HOOK_MOD_FULL, true, false);
//     }
//     mtx_unlock(&s_task_mutex);

//     return RSLT_SUCCESS;
// }

int16_t lc_task_set_optimize_debug()
{
    int16_t i;
    lc_task_context_t *task_ctx;
    uint8_t *optimize = s_task_mgr.task[0].optimize;

    if (*optimize != LC_OPTIMIZE_TYPE_DEBUG)
    {
        *optimize = LC_OPTIMIZE_TYPE_DEBUG;
        for (i = 0; i < CFG_TASK_MAX_NUM; i++)
        {
            task_ctx = &s_task_mgr.task[i];
            mtx_lock(&s_task_mutex);
            lc_db_reset(i);
            // if (LC_TASK_STATE_INIT == task_ctx->status || LC_TASK_STATE_RUN == task_ctx->status || LC_TASK_STATE_BLOCK == task_ctx->status)
            if (LC_TASK_STATE_INIT == task_ctx->status || LC_TASK_STATE_RUN == task_ctx->status)
            {
                lc_db_set_hook_mod(task_ctx->db_ctrl, task_ctx->thread->L, LC_DB_HOOK_MOD_FULL, true, false);
            }
            mtx_unlock(&s_task_mutex);
        }
    }
    syslog(LOG_INFO, "Set optimize debug.\n");

    return RSLT_SUCCESS;
}

int16_t lc_task_set_optimize_release()
{
    int16_t i;
    lc_task_context_t *task_ctx;
    uint8_t *optimize = s_task_mgr.task[0].optimize;

    if (*optimize != LC_OPTIMIZE_TYPE_RELEASE)
    {
        *optimize = LC_OPTIMIZE_TYPE_RELEASE;
        for (i = 0; i < CFG_TASK_MAX_NUM; i++)
        {
            task_ctx = &s_task_mgr.task[i];
            mtx_lock(&s_task_mutex);
            // if (LC_TASK_STATE_INIT == task_ctx->status || LC_TASK_STATE_RUN == task_ctx->status || LC_TASK_STATE_BLOCK == task_ctx->status)
            if (LC_TASK_STATE_INIT == task_ctx->status || LC_TASK_STATE_RUN == task_ctx->status)
            {
                lc_db_set_hook_mod(task_ctx->db_ctrl, task_ctx->thread->L, LC_DB_HOOK_MOD_FULL, true, false);
            }
            mtx_unlock(&s_task_mutex);

            // // 等待hook执行完毕，避免下次切换为debug时hook未执行完而导致数据混乱
            // lc_db_wait_hook_exit(task_ctx->db_ctrl);
        }
    }
    syslog(LOG_INFO, "Set optimize release.\n");

    return RSLT_SUCCESS;
}
