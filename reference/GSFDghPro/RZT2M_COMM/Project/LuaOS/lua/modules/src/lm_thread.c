#include "common.h"

#if CFG_LUA_USE_THREAD

#include "lm_thread.h"
#include "le_error.h"

// #include <unistd.h>
#include <stdlib.h>
#include <string.h>
// #include <assert.h>
#include "su_signal.h"
#include "su_errno.h"

#include "sp_pthread.h"

// #include <drivers/uart.h>
#include "su_console.h"
#include "su_sleep.h"

#include "lualib.h"
// #include "lc_task.h"
// #include "lc_debug.h"

#define TASK_BASE_NAME "LuaTask"

#define thread_status_RUNNING   1
#define thread_status_SUSPENDED 2


// List of Lua threads (this threads are created from Lua)
static struct list lua_threads;


#if 0
// Lis of all pthreads (this threads are created from Lua or from System)
extern struct list thread_list;
#endif

void lm_thread_init()
{
    list_init(&lua_threads, 1);
}

lm_thread_t *lm_thread_get_lthread(int lth_id)
{
    lm_thread_t *thread;
    int res = list_get(&lua_threads, lth_id, (void **)&thread);
    if (!res) 
    { 
        return thread;
    } 
    else 
    {
        return NULL;
    }
}

void thread_terminated(void *args) 
{
    lm_thread_t *thread;

    int *lth_id = (void *)args;
    int res = list_get(&lua_threads, *lth_id, (void **)&thread);
    if (!res) 
    {  
        // 调用结束回调函数
        task_context_base_t* task_ctx = thread->task_ctx;
        if (task_ctx->end_cb != NULL)
        {
            task_ctx->end_cb(task_ctx->end_arg);
        }
          
        // // 从父Lua环境中移除线程引用来释放子Lua环境
        // lua_lock(thread->PL);
        // if (thread->function_ref >= 0)
        // {
        //     luaL_unref(thread->PL, LUA_REGISTRYINDEX, thread->function_ref);
        // }
        // if (thread->thread_ref >= 0)
        // {
        //     luaL_unref(thread->PL, LUA_REGISTRYINDEX, thread->thread_ref);
        // }
        // lua_unlock(thread->PL);
        
        luaL_closelimitedstate(thread->L);

  
        list_remove(&lua_threads, *lth_id, 1);
    }

	// Delay a number of ticks for take the iddle
	// task an opportunity for free allocated memory
	// vTaskDelay(10);	
    _pthread_sleepms(10);
}

