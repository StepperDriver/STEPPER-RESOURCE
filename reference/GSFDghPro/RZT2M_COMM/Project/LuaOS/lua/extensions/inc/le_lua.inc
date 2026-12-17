#include "sp_pthread.h"
#include "le_linenoise.h"
#include "le_shell.h"
#include "le_cache.h"
#include "le_conf.h"

#include <limits.h>

//#include <unistd.h>
#include "su_status.h"
#include "su_debug.h"

#include "sp_pthread.h"
#include "lstate.h"

static int dofile (lua_State *L, const char *name);

extern int threadInited;

static int  report (lua_State *L, int status);
static void l_message (const char *pname, const char *msg);
static void doREPL (lua_State *L);

#if LUA_USE_LUA_LOCK

// pthread_mutex_t lua_mutex;


// void LuaLockInit(lua_State *L) 
// {
//     pthread_mutexattr_t attr;

//     pthread_mutexattr_init(&attr);
//     pthread_mutexattr_settype(&attr, PTHREAD_MUTEX_RECURSIVE);

//     pthread_mutex_init((pthread_mutex_t *)&(L->mutex_idx), &attr);
// }

// void LuaLockDestory(lua_State *L) 
// {
//     pthread_mutex_t *mutex = (pthread_mutex_t *)&(L->mutex_idx);
//     if (mutex != NULL)
//     {
//         pthread_mutex_destroy(mutex);
//         L->mutex_idx = NULL;
//     }
// }

// inline void LuaLock(lua_State *L) 
// {
//     L = G(L)->mainthread;  /* get the main thread */
//     if (L->mutex_idx != 0)
//     {
//         pthread_mutex_lock((pthread_mutex_t *)&(L->mutex_idx));
//     }
//     else
//     {
//         L = 0;
//     } 
// }

// inline void LuaUnlock(lua_State *L) 
// {
//     L = G(L)->mainthread;  /* get the main thread */
//     if (L->mutex_idx != 0)
//     {
//         pthread_mutex_unlock((pthread_mutex_t *)&(L->mutex_idx));
//     }
//     else
//     {
//         L = 0;
//     } 
// }

void LuaLockInit(lua_State *L) 
{
    struct mtx *mutex = (struct mtx *)calloc(1, sizeof(struct mtx));
	mtx_init(mutex, NULL, MUTEX_TYPE_RECURSIVE, 0);
    L->mutex = mutex;
}

void LuaLockDestory(lua_State *L) 
{
    struct mtx *mutex = (struct mtx *)L->mutex;
    if (mutex != NULL)
    {
        mtx_destroy(mutex);
        free(mutex);
        L->mutex = NULL;
    }
}

inline void LuaLock(lua_State *L) 
{
    L = G(L)->mainthread;  /* get the main thread */
    
    struct mtx *mutex = (struct mtx *)L->mutex;
    if (mutex != NULL)
    {
        mtx_lock(mutex);
    }
}

inline void LuaUnlock(lua_State *L) 
{
    L = G(L)->mainthread;  /* get the main thread */
    
    struct mtx *mutex = (struct mtx *)L->mutex;
    if (mutex != NULL)
    {
        mtx_unlock(mutex);
    }
}

#else
inline void LuaLockInit(lua_State *L) {UNUSED(L);}
inline void LuaLockDestory(lua_State *L) {UNUSED(L);}
inline void LuaLock(lua_State *L) {UNUSED(L);}
inline void LuaUnlock(lua_State *L) {UNUSED(L);}
#endif

static void get_prompt (lua_State *L, int firstline, char *path) {   
  lua_getglobal(L, firstline ? "_PROMPT" : "_PROMPT2");
  char *p = (char *)lua_tostring(L, -1);

  if (p == NULL) {
      if (firstline) {
//        if (getcwd(path, CFG_PATH_MAX_LEN + 10)) {
//            path = strncat(path, " ", CFG_PATH_MAX_LEN + 10);
            path = strncat(path, LUA_PROMPT, CFG_PATH_MAX_LEN + 10 - 1);
//        }
      } else {
		  strncpy(path, LUA_PROMPT2, CFG_PATH_MAX_LEN + 10 - 1);
      }
  } else {
      strncpy(path, p, CFG_PATH_MAX_LEN + 10 - 1);
  }
  path[CFG_PATH_MAX_LEN + 10 - 1] = '\0';
}



