#include "common.h"

//#include "esp_err.h"
// #include "iardef_attr.h"

#include "lua.h"
#include "lm_thread.h"

#include "su_errno.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "su_mutex.h"
//#include <system/utils/queue.h>
#include "su_panic.h"
#include "sp_pthread.h"
#include "sa_freertos.h"

#include "lauxlib.h"

struct list key_list;
struct list mutex_list;
struct list thread_list;

struct mtx once_mtx;
struct mtx cond_mtx;
static struct mtx s_pthread_mtx;

struct pthreadTaskArg 
{
    void *(*pthread_function) (void *);
    void *args;
    int id;
    int initial_state;
    int stack;
};

void pthreadTask(void *task_arguments);
void prvCheckTasksWaitingTermination( void );

#define PTHREAD_BASE_NAME "pthread"

void _pthread_init() 
{
    // Create mutexes
    mtx_init(&once_mtx, NULL, MUTEX_TYPE_BINARY, 0);
    mtx_init(&cond_mtx, NULL, MUTEX_TYPE_BINARY, 0);
    mtx_init(&s_pthread_mtx, NULL, MUTEX_TYPE_RECURSIVE, 0);
    
    // Init lists
    list_init(&thread_list, 1);
    list_init(&mutex_list, 1);
    list_init(&key_list, 1);
}

int _pthread_create(pthread_t *id, const char *name, int priority, int stacksize, int cpu, int initial_state,
                    void *(*start_routine)(void *), void *args) 
{
    xTaskHandle xCreatedTask;              // Related task
    struct pthreadTaskArg *taskArgs;
    BaseType_t res;
    struct pthread *thread;
    struct pthread *parent_thread;
    int current_thread, i;
    
    // Set pthread arguments for creation
    taskArgs = (struct pthreadTaskArg *)malloc(sizeof(struct pthreadTaskArg));
    if (!taskArgs)
    {
        errno = EAGAIN;
        return EAGAIN;
    }
                
    taskArgs->pthread_function = start_routine;
    taskArgs->args = args;
    taskArgs->initial_state = initial_state;
    
    // Create thread structure
    thread = (struct pthread *)malloc(sizeof(struct pthread));
    if (!thread)
    {
        free(taskArgs);
        errno = EAGAIN;
        return EAGAIN;
    }

    // 初始化
    thread->is_running = false;
    
    for(i=0; i < PTHREAD_NSIG; i++)
    {
        thread->signals[i] = SIG_DFL;
    }

    current_thread = pthread_self();
    if (current_thread > 0)
    {
        // Get parent thread
        res = list_get(&thread_list, current_thread, (void **)&parent_thread);
        if (res)
        {
            free(taskArgs);
            errno = EAGAIN;
            return EAGAIN;
        }
        
        // Copy signals to new thread
//        bcopy(parent_thread->signals, thread->signals, sizeof(sig_t) * PTHREAD_NSIG);
        memcpy(thread->signals, parent_thread->signals, sizeof(sig_t) * PTHREAD_NSIG);
    }
    
    list_init(&thread->join_list, 1);
    list_init(&thread->clean_list, 1);
    
    mtx_init(&thread->init_mtx, NULL, MUTEX_TYPE_BINARY, 0);

    // Add to the thread list
    res = list_add(&thread_list, thread, id);
    if (res)
    {
        free(taskArgs);
        free(thread);
        errno = EAGAIN;
        return EAGAIN;
    }

    taskArgs->id = *id;
    taskArgs->stack = stacksize;
    thread->pth_id = *id;
    thread->task_args = taskArgs;

    //Clear the list of terminated threads here when idle threads cannot be executed
    prvCheckTasksWaitingTermination();
    
    // This is the parent thread. After the creation of the new task related to new thread
    // we need to wait for the initialization of critical information that is provided by
    // new thread:
    //
    // * Allocate Lua RTOS specific TCB parts, using local storage pointer assigned to pthreads
    // * CPU core id when thread is running
    // * The thread id, stored in Lua RTOS specific TCB parts
    // * The Lua state, stored in Lua RTOS specific TCB parts
    //
    // This is done by pthreadTask function, who releases the lock when this information is set
    mtx_lock(&thread->init_mtx);

    // Create related task
//    if (cpu == PTHREAD_NO_AFFINITY)
//    {
//        res = xTaskCreate(pthreadTask, "lm_thread", stacksize, taskArgs, priority, &xCreatedTask);
//    }
//    else
//    {
//        res = xTaskCreatePinnedToCore(&pthreadTask, "lm_thread", stacksize, taskArgs,priority, &xCreatedTask, cpu);
//    }

    // 如果name为NULL，使用默认名称
    if (name == NULL)
    {
        char *name_temp = concat_str_int(PTHREAD_BASE_NAME, *id);
        res = xTaskCreate(pthreadTask, name_temp, stacksize, taskArgs, priority, &xCreatedTask);
        free(name_temp);
    }
    else
    {
        res = xTaskCreate(pthreadTask, name, stacksize, taskArgs, priority, &xCreatedTask);
    }

    if (res != pdPASS)
    {
        // Remove from thread list
        list_remove(&thread_list,*id, 1);
        free(taskArgs);
        free(thread);

        if (res == errCOULD_NOT_ALLOCATE_REQUIRED_MEMORY)
        {
            errno = ENOMEM;
            return ENOMEM;
        }
        else
        {
            errno = EAGAIN;
            return EAGAIN;
        }
    }

    // Wait for the initialization of Lua RTOS specific TCB parts
    mtx_lock(&thread->init_mtx);
    
    thread->task = xCreatedTask;
    thread->is_running = true;

    return 0;
}

