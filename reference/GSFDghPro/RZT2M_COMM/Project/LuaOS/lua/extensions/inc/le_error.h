#ifndef __LE_ERROR_H__
#define	__LE_ERROR_H__


#include "common.h"
#include "lstate.h"
#include "su_syslog.h"

// #include <system/utils/driver.h>

#define LUA_THREAD_ID  1

//  int luaL_exception(lua_State *L, int exception, char *info);

// #define luaL_exception_code(l, exception) \
// 	luaL_error(l, \
// 		"Error:%d", \
// 		exception \
// 	)

#define luaL_exception_symbol(l, symbol) \
    (syslog(LOG_ERR, "(Err: %d)%s.\n", RSLT_CODE(symbol), RSLT_INFO(symbol)), \
    luaL_error(l, "Error occurred"))
	
#define luaL_exception_msg(l, err_code, msg) \
    (syslog(LOG_ERR, "(Err: %d)%s.\n", err_code, msg), \
    luaL_error(l, "Error occurred"))


// #define luaL_exception(l, exception) \
// 	luaL_error(l, \
// 		"%d:%s", \
// 		exception, \
// 		driver_get_err_msg_by_exception(exception) \
// 	)

// #define luaL_exception_extended(l, exception, msg) \
// 	luaL_error(l, \
// 		"%d:%s (%s)", \
// 		exception, \
// 		driver_get_err_msg_by_exception(exception), \
// 		msg \
// 	)

#endif

// int luaL_deprecated(lua_State* L, const char *old, const char *new);
