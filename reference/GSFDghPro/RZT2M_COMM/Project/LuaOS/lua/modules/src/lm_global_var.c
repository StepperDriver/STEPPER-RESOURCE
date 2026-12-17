/*********************
 *      INCLUDES
 *********************/
#include "lm_global_var.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  STATIC VARIABLES
 **********************/

/**********************
 *  GLOBAL VARIABLES
 **********************/

/**********************
 *  STATIC FUNCTIONS
 **********************/

static bool check_key_valid(lua_State* L, int32_t *key) 
{
    // 检查key是否为数字
    if (!lua_isinteger(L, 2)) 
    {
        luaL_exception_msg(L, RSLT_ERR_LUA_EXEC_EXCEPTION, "global_var mod: The key must be integer numbers");
        return false;
    }
    
    // 检查key的范围
    *key = lua_tointeger(L, 2);
    if (*key < 0 || *key >= CFG_GLOBAL_VAR_MAX_NUM) 
    {
        luaL_exception_msg(L, RSLT_ERR_LUA_EXEC_EXCEPTION, "global_var mod: The key is out of range");
        return false;
    }

    return true;
}

static int32_t global_int_read_callback(lua_State* L) 
{
    // 检查key有效性
    int32_t key = 0;
    if (check_key_valid(L, &key) == false)
    {
        return 0;
    }

    // 读取value
    int32_t val = global_var_int[key];
    lua_pushinteger(L, val);

    return 1;
}

static int32_t global_int_write_callback(lua_State* L) 
{
    // 检查key有效性
    int32_t key = 0;
    if (check_key_valid(L, &key) == false)
    {
        return 0;
    }

    // 检查value是否为数字
    if (!lua_isnumber(L, 3)) 
    {
        luaL_exception_msg(L, RSLT_ERR_LUA_EXEC_EXCEPTION, "global_var mod: The value must be numbers");
        return 0;
    }

    // 设置value
    // int32_t val = (int32_t)lua_tointeger(L, 3);
    int32_t val = (int32_t)lua_tonumber(L, 3);
    global_var_int[key] = val;

    return 1;
}

static int32_t global_real_read_callback(lua_State* L) 
{
    // 检查key有效性
    int32_t key = 0;
    if (check_key_valid(L, &key) == false)
    {
        return 0;
    }

    // 读取value
    double val = global_var_real[key];
    lua_pushnumber(L, val);

    return 1;
}

static int32_t global_real_write_callback(lua_State* L) 
{
    // 检查key有效性
    int32_t key = 0;
    if (check_key_valid(L, &key) == false)
    {
        return 0;
    }

    // 检查value是否为数字
    if (!lua_isnumber(L, 3)) 
    {
        luaL_exception_msg(L, RSLT_ERR_LUA_EXEC_EXCEPTION, "global_var mod: The value must be numbers");
        return 0;
    }

    // 设置value
    double val = (double)lua_tonumber(L, 3);
    global_var_real[key] = val;

    return 1;
}


/**********************
 *  GLOBAL FUNCTIONS
 **********************/
int32_t global_var_int[CFG_GLOBAL_VAR_MAX_NUM] = {0};
double global_var_real[CFG_GLOBAL_VAR_MAX_NUM] = {0.0};

const LUA_REG_TYPE gi[] = 
{
    { LSTRKEY("__metatable"),	LROVAL(gi) },
    { LSTRKEY("__index"),       LFUNCVAL(global_int_read_callback) },
    { LSTRKEY("__newindex"),    LFUNCVAL(global_int_write_callback) },
	{ LNILKEY, LNILVAL }
};

const LUA_REG_TYPE gr[] = 
{
    { LSTRKEY("__metatable"),	LROVAL(gr) },
    { LSTRKEY("__index"),       LFUNCVAL(global_real_read_callback) },
    { LSTRKEY("__newindex"),    LFUNCVAL(global_real_write_callback) },
	{ LNILKEY, LNILVAL }
};

int luaopen_gi(lua_State* L) 
{
    return 0;
}

int luaopen_gr(lua_State* L) 
{
    return 0;
}
 
LE_MODULE_REGISTER(GI, gi, luaopen_gi);
LE_MODULE_REGISTER(GR, gr, luaopen_gr);