int _pthread_join(pthread_t id) 
{
    struct pthread_join *join;
    struct pthread *thread;
    int idx;
    int res;
    char c;

    mtx_lock(&s_pthread_mtx);

    // Get thread
    res = list_get(&thread_list, id, (void **)&thread);
    if (res)
    {
        mtx_unlock(&s_pthread_mtx);
        errno = res;
        return res;
    }

    if (!thread->is_running)
    {
        mtx_unlock(&s_pthread_mtx);
        errno = ESRCH;
        return ESRCH;
    }
    
    // Create join structure
    join = (struct pthread_join *)malloc(sizeof(struct pthread_join));
    if (!join)
    {
        mtx_unlock(&s_pthread_mtx);
        errno = ESRCH;
        return ESRCH;
    }
    
    // Create a queue
    join->queue = xQueueCreate(1, sizeof(char));
    if (join->queue == 0)
    {
        free(join);
        mtx_unlock(&s_pthread_mtx);
        errno = ESRCH;
        return ESRCH;            
    }

    // Add join to the join list
    res = list_add(&thread->join_list, join, &idx); 
    if (res)
    {
        vQueueDelete(join->queue);
        free(join);
        mtx_unlock(&s_pthread_mtx);
        errno = ESRCH;
        return ESRCH;
    }
    mtx_unlock(&s_pthread_mtx);
    
    // Wait
    xQueueReceive(join->queue,&c,portMAX_DELAY);
        
    return 0;
} 

