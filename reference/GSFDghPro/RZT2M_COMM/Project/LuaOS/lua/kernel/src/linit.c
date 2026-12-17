/*
** $Id: linit.c,v 1.39 2016/12/04 20:17:24 roberto Exp $
** Initialization of libraries for lua.c and other clients
** See Copyright Notice in lua.h
*/


#define linit_c
#define LUA_LIB

/*
** If you embed Lua in your program and need to open the standard
** libraries, call luaL_openlibs in your program. If you need a
** different set of libraries, copy this file to your project and edit
** it to suit your needs.
**
** You can also *preload* libraries, so that a later 'require' can
** open the library, which is already linked to the application.
** For that, do the following code:
**
**  luaL_getsubtable(L, LUA_REGISTRYINDEX, LUA_PRELOAD_TABLE);
**  lua_pushcfunction(L, luaopen_modname);
**  lua_setfield(L, -2, modname);
**  lua_pop(L, 1);  // remove PRELOAD table
*/

#include "lprefix.h"


#include <stddef.h>

#include "lua.h"

#include "lualib.h"
#include "lauxlib.h"

#if !CFG_LUA_USE_ROTABLE
/*
** these libs are loaded by lua.c and are readily available to any Lua
** program
*/
static const luaL_Reg loadedlibs[] = {
  {"_G", luaopen_base},
  {LUA_LOADLIBNAME, luaopen_package},
//   {LUA_COLIBNAME, luaopen_coroutine}, // 暂不支持协程库，以降低系统复杂度和内存占用
  {LUA_TABLIBNAME, luaopen_table},
//   {LUA_IOLIBNAME, luaopen_io},
  {LUA_OSLIBNAME, luaopen_os},
  {LUA_STRLIBNAME, luaopen_string},
  {LUA_MATHLIBNAME, luaopen_math},
  {LUA_UTF8LIBNAME, luaopen_utf8},
//   {LUA_DBLIBNAME, luaopen_debug},
#if defined(LUA_COMPAT_BITLIB)
  {LUA_BITLIBNAME, luaopen_bit32},
#endif
  {LUA_THREADLIBNAME, luaopen_thread},

  {NULL, NULL}
};


LUALIB_API void luaL_openlibs (lua_State *L) {
  const luaL_Reg *lib;
  /* "require" functions from 'loadedlibs' and set results to global table */
  for (lib = loadedlibs; lib->func; lib++) {
    luaL_requiref(L, lib->name, lib->func, 1);
    lua_pop(L, 1);  /* remove lib */
  }
}
#else
#include "le_rotable.h"
#include "le_mod_reg.h"
#include "lgc.h"
#include "su_debug.h"


// #pragma section = "LUA_LIBS"
// // extern const luaL_Reg lua_libs_saddr[];
// const luaL_Reg *lua_libs_saddr = __section_begin("LUA_LIBS");

// #pragma section = ".lua_libs"
extern const luaL_Reg MA_VAR_NAME_START(LE_LIB_SECTION_BASE);
const luaL_Reg *lua_libs_saddr = &MA_VAR_NAME_START(LE_LIB_SECTION_BASE) + 1;

LE_MODULE_REGISTER_START();
LE_MODULE_REGISTER_NORO(_G, luaopen_base);
// LE_MODULE_REGISTER_NORO(IO, io, luaopen_io); // 暂时注释
LE_MODULE_REGISTER_NORO(package, luaopen_package);
LE_MODULE_REGISTER_END();


LUALIB_API void luaL_openlibs (lua_State *L) 
{
    const luaL_Reg *lib = lua_libs_saddr;

    for (; lib->name; lib++) 
    {
        if (lib->func) 
        {
            debug_free_mem_begin(luaL_openlibs);

            #if CFG_LUA_USE_ROTABLE
            //if (luaR_findglobal(lib->name)) {
            //    lua_pushcfunction(L, lib->func);
            //    lua_pushstring(L, lib->name);
            //    lua_call(L, 1, 0);
            //} else {
                luaL_requiref(L, lib->name, lib->func, 1);
                lua_pop(L, 1);  /* remove lib */
            //}
            #else
                luaL_requiref(L, lib->name, lib->func, 1);
                lua_pop(L, 1);  /* remove lib */
            #endif

            #if DEBUG_FREE_MEM
            luaC_fullgc(L, 1);
            #endif
            debug_free_mem_end(luaL_openlibs, lib->name);
        }
    }

    luaC_fullgc(L, 1);
}
#endif
