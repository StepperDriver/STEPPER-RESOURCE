// Auxiliary Lua modules. All of them are declared here, then each platform
// decides what module(s) to register in the src/platform/xxxxx/platform_conf.h file
// FIXME: no longer platform_conf.h - either CPU header file, or board file

#ifndef __LM_AUXMODS_H__
#define __LM_AUXMODS_H__

#include "lua.h"


// #define AUXLIB_TMR      "tmr"
// LUALIB_API int ( luaopen_tmr )( lua_State *L );

// #define AUXLIB_THREAD "thread"
// LUALIB_API int (luaopen_thread) (lua_State* L);


// // Helper macros
// #define MOD_CHECK_ID( mod, id )\
//   if ( !platform_ ## mod ## _exists( id ) )\
//     return luaL_error( L, #mod" %d does not exist", ( unsigned )id )

// #define MOD_REG_INTEGER( L, name, val )\
//   lua_pushinteger( L, val );\
//   lua_setfield( L, -2, name )

#endif