static int _pthread_terminate(pthread_t id) 
{
    int res;
    struct pthread *thread;
    struct pthread_join *join;   		  // Current join
    struct pthread_clean *clean; 	  	  // Current clean
    char c = '1';
    int index;
    xTaskHandle task_handle;
    xTaskHandle cur_task;
    struct mtx *ltask_mtx;

    // 如果id为0，表示结束当前线程
    if (id == 0)
    {
        // 获取当前线程id
        id = pthread_self();
        if (id == 0)
        {
            // 仍然为0，说明当前线程没有被注册为pthread，直接删除任务即可
            vTaskDelete(NULL);
            return 0;
        }
    }
    
    mtx_lock(&s_pthread_mtx);

    // Get thread
    res = list_get(&thread_list, id, (void **)&thread);
    if (res)
    {
        mtx_unlock(&s_pthread_mtx);
        errno = res;
        return res;
    }
    
    if (!thread->is_running)
    {
        mtx_unlock(&s_pthread_mtx);
        errno = ESRCH;
        return ESRCH;
    }

    task_handle = thread->task;
    lua_rtos_tcb_t *lua_rtos_tcb = pvTaskGetThreadLocalStoragePointer(task_handle, CFG_THREAD_LOCAL_POINTER_ID);
    ltask_mtx = lua_rtos_tcb->ltask_mtx;

    mtx_unlock(&s_pthread_mtx);

    
    // 获取外层锁，避免多个信号量相互等待，造成死锁
    if (ltask_mtx != NULL)
    {
        mtx_lock(ltask_mtx);
    }
    mtx_lock(&s_pthread_mtx);

    // 再次获取线程，避免在线程运行过程中被删除
    res = list_get(&thread_list, id, (void **)&thread);
    if (res)
    {
        mtx_unlock(&s_pthread_mtx);
        errno = res;
        return res;
    }

    // Inform from thread end to joined threads
    index = list_first(&thread->join_list);
    while (index >= 0)
    {
        list_get(&thread->join_list, index, (void **)&join);
        xQueueSend(join->queue, &c, portMAX_DELAY);
        
        index = list_next(&thread->join_list, index);
    }

    // Execute clean list
    index = list_first(&thread->clean_list);
    while (index >= 0)
    {
        list_get(&thread->clean_list, index, (void **)&clean);
        if (clean->clean)
        {
            (*clean->clean)(clean->args);
            free(clean->args);
        }
        
        index = list_next(&thread->clean_list, index);
    }

	free(lua_rtos_tcb);
    free(thread->task_args);

    // Free join list
    list_destroy(&thread->join_list, 1);
    // Free clean list
    list_destroy(&thread->clean_list, 1);
    mtx_destroy(&thread->init_mtx);  
    // Remove thread
    list_remove(&thread_list, id, 1);
    
    mtx_unlock(&s_pthread_mtx);
    if (ltask_mtx != NULL)
    {
        mtx_unlock(ltask_mtx);
    }

    // destroy tls
    iar_tls_thread_destroy(task_handle);

    // 判断是否是自我删除
    cur_task = xTaskGetCurrentTaskHandle();
    if (task_handle == NULL || task_handle == cur_task)
    {
        vTaskDelete(NULL);
    }
    else
    {
        vTaskDelete(task_handle);
    }

    return 0;
}

// int _pthread_free(pthread_t id)
// {
//     struct pthread *thread;
//     int res;
    
//     // 这里释放所有公共的信号量，不是很合理
//     _pthread_mutex_free();
    
//     // Get thread
//     res = list_get(&thread_list, id, (void **)&thread);
//     if (res)
//     {
//         errno = res;
//         return res;
//     }

//     // Free join list
//     list_destroy(&thread->join_list, 1);

//     // Free clean list
//     list_destroy(&thread->clean_list, 1);
    
//     mtx_destroy(&thread->init_mtx);    
    
//     // Remove thread
//     list_remove(&thread_list, id, 1);
    
//     return 0;
// }

sig_t _pthread_signal(int s, sig_t h) 
{
    int res;
    struct pthread *thread; // Current thread
    sig_t prev_h;           // Previous handler
    
    if (s > PTHREAD_NSIG)
    {
        errno = EINVAL;
        return SIG_ERR;
    }  
    
    mtx_lock(&s_pthread_mtx);
    // Get thread
    res = list_get(&thread_list, pthread_self(), (void **)&thread);
    if (res)
    {
        mtx_unlock(&s_pthread_mtx);
        errno = res;
        return NULL;
    }

    if (!thread->is_running)
    {
        mtx_unlock(&s_pthread_mtx);
        errno = ESRCH;
        return NULL;
    }

    // Add handler
    prev_h = thread->signals[s];
    thread->signals[s] = h;

    mtx_unlock(&s_pthread_mtx);
    return prev_h;
}

