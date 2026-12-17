// Rename main in lua.c with lua_main
// Remove get_prompt in lua.c
// Rename pushline to luaos_pushline in lua.c

#ifndef WLUA_CONF
#define WLUA_CONF

#include <limits.h>
#include <stdint.h>
#include "lm_auxmods.h"

#define LUA_OS_VER "beta 0.1"

#define LUA_USE_LUA_LOCK 1

// 启用lua锁存在一个问题，当存在多个lua执行线程且执行纯lua程序，lua锁会一直得不到释放，导致其他lua线程无法执行
#if LUA_USE_LUA_LOCK
	void LuaLock(lua_State *L);
	void LuaUnlock(lua_State *L);

	#define lua_lock(L)          LuaLock(L)
	#define lua_unlock(L)        LuaUnlock(L)
	#define luai_threadyield(L) {lua_unlock(L); lua_lock(L);}
#else
	#define lua_lock(L)
	#define lua_unlock(L)        
	#define luai_threadyield(L) 
#endif

#undef  LUA_PROMPT
#define LUA_PROMPT		"> "

#undef  LUA_PROMPT2
#define LUA_PROMPT2		">> "

#undef  LUA_MAXINPUT
#define LUA_MAXINPUT 256

#undef  LUA_ROOT
#define LUA_ROOT	"/"

#undef  LUA_LDIR
#define LUA_LDIR	LUA_ROOT "lib/share/lua/"

#undef  LUA_CDIR
#define LUA_CDIR	LUA_ROOT "lib/lua/"

#undef  LUA_COPYRIGHT
#define LUA_COPYRIGHT	"Lua RTOS " LUA_OS_VER " powered by " LUA_RELEASE 

#undef  LUAI_THROW
#define LUAI_THROW(L,c)	longjmp((c)->b, 1)

#undef  LUAI_TRY
#define LUAI_TRY(L,c,a)	if (setjmp((c)->b) == 0) { a }

#undef  luai_jmpbuf
#define luai_jmpbuf jmp_buf

// #undef LUA_TMPNAMBUFSIZE
// #define LUA_TMPNAMBUFSIZE	32

// #if !defined(LUA_TMPNAMTEMPLATE)
// #define LUA_TMPNAMTEMPLATE	"/tmp/lua_XXXXXX"
// #endif

//#define lua_tmpnam(b,e) { \
//        strcpy(b, LUA_TMPNAMTEMPLATE); \
//        e = mkstemp(b); \
//        if (e != -1) close(e); \
//        e = (e == -1); }


//#include "le_linenoise.h"
//#include "lstate.h"

#undef  lua_readline
#define lua_readline(L,b,p)     ((void)L, (linenoise(b, p)) != -1)

#define lua_saveline(L,idx)     { (void)L; (void)idx; }
#define lua_freeline(L,b)       { (void)L; (void)b; }

// Adds in standard Lua modukes

// #define LBASELIB_REG_ADDS \
//     {"dumpstack", stackDump}, \
//     {"try", luaB_try}, 
        
// #define LBASELIB_OPEN_ADDS 

// #if CONFIG_LUA_RTOS_LUA_USE_TMR
//     #define LINIT_REG_TMR {AUXLIB_TMR, luaopen_tmr},
// #else
//     #define LINIT_REG_TMR
// #endif

// #if CFG_LUA_USE_THREAD
//     #define LINIT_REG_THREAD {AUXLIB_THREAD, luaopen_thread },
// #else
//     #define LINIT_REG_THREAD
// #endif


//#define LINIT_REG_ADDS \
//  LINIT_REG_TMR \
//  LINIT_REG_THREAD \
      
// #define LINIT_OPEN_ADDS

// #define LIOLIB_REG_ADDS {"receive", f_receive}, {"send", f_send},
// #define LIOLIB_OPEN_ADDS

// #define LOSLIB_REG_SHELL {"shell",     os_shell},
// #define LOSLIB_REG_EDITOR {"edit",      os_edit},

// #if 0
// #define LOSLIB_REG_ADDS \
//   LOSLIB_REG_SHELL \
//   {"history",   os_history}, \
//   {"cp",        os_cp}, \
//   {"ls",        os_ls}, \
//   {"cd",        os_cd}, \
//   {"pwd",       os_pwd}, \
//   {"mkdir",     os_mkdir}, \
//   LOSLIB_REG_EDITOR \
//   {"clear",     os_clear}, \
//   {"cat",       os_cat}, \
//   {"more",      os_more}, \
//   {"dmesg",     os_dmesg}, \
//   {"format",    os_format}, \
//   {"idle",      os_idle}, \
//   {"loglevel",  os_loglevel}, \
//   {"logcons",   os_logcons}, \
//   {"stats",     os_stats}, \
//   {"version",   os_version}, \
//   {"cpu",       os_cpu}, \
//   {"run",       os_run}, 
// #else
// #define LOSLIB_REG_ADDS
// #endif

// #if 0	  	 
// #define LOSLIB_OPEN_ADDS \
//   os_constants(L);
// #else
//   #define LOSLIB_OPEN_ADDS
// #endif

// #ifdef liolib_c
// #undef liolib_c
//  #include "lm_iolib.inc"
// 	  //#include <system/utils/syscalls/mount.h>
// #endif

// #ifdef loslib_c
// #undef loslib_c
//   #include "lm_oslib.inc"
// #endif

// #ifdef lua_c
// #undef lua_c

// static int  report (lua_State *L, int status);
// static void l_message (const char *pname, const char *msg);
// static int  runargs (lua_State *L, char **argv, int n);
// static void print_version (void);
// static void doREPL (lua_State *L);
// static void print_usage (const char *badoption);
// static int  collectargs (char **argv, int *first);
// static void createargtable (lua_State *L, char **argv, int argc, int script);

// #include "lauxlib.h"
// #include "lualib.h"
// #include "le_mod_reg.h"

// #include "le_lua.inc"

// #endif


#endif