void *lm_thread_start_task(void *arg) 
{
    lm_thread_t *thread;
    int *lth_id;
    thread = (lm_thread_t *)arg;
    const char* error_msg;
    task_context_base_t* task_ctx = thread->task_ctx;
    
    //  lua_getglobal(thread->L, "print");
    //  if (lua_isfunction(thread->L, -1)) 
    //  {
    //      lua_pushstring(thread->L, "Hello, World2!"); 
    //      int ret = lua_pcall(thread->L, 1, 0, 0);
    //  }
    //  else
    //  {
    //     safestd_printf("err");
    //  }
    //  luaL_loadfile(thread->L, "/task/script0");

    if (task_ctx->start_cb != NULL)
    {
        task_ctx->start_cb(task_ctx->start_arg);
    }

    // if (*(task_ctx->optimize) == LC_OPTIMIZE_TYPE_DEBUG)
    // {
    //     // 设置钩子函数，以便debug模式下在lua程序进入点暂停
    //     // lua_sethook(thread->L, lc_db_hook_cb, LUA_MASKLINE, 0);
    //     lc_db_set_hook_mod(task_ctx->db_ctrl, thread->L, LC_DB_HOOK_MOD_FULL, false); 
    // }
    
    luaL_checktype(thread->L, 1, LUA_TFUNCTION);

    //////////////////////test start/////////////////////
    // lua_pushglobaltable(thread->L); // 全局环境入栈
    // int is_meta = lua_getmetatable(thread->L, -1);
    // if (is_meta)
    // {
    //     is_meta = 1;
    //     lua_pop(thread->L, 1); // 弹出元表
    // }
    // else
    // {
    //     is_meta = 0;
    // }
    // int ltype = lua_getfield(thread->L, -1, "__index");
    // if (ltype != LUA_TNONE)
    // {
    //     ltype = ltype;
    // }
    // lua_pop(thread->L, 1); //
    // ltype = lua_getfield(thread->L, -1, "print");
    // if (ltype != LUA_TNONE)
    // {
    //     ltype = ltype;
    // }
    // lua_pop(thread->L, 1); 

    // lua_pop(thread->L, 1); // 弹出全局环境        
    
    // lua_getglobal(thread->L, "print");
    // if (lua_type(thread->L, -1) != LUA_TFUNCTION) 
    // {
    //     // print不存在或不是函数
    //     lua_pop(thread->L, 1); // 弹出非函数的值
    //     // 处理错误（如加载基础库）
    // } 
    // else 
    // {
    //     lua_pop(thread->L, 1); // 弹出print函数
    // }
    //////////////////////test end/////////////////////
    
    lth_id = malloc(sizeof(int));
    *lth_id = thread->lth_id;
    pthread_cleanup_push(thread_terminated, lth_id);

    // int status = luaL_dostring(thread->L, "function average1(...) \n\
    //         local result = 0; \n\
    //         arg = { ... } \n\
    //         for k, v in pairs(arg) do \n\
    //             result = result + v; \n\
    //         end \n\
    //         num = #arg \n\
    //         return result / num; \n\
    //     end \n\
    //     k = 0 \n\
    //     while( true )       \n \
    //     do                  \n \
    //         k = k + 1 \n\
    //         print(average1(3, 3, 3, 4, 4, 4, 5, 5, 5)) \n\
    //         print(math.abs(-100))  \n\
    //     end                 \n \
    //     ");

    /*==============================Test==============================*/
    // TEST_IO_TOGGLE(2);
    /*============================Test end============================*/

    int status = lua_pcall(thread->L, 0, 0, 0);
    if (status != LUA_OK) 
    {
        error_msg = lua_tostring(thread->L, -1);
        if (strcmp(error_msg, INITIATIVE_TERM_THREAD_STR) != 0)
        {
            task_ctx = thread->task_ctx;
            if (task_ctx->err_cb != NULL)
            {
                task_ctx->err_cb(task_ctx->err_arg);
            }

            syslog(LOG_ERR, "(Err: %d)Error occurred: %s.\n", RSLT_ERR_LUA_FUNC_CALL_FAIL, error_msg);
        }

        // //////////////////////test start/////////////////////
        // const char* error_msg = lua_tostring(thread->L, -1);

        // lua_getglobal(thread->L, "print");
        // if (lua_type(thread->L, -1) != LUA_TFUNCTION) 
        // {
        //     // print不存在或不是函数
        //     lua_pop(thread->L, 1); // 弹出非函数的值
        //     // 处理错误（如加载基础库）
        // } 
        // else 
        // {
        //     lua_pop(thread->L, 1); // 弹出print函数
        // }
        // //////////////////////test end/////////////////////
        
        // int *tmp;
        // tmp = malloc(sizeof(int));
        // *tmp = status;
        // return tmp;
    }
    syslog(LOG_WARNING, "Task terminated.\n");

    /*==============================Test==============================*/
    // TEST_IO_TOGGLE(3);
    /*============================Test end============================*/
    
    return NULL;
}

static int lm_thread_suspend_pthreads(lua_State *L, int lth_id) 
{
    lm_thread_t *thread;
    int res, idx;
    
    if (lth_id) 
    {
        idx = lth_id;
    } 
    else 
    {
        idx = list_first(&lua_threads);
    }
    
    while (idx >= 0) 
    {
        res = list_get(&lua_threads, idx, (void **)&thread);
        if (res) 
        {
            return luaL_exception_msg(L, RSLT_ERR_LUA_EXEC_EXCEPTION, "thread mod: Nonexistent thread");
        }

        // If thread is created, suspend
        if (thread->pth_id) 
        {
            _pthread_suspend(thread->pth_id);

            // Update thread status
            thread->status = thread_status_SUSPENDED;
        }

        if (!lth_id) 
        {
            idx = list_next(&lua_threads, idx);
        } 
        else 
        {
            idx = -1;
        }
    }  
    
    return 0;
}