void MA_IRAM _pthread_queue_signal(int s) 
{
    struct pthread *thread; // Current thread
    int index;
    
    mtx_lock(&s_pthread_mtx);
    index = list_first(&thread_list);
    while (index >= 0)
    {

        list_get(&thread_list, index, (void **)&thread);
        
        if (thread->pth_id == 1 && thread->is_running)
        {
            if ((thread->signals[s] != SIG_DFL) && (thread->signals[s] != SIG_IGN))
            {
            	thread->signals[s](s);
            }         
        }
        
        index = list_next(&thread_list, index);
    }
    mtx_unlock(&s_pthread_mtx);
}

int MA_IRAM _pthread_has_signal(int s) 
{
    struct pthread *thread; // Current thread
    int index;
    
    mtx_lock(&s_pthread_mtx);
    index = list_first(&thread_list);
    while (index >= 0)
    {
        list_get(&thread_list, index, (void **)&thread);
        
        if (thread->pth_id == 1 && thread->is_running)
        {
            if ((thread->signals[s] != SIG_DFL) && (thread->signals[s] != SIG_IGN))
            {
                mtx_unlock(&s_pthread_mtx);
                return 1;
            }
        }
        
        index = list_next(&thread_list, index);
    }    

    mtx_unlock(&s_pthread_mtx);
    return 0;
}

int _pthread_stop(pthread_t id) 
{
    // struct pthread *thread;
    // int res;

    // // Execute clean list
    // index = list_first(&thread->clean_list);
    // while (index >= 0)
    // {
    //     list_get(&thread->clean_list, index, (void **)&clean);
         
    //     if (clean->clean)
    //     {
    //         (*clean->clean)(clean->args);
    //         free(clean->args);
    //     }
        
    //     index = list_next(&thread->clean_list, index);
    // }

    // lua_rtos_tcb_t *lua_rtos_tcb = pvTaskGetThreadLocalStoragePointer(thread->task, CFG_THREAD_LOCAL_POINTER_ID);
	// free(lua_rtos_tcb);

    // // Stop
    // vTaskDelete(thread->task);
    
    // return 0;

    return _pthread_terminate(id);
}

int _pthread_core(pthread_t id) 
{
    struct pthread *thread;
    int res;
    int core;

    mtx_lock(&s_pthread_mtx);
    // Get thread
    res = list_get(&thread_list, id, (void **)&thread);
    if (res)
    {
        mtx_unlock(&s_pthread_mtx);
        errno = res;
        return res;
    }
    
    if (!thread->is_running)
    {
        mtx_unlock(&s_pthread_mtx);
        errno = ESRCH;
        return ESRCH;
    }

    core = (int)uxGetCoreID(thread->task);

    mtx_unlock(&s_pthread_mtx);
    return core;
}

int _pthread_stack(pthread_t id) 
{
    struct pthread *thread;
    int res;
    int stack;

    mtx_lock(&s_pthread_mtx);
    // Get thread
    res = list_get(&thread_list, id, (void **)&thread);
    if (res)
    {
        mtx_unlock(&s_pthread_mtx);
        errno = res;
        return res;
    }
        
    if (!thread->is_running)
    {
        mtx_unlock(&s_pthread_mtx);
        errno = ESRCH;
        return ESRCH;
    }

    stack = (int)uxGetStack(thread->task);

    mtx_unlock(&s_pthread_mtx);
    return stack;
}

int _pthread_stack_free(pthread_t id) 
{
    struct pthread *thread;
    int res;
    int stack;

    mtx_lock(&s_pthread_mtx);
    // Get thread
    res = list_get(&thread_list, id, (void **)&thread);
    if (res)
    {
        mtx_unlock(&s_pthread_mtx);
        errno = res;
        return res;
    }
  
    if (!thread->is_running)
    {
        mtx_unlock(&s_pthread_mtx);
        errno = ESRCH;
        return ESRCH;
    }

    stack = (int)uxTaskGetStackHighWaterMark(thread->task);

    mtx_unlock(&s_pthread_mtx);
    return stack;
}

