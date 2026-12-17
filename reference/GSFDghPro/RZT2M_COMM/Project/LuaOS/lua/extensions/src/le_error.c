#include "le_error.h"
#include "lauxlib.h"

#include <string.h>
#include <stdlib.h>

#include "su_safestd.h"


// int luaL_exception(lua_State *L, int exception, char *info)
// {
//     syslog(LOG_ERR, "(Err: %d)%s.\n", exception, info);
//     return luaL_error(l, "Error occurred");
// }

// #include <system/utils/driver.h>

// int luaL_driver_error(lua_State* L, driver_error_t *error) {
// 	driver_error_t err;
//     int ret_val;
    
//     memcpy(&err, error, sizeof(driver_error_t));
    
//     if (err.type == LOCK) {
//         ret_val = luaL_error(L,
//             "%s%d is used by %s%d",
// 			err.lock_error->target_driver->name,
// 			err.lock_error->target_unit,
// 			err.lock_error->lock->owner->name,
// 			err.lock_error->lock->unit
// 		);
        
//         free(err.lock_error);
//         free(error);

//         return ret_val;
//     } else if (err.type == OPERATION) {
//     	if (err.msg) {
//             ret_val = luaL_error(L,
//                 "%d:%s (%s)",
//     			err.exception,
//     			driver_get_err_msg(&err),
//                 err.msg
//             );
//     	} else {
//             ret_val = luaL_error(L,
//                 "%d:%s",
//     			err.exception,
//     			driver_get_err_msg(&err)
//             );
//     	}
//     }
    
//     free(error);

//     return luaL_error(L, driver_get_err_msg(error));
// }

// int luaL_deprecated(lua_State* L, const char *old, const char *new) {
// 	// Build the deprecated message
// 	luaL_where(L, 1);
// 	lua_pushfstring(L, "WARNING %s is deprecated, please use %s instead\r\n", old, new);
// 	lua_concat(L, 2);

// 	safestd_printf(luaL_checkstring (L, -1));

// 	// Remove string from the stack
// 	lua_pop(L,1);

// 	return 0;
// }