static int lm_thread_resume_pthreads(lua_State *L, int lth_id) 
{
    lm_thread_t *thread;
    int res, idx;
    
    if (lth_id) 
    {
        idx = lth_id;
    } 
    else 
    {
        idx = list_first(&lua_threads);
    }
    
    while (idx >= 0) 
    {
        res = list_get(&lua_threads, idx, (void **)&thread);
        if (res) 
        {
            return luaL_exception_msg(L, RSLT_ERR_LUA_EXEC_EXCEPTION, "thread mod: Nonexistent thread");
        }

        // If thread is created, suspend
        if (thread->pth_id) 
        {
            _pthread_resume(thread->pth_id);

            // Update thread status
            thread->status = thread_status_RUNNING;
        }

        if (!lth_id) 
        {
            idx = list_next(&lua_threads, idx);
        } 
        else 
        {
            idx = -1;
        }
    }  
    
    return 0;
}

static int lm_thread_stop_pthreads(lua_State *L, int lth_id) 
{
    lm_thread_t *thread;
    int res, idx;
    
    if (lth_id) 
    {
        idx = lth_id;
    } 
    else 
    {
        idx = list_first(&lua_threads);
    }
    
    while (idx >= 0) 
    {
        res = list_get(&lua_threads, idx, (void **)&thread);
        if (res) 
        {
            return luaL_exception_msg(L, RSLT_ERR_LUA_EXEC_EXCEPTION, "thread mod: Nonexistent thread");
        }

        // If thread is created, suspend
        if (thread->pth_id) 
        {
            _pthread_stop(thread->pth_id);

            // if (thread->function_ref >= 0)
            // {
            //     luaL_unref(L, LUA_REGISTRYINDEX, thread->function_ref);
            // }
            // if (thread->function_ref >= 0)
            // {
            //     luaL_unref(L, LUA_REGISTRYINDEX, thread->thread_ref);
            // }
            
            luaL_closelimitedstate(thread->L);

            list_remove(&lua_threads, idx, 1);
        }

        if (!lth_id) 
        {
            idx = list_next(&lua_threads, idx);
        } 
        else 
        {
            idx = -1;
        }
    }  
    
    //if (!lth_id) 
    //{
    //	#if CONFIG_LUA_RTOS_LUA_USE_PWM
    //    lua_getglobal(L, "pwm");
    //    lua_getfield(L, -1, "down");
    //    lua_remove(L, -2);
    //   lua_pcall(L, 0, 0, 0);
    //    #endif
    //}
    
	// Do a garbage collection
	//lua_lock(L);
	//luaC_fullgc(L, 1);
	//lua_unlock(L);

	// Delay a number of ticks for take the iddle
	// task an opportunity for free allocated memory
	//vTaskDelay(10);
	
    return 0;
}

// int lm_thread_get_pthreads_status(int lth_id, int *status)  
// {
//     lm_thread_t *thread;
//     int res, idx;
    
//     if (lth_id) 
//     {
//         idx = lth_id;
//     } 
//     else 
//     {
//         idx = list_first(&lua_threads);
//     }
    
//     while (idx >= 0) 
//     {
//         res = list_get(&lua_threads, idx, (void **)&thread);
//         if (res) 
//         {
//             return res;
//         }

//         // If thread is created, suspend
//         if (thread->pth_id) 
//         {
//             _pthread_get_status(thread->pth_id, status);

//             // // Update thread status
//             // thread->status = thread_status_SUSPENDED;
//         }

//         if (!lth_id) 
//         {
//             idx = list_next(&lua_threads, idx);
//         } 
//         else 
//         {
//             idx = -1;
//         }
//     }  
    
//     return 0;
// }