int _pthread_suspend(pthread_t id) 
{
    struct pthread *thread;
    int res;
    
    // 如果id为0，表示挂起当前线程
    if (id == 0)
    {        
        // 获取当前线程id
        id = pthread_self();
        if (id == 0)
        {
            // 仍然为0，说明当前线程没有被注册为pthread，直接挂起任务即可
            vTaskSuspend(NULL);
            return 0;
        }
    }

    mtx_lock(&s_pthread_mtx);
    // Get thread
    res = list_get(&thread_list, id, (void **)&thread);
    if (res)
    {
        mtx_unlock(&s_pthread_mtx);
        errno = res;
        return res;
    }
  
    if (!thread->is_running)
    {
        mtx_unlock(&s_pthread_mtx);
        errno = ESRCH;
        return ESRCH;
    }
    
    // Suspend
    vTaskSuspend(thread->task);
    
    mtx_unlock(&s_pthread_mtx);
    return 0;
}

int _pthread_resume(pthread_t id) 
{
    struct pthread *thread;
    int res;

    mtx_lock(&s_pthread_mtx);
    // Get thread
    res = list_get(&thread_list, id, (void **)&thread);
    if (res)
    {
        mtx_unlock(&s_pthread_mtx);
        errno = res;
        return res;
    }

    if (!thread->is_running)
    {
        mtx_unlock(&s_pthread_mtx);
        errno = ESRCH;
        return ESRCH;
    }

    // Resume
    vTaskResume(thread->task);

    mtx_unlock(&s_pthread_mtx);
    return 0;
}

int _pthread_get_status(pthread_t id, int *status)
{
    struct pthread *thread;
    int res;
    TaskStatus_t xTaskInfo;

    mtx_lock(&s_pthread_mtx);
    res = list_get(&thread_list, id, (void **)&thread);
    if (res)
    {
        mtx_unlock(&s_pthread_mtx);
        errno = res;
        return res;
    }
        
    if (!thread->is_running)
    {
        mtx_unlock(&s_pthread_mtx);
        errno = ESRCH;
        return ESRCH;
    }

    // 获取任务信息
    vTaskGetInfo(thread->task, &xTaskInfo, pdFALSE, eInvalid);
    // 从结构体中提取状态
    eTaskState eState = xTaskInfo.eCurrentState;
    switch (eState)
    {
        case eRunning:
            *status = PTHREAD_RUNNING;
            break;
        case eReady:
            *status = PTHREAD_READY;
            break;
        case eBlocked:
            *status = PTHREAD_BLOCKED;
            break;
        case eSuspended:
            *status = PTHREAD_SUSPENDED;
            break;
        case eDeleted:
            *status = PTHREAD_DELETED;
            break;
        default:
            *status = PTHREAD_INVALID;
            break;
    }

    mtx_unlock(&s_pthread_mtx);
    return 0;
}

void   _pthread_sleepms(int ms)
{
    vTaskDelay(pdMS_TO_TICKS(ms));
}

unsigned int _pthread_gettick()
{
    return (unsigned int)xTaskGetTickCount();
}

//// This is the callback function for free Lua RTOS specific TCB parts
//static void pthreadLocaleStoragePointerCallback(int index, void* data)
//{
//	if (index == CFG_THREAD_LOCAL_POINTER_ID)
//	{
//		free(data);
//	}
//}

