#ifndef __LM_THREAD_H__
#define __LM_THREAD_H__

#include "lm_common.h"

#include "sp_pthread.h"

// #define THREAD_END_CBFUNC_REF   "__TH_ENDCB"
// #define THREAD_END_ARG_REF      "__TH_ENDARG"
// #define THREAD_EXEC_INFO_REF    "__TH_EXEC_INFO"
// #define THREAD_TASK_INFO_REF    "__TH_TASK_INFO"


#define INITIATIVE_TERM_THREAD_STR     "Initiative termination"

// struct lc_task_context;
struct lm_thread;

typedef void (*task_thread_cb_t)(void *);

#define TASK_CONTEXT_BASE_DEF \
    short task_id; \
    struct mtx *task_mtx; \
    struct lm_thread *thread; \
    task_thread_cb_t start_cb; \
    void *start_arg; \
    task_thread_cb_t end_cb; \
    void *end_arg; \
    task_thread_cb_t err_cb; \
    void *err_arg; \
    // FILE *out_fp; // 暂移除，以减少同时打开文件的数量，否则文件描述符耗尽（默认最多同时打开8个）打开文件失败

typedef struct {
    TASK_CONTEXT_BASE_DEF
} task_context_base_t;

typedef struct lm_thread {
    lua_State *PL; // Parent thread
    lua_State *L;  // Thread state
    // int function_ref;
    // int thread_ref;
    int status;
    int lth_id; // 运行lua任务的线程id号
    pthread_t pth_id; // POSIX Thread的线程id号
    // int task_id; // 任务id号

    task_context_base_t *task_ctx; // 任务管理器指针;
} lm_thread_t;


void lm_thread_init();
void *lm_thread_start_task(void *arg);
lm_thread_t *lm_thread_get_lthread(int lth_id);
int lm_thread_get_pthreads_status(int lth_id, int *status);
int lm_thread_list(lua_State *L);
int lm_thread_start(lua_State* L);
int lm_thread_create(lua_State* L);
int lm_thread_suspend(lua_State* L);
int lm_thread_resume(lua_State* L);
int lm_thread_stop(lua_State* L);

#endif	/* LUA_THREAD_H */