int lm_thread_list(lua_State *L) 
{
    lm_thread_t *thread;
    int idx;
    char status[5];
	uint8_t table = 0;
	uint8_t monitor = 0;

	// Check if user wants result as a table, or wants result
	// on the console
	if (lua_gettop(L) == 1) 
    {
		luaL_checktype(L, 1, LUA_TBOOLEAN);
		if (lua_toboolean(L, 1)) 
        {
			table = 1;
		}
	}

	// Check if user wants to monitor threads at regular intervals
	if (lua_gettop(L) == 2) 
    {
		luaL_checktype(L, 2, LUA_TBOOLEAN);
		if (lua_toboolean(L, 2)) 
        {
			monitor = 1;
		}
	}

	if (table && monitor) 
    {
        return luaL_exception_msg(L, RSLT_ERR_LUA_EXEC_EXCEPTION, "thread mod: Cannot monitor thread table");
	}


	if (monitor) 
    {
		console_clear();
		console_hide_cursor();
	}

monitor_loop:

	if (monitor) 
    {
		console_gotoxy(0,0);
		safestd_printf("Monitoring threads every 0.5 seconds\n\n");
	}

	if (!table) 
    {
		safestd_printf("-----------------------------------------------\n");
		safestd_printf("     |        |      |           STACK         \n");
		safestd_printf("THID | STATUS | CORE |   SIZE     FREE     USED\n");
		safestd_printf("-----------------------------------------------\n");
	} 
    else 
    {
		lua_createtable(L, 0, 0);
	}

	// For each Lua thread ...
	int i = 0;
	idx = list_first(&lua_threads);
	int stack, stack_free;

	while (idx >= 0) 
    {
		list_get(&lua_threads, idx, (void **)&thread);

		// Get status
		switch (thread->status) 
        {
			case thread_status_RUNNING: strcpy(status,"run"); break;
			case thread_status_SUSPENDED: strcpy(status,"susp"); break;
			default:
				strcpy(status,"");

		}

		stack = _pthread_stack(thread->pth_id);
		stack_free = _pthread_stack_free(thread->pth_id);

		if (!table) 
        {
			safestd_printf(
					"% 4d   %-6s   % 4d   % 6d   % 6d   % 6d   \n",
					idx, status,
					_pthread_core(thread->pth_id),
					stack,
					stack_free,
					stack - stack_free
			);
		} 
        else 
        {
			lua_pushinteger(L, i);

			lua_createtable(L, 0, 4);

			lua_pushinteger(L, idx);
	        lua_setfield (L, -2, "lth_id");

	        lua_pushstring(L, status);
	        lua_setfield (L, -2, "status");

	        lua_pushinteger(L, _pthread_core(thread->pth_id));
	        lua_setfield (L, -2, "core");

	        lua_pushinteger(L, _pthread_stack_free(thread->pth_id));
	        lua_setfield (L, -2, "stack");

	        lua_settable(L,-3);
		}

		idx = list_next(&lua_threads, idx);
		i++;
	}

#if 0
	// For each thread ...
	struct pthread *pthread;
	i = 0;
	idx = list_first(&thread_list);

	while (idx >= 0) 
    {
		list_get(&	, idx, (void **)&pthread);

		stack = _pthread_stack(pthread->pth_id);
		stack_free = _pthread_stack_free(pthread->pth_id);

		if (!table) 
        {
			safestd_printf(
					"% 4d   %-6s   % 4d   % 6d   % 6d   % 6d   \n",
					idx, status,
					_pthread_core(pthread->pth_id),
					stack,
					stack_free,
					stack - stack_free
			);
		} 
        else 
        {
			lua_pushinteger(L, i);

			lua_createtable(L, 0, 4);

			lua_pushinteger(L, idx);
	        lua_setfield (L, -2, "lth_id");

	        lua_pushstring(L, status);
	        lua_setfield (L, -2, "status");

	        lua_pushinteger(L, _pthread_core(pthread->pth_id));
	        lua_setfield (L, -2, "core");

	        lua_pushinteger(L, _pthread_stack_free(pthread->pth_id));
	        lua_setfield (L, -2, "stack");

	        lua_settable(L,-3);
		}

		idx = list_next(&lua_threads, idx);
		i++;
	}
#endif

	if (monitor) 
    {
		safestd_printf("\n\nPress q for exit");

		char press;

        
//		uart_read(CONSOLE_UART, &press, 1);
        while (fread(&press, 1, 1, stdin) != 1) 
        {
        }
		if ((press != 'q') && (press != 'Q')) 
        {
			usleep(500 * 1000);
			goto monitor_loop;
		} 
        else 
        {
			console_show_cursor();
			safestd_printf("\r\n");
		}
	}
    
    return table;
}