void pthreadTask(void *taskArgs) 
{
    struct pthreadTaskArg *args; 		  // Task arguments
    // struct pthread_join *join;   		  // Current join
    // struct pthread_clean *clean; 	  	  // Current clean
    struct pthread *thread;      		  // Current thread
	lua_rtos_tcb_t *lua_rtos_tcb;         // Lua RTOS specific TCB parts
	
    // char c = '1';
    // int index;

    // Init tls
    iar_tls_thread_init(NULL);

    // This is the new thread
    args = (struct pthreadTaskArg *)taskArgs;
	

	// Allocate and init Lua RTOS specific TCB parts, and store into a FreeRTOS
	// local storage pointer
	lua_rtos_tcb = (lua_rtos_tcb_t *)calloc(1, sizeof(lua_rtos_tcb_t));
	if (!lua_rtos_tcb)
    {
		// abort();
        panic("Panic: Failed to create object lua_rtos_tcb_t!");
	}
    lua_rtos_tcb->luataskid = -1;
		
	// vTaskSetThreadLocalStoragePointerAndDelCallback(NULL, CFG_THREAD_LOCAL_POINTER_ID, (void *)lua_rtos_tcb, pthreadLocaleStoragePointerCallback);
    vTaskSetThreadLocalStoragePointer(NULL, CFG_THREAD_LOCAL_POINTER_ID, (void *)lua_rtos_tcb);

	// Store CPU core id when thread is running
//	uxSetCoreID(xPortGetCoreID());
	uxSetCoreID(0);

	// Store stack size
	uxSetStack(args->stack);

    // Set thread id
    uxSetThreadId(args->id);

    // CFG_LUA_USE_THREAD
	if (lm_thread_start_task == args->pthread_function && args->args)
    {
		// Set Lua context into TCB
        lm_thread_t *lth_p;
        lth_p = (lm_thread_t *)args->args;
        lua_rtos_tcb->ltask_mtx = lth_p->task_ctx->task_mtx;
		uxSetLuaState(lth_p->L);
		uxSetLuaTaskId(lth_p->task_ctx->task_id);
	}
		
    // Get thread
    list_get(&thread_list, args->id, (void **)&thread);
    // thread->task = xTaskGetCurrentTaskHandle();

	// Lua RTOS specific TCB parts are set, parent thread can continue
    mtx_unlock(&thread->init_mtx);
    
    if (args->initial_state == PTHREAD_INITIAL_STATE_SUSPEND)
    {
        vTaskSuspend(NULL);
    }
    
    // Call start function
    args->pthread_function(args->args);
// //     int *status = args->pthread_function(args->args);
// //      // 若代码运行到此处挂起，其他线程结束本线程将造成内存泄漏
// // #if CFG_LUA_USE_THREAD
// //     if (status)
// //      {
// //         if (*status != LUA_OK)
// //         {
// //             lm_thread_t *lth_p;
// //             lth_p = (lm_thread_t *)args->args;

// //             const char *msg = lua_tostring(lth_p->L, -1);
// //             lua_writestringerror("%s\n", msg);
// //             lua_pop(lth_p->L, 1);
// //         }

// //         free(status);
// //     }
// // #else
// // 		(void)status;
// // #endif
//     // Inform from thread end to joined threads
//     index = list_first(&thread->join_list);
//     while (index >= 0)
//     {
//         list_get(&thread->join_list, index, (void **)&join);
                
//         xQueueSend(join->queue,&c, portMAX_DELAY);
        
//         index = list_next(&thread->join_list, index);
//     }

//     // Execute clean list
//     index = list_first(&thread->clean_list);
//     while (index >= 0)
//    {
//         list_get(&thread->clean_list, index, (void **)&clean);
         
//         if (clean->clean)
//         {
//             (*clean->clean)(clean->args);
//             free(clean->args);
//         }
        
//         index = list_next(&thread->clean_list, index);
//     }
    
//     // Free thread structures
//     _pthread_free(args->id);

//     // Free args
// 	free(taskArgs);

//     // lua_rtos_tcb = pvTaskGetThreadLocalStoragePointer(NULL, CFG_THREAD_LOCAL_POINTER_ID);
// 	free(lua_rtos_tcb);

//     // End related task
//     vTaskDelete(NULL);
    _pthread_terminate(args->id);
}

int pthread_cancel(pthread_t thread) 
{
	return 0;
}

//esp_err_t esp_pthread_init(void)
//{
//    return ESP_OK;
//}