static int luaos_pushline (lua_State *L, int firstline) {
  char buffer[LUA_MAXINPUT];
  char prmt[CFG_PATH_MAX_LEN + 21] = {0};
  
  char *b = buffer;
  size_t l;

  get_prompt(L, firstline, prmt);

  int readstatus = lua_readline(L, b, prmt);
  if (readstatus == 0)
    return 0;  /* no input (prompt will be popped by caller) */
  
  if (status_get(STATUS_LUA_SHELL)) {
	  lua_shell(L, buffer);
  }

  lua_pop(L, 1);  /* remove prompt */
  l = strlen(b);
  if (l > 0 && b[l-1] == '\n')  /* line ends with newline? */
    b[--l] = '\0';  /* remove it */
  if (firstline && b[0] == '=')  /* for compatibility with 5.2, ... */
    lua_pushfstring(L, "return %s", b + 1);  /* change '=' to 'return' */
  else
    lua_pushlstring(L, b, l);

  lua_freeline(L, b);
  
  return 1;
}

// Execute system.lua and autorun.lua at boot time
static void luaos_boot_scripts(lua_State *L) {
//     int  system, autorun;
//     FILE *fp;
//     int i;

//     const char *system_order[2];
//     const char *autorun_order[2];

//     system_order[0] = "/system.lua";
//     system_order[1] = NULL;

// #ifdef RUN_LUA_TESTS
//     chdir("/tests");
//     autorun_order[0] = "/tests/test.lua";
// #else
//     autorun_order[0] = "/autorun.lua";
// #endif

//     autorun_order[1] = NULL;

//     safestd_printf("\n");

//     // Ecexute system script
//     system = -1;
//     for(i = 0; i < sizeof(system_order) / sizeof(*system_order); i++) {
//         if (system_order[i]) {
//             if ((fp = fopen(system_order[i], "r" ))) {
//                 fclose(fp);
//                 system = i;
//                 break;
//             }            
//         }
//     }
    
//     if (system >=0) {
//         safestd_printf("Executing %s ...\n", system_order[system]);
//         dofile(L, system_order[system]);
//     }
    
//     // Ecexute autorun script
//     autorun = -1;
//     for(i = 0; i < sizeof(autorun_order) / sizeof(*autorun_order); i++) {
//         if (autorun_order[i]) {
//             if ((fp = fopen(autorun_order[i], "r" ))) {
//                 fclose(fp);
//                 autorun = i;
//                 break;
//             }            
//         }
//     }

//     if (autorun >=0) {
//         safestd_printf("Executing %s ...\n", autorun_order[autorun]);
//         dofile(L, autorun_order[autorun]);
//     }
    
//     safestd_printf("\n");
}

// LuaOS version of pmain
//
// Changes from original source are:
// 
// * LuaOS always starts in interactive mode, removed unnecessary code
// * Run system.lua before executing the interpreter (in same state)
// * Run autorun.lua before executing the interpreter (in same state)
int luaos_pmain (lua_State *L) {
  status_set(STATUS_LUA_RUNNING);

// #if CFG_LUA_USE_ROTABLE && CFG_LUA_USE_ROTABLE_CACHE
//     rotable_cache_init();
// #endif

  debug_free_mem_begin(luaL_openlibs);
  luaL_openlibs(L);  /* open standard libraries */
  debug_free_mem_end(luaL_openlibs, NULL);

//   print_version();

  if (!status_get(STATUS_LUA_ABORT_BOOT_SCRIPTS)) {
	  luaos_boot_scripts(L);
  } else {
	  safestd_printf("Lua RTOS-boot-scripts-aborted-ESP32\r\n");
  }
  
  status_set(STATUS_LUA_INTERPRETER);

  for(;;)
      doREPL(L);  /* do read-eval-print loop */

//   lua_pushboolean(L, 1);  /* signal no errors */ // 编译器检测语句不可达，发出警告
//   return 1;    
}

// LuaOS version of lua_main
//
// Changes from original source are:
//
// * Create a global reference to Lua state for further access outside Lua
// * Call to LuaOS version of pmain
int luaos_main (void) {
  int status, result;

//   LuaLockInit(NULL);
  
  debug_free_mem_begin(luaL_newlimitedstate);
  lua_State *L = luaL_newlimitedstate();  /* create state */
  debug_free_mem_end(luaL_newlimitedstate, NULL);
  if (L == NULL) {
    l_message("lua", "cannot create state: not enough memory");
    return EXIT_FAILURE;
  }

  //WHITECAT BEGIN
  uxSetLuaState(L);
  //WHITECAT END

  lua_pushcfunction(L, &luaos_pmain);  /* to call 'pmain' in protected mode */
  status = lua_pcall(L, 0, 1, 0);  /* do the call */
    
  result = lua_toboolean(L, -1);  /* get result */
  report(L, status);

  luaL_closelimitedstate(L);

  return (result && status == LUA_OK) ? EXIT_SUCCESS : EXIT_FAILURE;
}