static int new_thread(lua_State* L, int run) 
{
    int rtn;
    lm_thread_t *thread;
//    lm_thread_t *thread_parent;
    pthread_attr_t attr;
	struct sched_param sched;
    int res, idx;
    pthread_t id;
    int retries;
//    int i;
    const char *error_info;

    // Get stack size, priotity and cpu affinity
    // int stack = luaL_optinteger(L, 2, CFG_LUA_TASK_THREAD_STACK_SIZE);
    // int priority = luaL_optinteger(L, 3, CFG_LUA_TASK_THREAD_PRIORITY);
    // int affinity = luaL_optinteger(L, 4, CFG_LUA_TASK_THREAD_CPU);
    // int mainL_flag = luaL_optinteger(L, 5, CFG_NON_LUA_MAIN_L_FLAG);
    // const char *file_path = luaL_optstring(L, 6, NULL);
    int stack = luaL_optinteger(L, 1, CFG_LUA_TASK_THREAD_STACK_SIZE);
    int priority = luaL_optinteger(L, 2, CFG_LUA_TASK_THREAD_PRIORITY);
    const char *file_path = luaL_optstring(L, 3, NULL);

    // Sanity checks
    if (stack < PTHREAD_STACK_MIN) 
    {
        return luaL_exception_msg(L, RSLT_ERR_LUA_EXEC_EXCEPTION, "thread mod: Illegal stack size");
    }

    if ((priority < CFG_LUA_TASK_THREAD_PRIORITY_MIN) || (priority > CFG_LUA_TASK_THREAD_PRIORITY_MAX)) 
    {
        return luaL_exception_msg(L, RSLT_ERR_LUA_EXEC_EXCEPTION, "thread mod: Illegal priority");
    }

    // if ((affinity < 0) || (affinity > 1)) 
    // {
    //     return luaL_exception_msg(L, RSLT_ERR_LUA_EXEC_EXCEPTION, "thread mod: Illegal CPU affinity");
    // }

    // TO DO
    // Something is wrong somewhere. We need to do this for now.
    // while (lua_gettop(L) > 1) 
    // {
    //     lua_remove(L, -1);
    // }

    // Allocate space for lm_thread info
    thread = (lm_thread_t *)malloc(sizeof(lm_thread_t));
    if (!thread) 
    {
        return luaL_exception_msg(L, RSLT_ERR_LUA_EXEC_EXCEPTION, "thread mod: Not enough memory");
    }

    thread->status = thread_status_SUSPENDED;
    // thread->end_cbfunc = NULL;
    // thread->end_cbarg = NULL;
    // thread->task_id = -1;
    // if (mainL_flag == CFG_LUA_MAIN_L_FLAG)
    {
        thread->PL = L;
        thread->L = luaL_newlimitedstate();
        if (thread->L == NULL)
        {
            free(thread);
            return luaL_exception_msg(L, RSLT_ERR_LUA_EXEC_EXCEPTION, "thread mod: Not enough memory");
        }
        // thread->function_ref = -1;
        // thread->thread_ref = -1;

        // // the end callback function is stored
        // lua_getglobal(L, THREAD_END_CBFUNC_REF);
        // if (lua_isinteger(L, -1))
        // {
        //     lua_rawgeti(L, LUA_REGISTRYINDEX, lua_tointeger(L, -1));
        //     thread->end_cbfunc = (thread_end_cb_t)lua_topointer(L, -1);
        //     lua_pop(L, 1);
        // }
        // lua_pop(L, 1);
        // lua_getglobal(L, THREAD_END_ARG_REF);
        // if (lua_isinteger(L, -1))
        // {
        //     lua_rawgeti(L, LUA_REGISTRYINDEX, lua_tointeger(L, -1));
        //     thread->end_cbarg = (void *)lua_topointer(L, -1);
        //     lua_pop(L, 1);
        // }
        // lua_pop(L, 1);

        // 从父Lua环境的注册表中获取task_context的指针
        lua_rawgetp(L, LUA_REGISTRYINDEX, &task_context_key);
        task_context_base_t* task_ctx = (task_context_base_t*)lua_touserdata(L, -1);
        lua_pop(L, 1);

        // 存储对应指针
        task_ctx->thread = thread;
        thread->task_ctx = task_ctx;

        // 将task_context存储到子Lua环境的注册表中
        lua_pushlightuserdata(thread->L, task_ctx);
        lua_rawsetp(thread->L, LUA_REGISTRYINDEX, &task_context_key);

        // // Set lua task id
        // thread->task_id = task_ctx->task_id;
        
        // 注册模块
        luaL_openlibs(thread->L);
        rtn = luaL_loadfile(thread->L, file_path);
        if (rtn != LUA_OK)
        {
            error_info = lua_tostring(thread->L, -1);
            switch (rtn)
            {
            case LUA_ERRSYNTAX:
                syslog(LOG_ERR, "(Err: %d)Syntax error in file'%s': %s\n", \
                        RSLT_ERR_TASK_LOAD_FILE_FAIL, file_path, error_info);
                break;
            case LUA_ERRFILE:
                syslog(LOG_ERR, "(Err: %d)File '%s' not found\n", \
                        RSLT_ERR_TASK_LOAD_FILE_FAIL, file_path);
                break;
            default :
                syslog(LOG_ERR, "(Err: %d)Error loading file'%s': %s\n", \
                        RSLT_ERR_TASK_LOAD_FILE_FAIL, file_path, error_info);
                break;
            }

            luaL_closelimitedstate(thread->L);
            free(thread);
            return luaL_error(L, "Error occurred");
        }
        // lua_pop(L, 1);
        // lua_xmove(L, thread->L, 1); // 无法直接移植到thread->L，运行报错

        //////////////////////test start/////////////////////
        // lua_pushglobaltable(thread->L); // 全局环境入栈
        // int is_meta = lua_getmetatable(thread->L, -1);
        // if (is_meta)
        // {
        //     is_meta = 1;
        //     lua_pop(thread->L, 1); // 弹出元表
        // }
        // else
        // {
        //     is_meta = 0;
        // }
        // int ltype = lua_getfield(thread->L, -1, "__index");
        // if (ltype != LUA_TNONE)
        // {
        //     ltype = ltype;
        // }
        // lua_pop(thread->L, 1); //
        // ltype = lua_getfield(thread->L, -1, "print");
        // if (ltype != LUA_TNONE)
        // {
        //     ltype = ltype;
        // }
        // lua_pop(thread->L, 1); 
        
        // lua_pop(thread->L, 1); // 弹出全局环境

        // lua_getglobal(thread->L, "print");
        // if (lua_type(thread->L, -1) != LUA_TFUNCTION) 
        // {
        //     // print不存在或不是函数
        //     lua_pop(thread->L, 1); // 弹出非函数的值
        //     // 处理错误（如加载基础库）
        // } 
        // else 
        // {
        //     lua_pop(thread->L, 1); // 弹出print函数
        // }
        //////////////////////test end/////////////////////
    }
    // else
    // {
    //     // 在lua代码中创建线程，固然方便，但这大大增加调试模块设计难度，目前舍弃
    //     // Check for argument is a function, and store it's reference
    //     luaL_checktype(L, 1, LUA_TFUNCTION);
    //     thread->function_ref = luaL_ref(L, LUA_REGISTRYINDEX);
        
    //     // Create a new state, move function to it and store thread reference
    //     thread->PL = L;
    //     thread->L = lua_newthread(L);
    //     thread->thread_ref = luaL_ref(L, LUA_REGISTRYINDEX);

    //     // Set lua task id
    //     i = list_first(&lua_threads);
    //     while (i >= 0) 
    //     {
    //         list_get(&lua_threads, i, (void **)&thread_parent);
    //         if (thread_parent->L == L) 
    //         {
    //             // thread->task_id = thread_parent->task_id;
    //             thread->task_ctx = thread_parent->task_ctx;
    //             break;
    //         }
            
    //         i = list_next(&lua_threads, i);
    //     }

    //     lua_rawgeti(L, LUA_REGISTRYINDEX, thread->function_ref);                
    //     lua_xmove(L, thread->L, 1);
    // }

    // // 添加线程执行信息到刚创建L的注册表中
    // lua_pushlightuserdata(thread->L, thread);
    // lua_setfield(thread->L, LUA_REGISTRYINDEX, THREAD_EXEC_INFO_REF);

    // Add lm_thread to list
    res = list_add(&lua_threads, thread, &idx);
    if (res) 
    {
        luaL_closelimitedstate(thread->L);
        free(thread);
        return luaL_exception_msg(L, RSLT_ERR_LUA_EXEC_EXCEPTION, "thread mod: Not enough memory");
    }

	// Init thread attributes
	pthread_attr_init(&attr);

    // Set thread name
    char *name = concat_str_int(TASK_BASE_NAME, thread->task_ctx->task_id);
    pthread_attr_setname(&attr, name);
    free(name);

	// Set stack size
    pthread_attr_setstacksize(&attr, stack);

    // Set priority
    sched.sched_priority = priority;
    pthread_attr_setschedparam(&attr, &sched);

    // // Set CPU
    // cpu_set_t cpu_set = 0;
    // pthread_attr_setaffinity_np(&attr, sizeof(cpu_set_t), &cpu_set);

    if (run)  
    {
        pthread_attr_setinitialstate(&attr, PTHREAD_INITIAL_STATE_RUN);
    } 
    else 
    {
        pthread_attr_setinitialstate(&attr, PTHREAD_INITIAL_STATE_SUSPEND);        
    }
    
    thread->lth_id = idx;
    
    retries = 0;

    
retry:  
    res = pthread_create(&id, &attr, lm_thread_start_task, thread);
    if (res) 
    {
        if ((res == ENOMEM) && (retries < 4)) 
        {
            lua_lock(L);
            luaC_checkGC(L);  /* stack grow uses memory */
            luaD_checkstack(L, LUA_MINSTACK);  /* ensure minimum stack size */
            lua_unlock(L);
            
            retries++;
            goto retry;
        }
        
        luaL_closelimitedstate(thread->L);
        list_remove(&lua_threads, idx, 1);

        return luaL_exception_msg(L, RSLT_ERR_LUA_EXEC_EXCEPTION, "thread mod: Cannot start thread");
    }

    // Update thread status
    thread->status = thread_status_RUNNING;
    
    // Store pthread id
    thread->pth_id = id;            

    // Return lm_thread id
    lua_pushinteger(L, idx);
    return 1;
}

// Create a new thread and run it
int lm_thread_start(lua_State* L) 
{
    return new_thread(L, 1);
}    

// Create a new thread in suspended mode
int lm_thread_create(lua_State* L) 
{
    return new_thread(L, 0);
}    

//static int lm_thread_sleep(lua_State* L) 
//{
//    int seconds;
//    
//    // Check argument (seconds)
//    seconds = luaL_checkinteger(L, 1);
//    
//    sleep(seconds);
//    
//    return 0;
//}
//
//static int lm_thread_sleepms(lua_State* L) 
//{
//    int milliseconds;
//    
//    // Check argument (seconds)
//    milliseconds = luaL_checkinteger(L, 1);
//    
//    usleep(milliseconds * 1000);
//    
//    return 0;
//}
//
//static int lm_thread_sleepus(lua_State* L) 
//{
//    int useconds;
//    
//    // Check argument (seconds)
//    useconds = luaL_checkinteger(L, 1);
//    
//    usleep(useconds);
//    
//    return 0;
//}

// Suspend all threads, or a specific thread
int lm_thread_suspend(lua_State* L) 
{
    return lm_thread_suspend_pthreads(L, luaL_optinteger(L, 1, 0));
}

// Resume all threads, or a specific thread
int lm_thread_resume(lua_State* L) 
{
    return lm_thread_resume_pthreads(L, luaL_optinteger(L, 1, 0));
}

// Stop all threads, or a specific thread
int lm_thread_stop(lua_State* L) 
{
    return lm_thread_stop_pthreads(L, luaL_optinteger(L, 1, 0));
}

//static int lm_thread_status(lua_State* L) 
//{
//    lm_thread_t *thread;
//    int res;
//    int lth_id;
//    
//    lth_id = luaL_checkinteger(L, 1);
//    
//    res = list_get(&lua_threads, lth_id, (void **)&thread);
//    if (res) 
//    {
//        lua_pushnil(L);
//        return 1;
//    }
//    
//    switch (thread->status) 
//    {
//        case thread_status_RUNNING:   lua_pushstring(L,"running"); break;
//        case thread_status_SUSPENDED: lua_pushstring(L,"suspended"); break;
//    }
//
//    return 1;
//}


// static const LUA_REG_TYPE thread[] = 
// {
//     // { LSTRKEY( "status"  ),			LFUNCVAL( lm_thread_status  ) },
//     // { LSTRKEY( "create"  ),			LFUNCVAL( lm_thread_create  ) },
//     // { LSTRKEY( "start"   ),			LFUNCVAL( lm_thread_start   ) },
//     // { LSTRKEY( "suspend" ),			LFUNCVAL( lm_thread_suspend ) },
//     // { LSTRKEY( "resume"  ),			LFUNCVAL( lm_thread_resume  ) },
//     // { LSTRKEY( "stop"    ),			LFUNCVAL( lm_thread_stop    ) },
//     // { LSTRKEY( "list"    ),			LFUNCVAL( lm_thread_list    ) },
//     { LSTRKEY( "sleep"   ),			LFUNCVAL( lm_thread_sleep   ) },
//     { LSTRKEY( "sleepms" ),			LFUNCVAL( lm_thread_sleepms ) },
//     { LSTRKEY( "sleepus" ),			LFUNCVAL( lm_thread_sleepus ) },
//     { LSTRKEY( "usleep"  ),			LFUNCVAL( lm_thread_sleepus ) },
// //	DRIVER_REGISTER_LUA_ERRORS(thread)
// 	{ LNILKEY, LNILVAL }
// };


int luaopen_thread(lua_State* L) 
{
    static bool is_init = false;
    if (!is_init)
    {
        list_init(&lua_threads, 1);
        is_init = true;
    }
	
#if !CFG_LUA_USE_ROTABLE
    luaL_newlib(L, thread);
    return 1;
#else
	return 0;
#endif
} 



// LE_MODULE_REGISTER(thread, thread, luaopen_thread);


// #include "lc_debug.h"
// #include "lc_task.h"

// static int luaB_nop (lua_State *L)
// {
//     return 0;
// }

// static int luaB_sleep_ms (lua_State *L)
// {
//     TickType_t record_tick;
//     int ms;
//     int elapsed_ms;

//     luaL_checknumber(L, 1);
//     ms = (int)lua_tonumber(L, 1);
//     if (ms < 0)
//     {
//         return 0;
//     }
//     else
//     {
//         record_tick = xTaskGetTickCount();

//         // 从注册表中获取task_context的指针
//         lua_rawgetp(L, LUA_REGISTRYINDEX, &task_context_key);
//         if (lua_isnil(L, -1)) 
//         {
//             luaL_error(L, "Task context not found in registry.");
//             return 0;
//         }
//         lc_task_context_t* task_ctx = (lc_task_context_t*)lua_touserdata(L, -1);
//         lua_pop(L, 1);

//         while (1)
//         {
//             if (*(task_ctx->optimize) == LC_OPTIMIZE_TYPE_DEBUG)
//             {
//                 // 此处设置钩子函数执行等级为FULL，并执行lua函数，以便在钩子函数中响应请求数据包等操作
//                 lc_db_hook_modified_en(task_ctx->db_ctrl);
//                 lc_db_set_hook_mod(task_ctx->db_ctrl, task_ctx->thread->L, LC_DB_HOOK_MOD_FULL, false); 

//                 // 执行一个空的Lua函数，以便触发钩子函数
//                 lua_pushcfunction(task_ctx->thread->L, luaB_nop);
//                 lua_pcall(task_ctx->thread->L, 0, 0, 0);
//             }

//             elapsed_ms = (int)(xTaskGetTickCount() - record_tick) * portTICK_PERIOD_MS;
//             if (elapsed_ms >= ms)
//             {
//                 break;
//             }
//             else if (ms - elapsed_ms > 10)
//             {
//                 vTaskDelay(pdMS_TO_TICKS(10));
//             }
//             else
//             {
//                 vTaskDelay(pdMS_TO_TICKS(ms - elapsed_ms));
//             }
//         }
//     }

//     return 0;
// }

// #include "le_global_reg.h"

// LE_GLOBAL_FUNC_REGISTER(sleep_ms, luaB_sleep_ms);



#endif
