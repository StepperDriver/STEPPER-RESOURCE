/*********************
 *      INCLUDES
 *********************/
#include "lc_debug.h"
#include "lm_thread.h"
#include "lc_cmd.h"
#include "lc_task.h"
#include "auxiliary.h"
#include "su_safestd.h"

/*********************
 *      DEFINES
 *********************/
#define STR_LENGTH(s) ((s == NULL)? 0 : strlen(s))

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  STATIC VARIABLES
 **********************/
lc_db_mng_t s_db_mng;

/**********************
 *  GLOBAL VARIABLES
 **********************/
int db_var_ref_key;

/**********************
 *  STATIC FUNCTIONS
 **********************/


static inline BaseType_t lc_db_send_to_req_inner(lc_db_ctrl_t *db_ctrl, void *packet, TickType_t wait)
{
    return xQueueSend(db_ctrl->req, packet, wait);
}

static inline BaseType_t lc_db_rece_from_req_inner(lc_db_ctrl_t *db_ctrl, void *packet, TickType_t wait)
{
    return xQueueReceive(db_ctrl->req, packet, wait);
}

static inline BaseType_t lc_db_send_to_resp_inner(lc_db_ctrl_t *db_ctrl, void *packet, TickType_t wait)
{
    return xQueueSend(db_ctrl->resp, packet, wait);
}

static inline BaseType_t lc_db_rece_from_resp_inner(lc_db_ctrl_t *db_ctrl, void *packet, TickType_t wait)
{
    return xQueueReceive(db_ctrl->resp, packet, wait);
}

//======================================== malloc & free ==========================================//
static int16_t resp_packet_malloc(int8_t **resp_packet, int8_t **dat_p, uint16_t resp_len)
{
    *resp_packet = (int8_t *)malloc(sizeof(lc_cmd_packet_header_t) + resp_len);
    CHECK_MALLOC(*resp_packet, NULL, NULL);
    ((lc_cmd_packet_header_t *)*resp_packet)->dat_len = resp_len;
    *dat_p = *resp_packet + sizeof(lc_cmd_packet_header_t);

    return RSLT_SUCCESS;
}

static void free_bp_info(void *ptr)
{
    lc_db_bp_info_t *st = (lc_db_bp_info_t *)ptr;
    if (st)
    {
        if (st->path)
        {
            free(st->path);
            st->path = NULL;
        }
        if (st->condition)
        {
            free(st->condition);
            st->condition = NULL;
        }
        free(st);
    }
}

static void free_resp_stack_info(void *ptr)
{
    lc_db_resp_stack_info_t *st = (lc_db_resp_stack_info_t *)ptr;
    if (st)
    {
        if (st->path)
        {
            free(st->path);
            st->path = NULL;
        }
        if (st->func_name)
        {
            free(st->func_name);
            st->func_name = NULL;
        }
    }
}

static void free_req_set_var(void *ptr)
{
    lc_db_req_set_var_t *st = (lc_db_req_set_var_t *)ptr;
    if (st)
    {
        if (st->name)
        {
            free(st->name);
            st->name = NULL;
        }
        if (st->new_val)
        {
            free(st->new_val);
            st->new_val = NULL;
        }
    }
}

static void free_req_get_watch_var(void *ptr)
{
    lc_db_req_get_watch_var_t *st = (lc_db_req_get_watch_var_t *)ptr;
    if (st)
    {
        if (st->name)
        {
            free(st->name);
            st->name = NULL;
        }
    }
}

static void free_req_set_watch_var(void *ptr)
{
    lc_db_req_set_watch_var_t *st = (lc_db_req_set_watch_var_t *)ptr;
    if (st)
    {
        if (st->name)
        {
            free(st->name);
            st->name = NULL;
        }
        if (st->new_val)
        {
            free(st->new_val);
            st->new_val = NULL;
        }
    }
}

static void free_resp_var(void *ptr)
{
    lc_db_resp_var_t *st = (lc_db_resp_var_t *)ptr;
    if (st)
    {
        if (st->name)
        {
            free(st->name);
            st->name = NULL;
        }
        if (st->val)
        {
            free(st->val);
            st->val = NULL;
        }
    }
}

//---------------------------------------- malloc & free ------------------------------------------//

//========================================= stack =========================================//
// 获取栈深度
static int16_t get_stack_depth(lua_State *L)
{
    int16_t depth = 0;
    lua_Debug ar;

    while (lua_getstack(L, depth, &ar))
    {
        depth++;
    }

    return depth;
}

// 获取栈信息
static int16_t db_get_stack_info(lua_State *L, lua_Debug *ar, lc_db_ctrl_t *db_ctrl, uint16_t stack_lvl, lc_db_resp_stack_info_t *stack_info)
{
    // 当stack_lvl为0时，获取栈深度
    if (stack_lvl == 0)
    {
        db_ctrl->stack_depth = get_stack_depth(L);
    }

    if (lua_getstack(L, stack_lvl, ar))
    {
        // 现不判断是Lua函数还是C函数，统一返回栈信息
        lua_getinfo(L, "nSl", ar);
        stack_info->stack_depth = db_ctrl->stack_depth;
        stack_info->stack_lvl = stack_lvl;
        stack_info->path = safestd_strdup(ar->source);
        stack_info->line = ar->currentline;
        stack_info->func_name = safestd_strdup(ar->name);
    }

    return RSLT_SUCCESS;
}
//---------------------------------------- stack ------------------------------------------//

//========================================= lua variable =========================================//

// 初始化响应变量结构体为默认值
static void init_resp_var(lc_db_resp_var_t *var)
{
    var->ref_id = 0;
    var->num = 0;
    var->type = LC_DB_VAR_TYPE_NONE;
    var->name = NULL;
    var->val = NULL;
}

// 获取table元素个数
static int16_t get_table_len(lua_State* L, int16_t stack_idx)
{
    int16_t cnt = 0;

    lua_pushvalue(L, stack_idx);
    lua_pushnil(L); // 初始键
    while (lua_next(L, -2)!= 0)
    {
        cnt++;
        lua_pop(L, 1); // 移除值保留键
    }
    lua_pop(L, 1); // 弹出table

    return cnt;
}

// // 获取table中第N个键值对，N从0开始，栈顶需为table
// static int16_t get_table_nth_kv(lua_State* L, uint16_t var_idx)
// {
//     int16_t cnt = 0;

//     lua_pushnil(L); // 初始键
//     while (lua_next(L, -2)!= 0)
//     {
//         if (cnt == var_idx)
//         {
//             return RSLT_SUCCESS;
//         }
//         cnt++;
//         lua_pop(L, 1); // 移除值保留键
//     }

//     return RSLT_ERR_OBJ_NOT_FOUND;
// }

// // 获取闭包函数中第N个上值，N从0开始，栈顶需为func
// static const int8_t *get_function_nth_upvalue(lua_State* L, uint16_t var_idx)
// {
//     const int8_t *name = NULL;

//     if (!lua_iscfunction(L, -1)) // 不处理C闭包的上值
//     {
//         name = lua_getupvalue(L, -1, var_idx + 1); // upvalue索引从1开始
//     }

//     return name;
// }

// 获取或创建参考表
static void ensure_var_ref_table(lua_State* L)
{
    lua_rawgetp(L, LUA_REGISTRYINDEX, &db_var_ref_key);

    if (!lua_istable(L, -1))
    {
        lua_pop(L, 1);         // 弹出旧值
        lua_newtable(L);       // 创建主表
        lua_newtable(L);       // 创建references表
        lua_setfield(L, -2, "refs"); // 压入references表
        lua_pushinteger(L, 1); // 压入索引
        lua_setfield(L, -2, "idx"); // 压入索引
        lua_pushvalue(L, -1);  // 复制主表
        lua_rawsetp(L, LUA_REGISTRYINDEX, &db_var_ref_key);
    }
}

// 清除参考表
static void remove_var_ref_table(lua_State* L)
{
    lua_pushnil(L); // 压入nil
    lua_rawsetp(L, LUA_REGISTRYINDEX, &db_var_ref_key);
}

// 添加变量到参考表并返回下一个索引
static uint16_t add_var_to_ref_table(lua_State* L, int16_t stack_idx)
{
    // 转换为绝对索引
    stack_idx = lua_absindex(L, stack_idx);

    ensure_var_ref_table(L);

    lua_getfield(L, -1, "refs");
    lua_getfield(L, -2, "idx");

    uint16_t ref = lua_tointeger(L, -1);
    lua_pop(L, 1); // 弹出旧索引

    // 存储对象到refs表
    lua_pushvalue(L, stack_idx);
    lua_rawseti(L, -2, ref);

    // 更新索引
    lua_pushinteger(L, ref + 1);
    lua_setfield(L, -3, "idx");

    lua_pop(L, 2); // 弹出refs表和主表
    return ref;
}

// 检查是否有元表
static int16_t check_metatable(lua_State* L, int16_t stack_idx)
{
    if (lua_getmetatable(L, stack_idx))
    {
        lua_pop(L, 1); // 弹出元表
        return 1;
    }
    else
    {
        return 0;
    }
}

// 计算闭包函数上值个数
static int16_t count_upvalues(lua_State *L, int16_t stack_idx)
{
    int16_t cnt = 0;
    const int8_t *name;

    lua_pushvalue(L, stack_idx); // 将函数压入栈顶
    if (!lua_iscfunction(L, -1)) // 不处理C闭包的上值
    {
        while (1)
        {
            name = lua_getupvalue(L, -1, cnt + 1);
            if (name == NULL) // 返回NULL时终止
            {
                break;
            }

            lua_pop(L, 1);         // 弹出upvalue的值
            cnt++;
        }
    }
    lua_pop(L, 1);             // 弹出函数副本

    return cnt;
}

static void get_var_name(lua_State* L, int16_t stack_idx, lc_db_resp_var_t *var)
{
    const int8_t *var_str = luaL_tolstring(L, stack_idx, NULL);
    var->name = safestd_strdup(var_str);
    lua_pop(L, 1); // 弹出string值
}

static void get_var_value(lua_State* L, int16_t stack_idx, lc_db_resp_var_t *var)
{
    int16_t num_len;
    const int8_t *var_str;

     // 转换为绝对索引
    stack_idx = lua_absindex(L, stack_idx);

    var->type = lua_type(L, stack_idx);
    var_str = luaL_tolstring(L, stack_idx, NULL);
    switch (var->type)
    {
        case LUA_TNIL:
        case LUA_TNUMBER:
        case LUA_TBOOLEAN:
            var->val = safestd_strdup(var_str);
            break;

        case LUA_TSTRING:
            var->val = malloc(strlen(var_str) + 3);
            sprintf(var->val, "\"%s\"", var_str);
            break;

        case LUA_TTABLE:
#if CFG_LUA_USE_ROTABLE
        case LUA_TROTABLE:
#endif
            var->ref_id = add_var_to_ref_table(L, stack_idx);
            var->num = get_table_len(L, stack_idx) + check_metatable(L, stack_idx); // 表格长度 + 元表
            // num_len = int_to_string_len(var->num);
            num_len = snprintf(NULL, 0, "%d", var->num);
            var->val = malloc(num_len + strlen(" members ") + strlen(var_str) + 1);
            sprintf(var->val, "%d members %s", var->num, var_str);
            break;

        case LUA_TFUNCTION:
            var->ref_id = add_var_to_ref_table(L, stack_idx);
            var->num = count_upvalues(L, stack_idx);
            var->val = safestd_strdup(var_str);
            break;

        case LUA_TUSERDATA:
            var->ref_id = add_var_to_ref_table(L, stack_idx);
            var->num = check_metatable(L, stack_idx);
            var->val = safestd_strdup(var_str);
            break;

        default:
            var->val = safestd_strdup("Value can't trans to string");
            break;
    }
    lua_pop(L, 1); // 弹出string值
}

// 从table中获取指定索引的变量
static void get_table_nth_var(lua_State* L, int16_t table_stack_idx, uint16_t var_idx, lc_db_resp_var_t *var)
{
    int16_t rtn;
    int16_t member_cnt = 0;

    lua_pushvalue(L, table_stack_idx); // 将table压入栈顶

    lua_pushnil(L); // 初始键
    while (lua_next(L, -2)!= 0)
    {
        if (member_cnt == var_idx)
        {
            get_var_name(L, -2, var); // 处理键
            get_var_value(L, -1, var); // 处理值
            lua_pop(L, 3); // 弹出键值对与table

            return ;
        }
        member_cnt++;
        lua_pop(L, 1); // 移除值保留键
    }
    if (member_cnt == var_idx) // 处理元表
    {
        rtn = lua_getmetatable(L, -1);
        if (rtn == 1)
        {
            var->name = safestd_strdup("__Metatable");
            get_var_value(L, -1, var);
            lua_pop(L, 1);
        }
    }
    else
    {
        // 直接返回
    }
    lua_pop(L, 1); // 弹出table
}

// 从函数中获取指定索引的上值
static void get_function_nth_var(lua_State* L, int16_t func_stack_idx, uint16_t var_idx, lc_db_resp_var_t *var)
{
    const int8_t *name;

    if (lua_iscfunction(L, func_stack_idx)) // 不处理C闭包的上值
    {
        return;
    }

    name = lua_getupvalue(L, func_stack_idx, var_idx + 1);
    if (name != NULL)
    {
        var->name = safestd_strdup(name);
        get_var_value(L, -1, var); // 处理值
        lua_pop(L, 1); // 弹出值
    }
}

// 从userdata中获取指定索引的变量，当前仅获取元表
static void get_userdata_nth_var(lua_State* L, int16_t user_stack_idx, uint16_t var_idx, lc_db_resp_var_t *var)
{
    int16_t rtn = lua_getmetatable(L, user_stack_idx);
    if (rtn == 1)
    {
        var->name = safestd_strdup("__Metatable");
        get_var_value(L, -1, var);
        lua_pop(L, 1);
    }
}

// 根据参考表索引获取变量
static int16_t get_var_by_refidx(lua_State* L, uint16_t ref, uint16_t var_idx, lc_db_resp_var_t *var)
{
    init_resp_var(var);
    ensure_var_ref_table(L);

    lua_getfield(L, -1, "refs");
    lua_rawgeti(L, -1, ref);
    if (lua_isnil(L, -1))
    {
        lua_pop(L, 3); // 弹出nil、refs表、主表
        return RSLT_ERR_INVALID_PARAM;
    }

    // 根据类型处理
    int32_t value_type = lua_type(L, -1);
    switch (value_type)
    {
        case LUA_TTABLE:
#if CFG_LUA_USE_ROTABLE
        case LUA_TROTABLE:
#endif
            get_table_nth_var(L, -1, var_idx, var);
            break;

        case LUA_TFUNCTION:
            get_function_nth_var(L, -1, var_idx, var);
            break;

        case LUA_TUSERDATA:
            get_userdata_nth_var(L, -1, var_idx, var);
            break;

        default:
            break;
    }

    lua_pop(L, 3); // 弹出value、refs表、主表
    return RSLT_SUCCESS;
}

static int16_t get_global_var_by_idx(lua_State* L, uint16_t var_idx, lc_db_resp_var_t *var)
{
    // lua_getglobal(L, "_G"); // 获取全局环境
    // var->name = safestd_strdup("_G");
    // get_var_value(L, -1, var);
    // lua_pop(L, 1);

    lua_pushglobaltable(L); // 全局环境入栈
    get_table_nth_var(L, -1, var_idx, var);
    lua_pop(L, 1);

    return RSLT_SUCCESS;
}

static int16_t get_local_var_by_idx(lua_State* L, lua_Debug *ar, uint16_t stack_lvl, uint16_t var_idx, lc_db_resp_var_t *var)
{
    const int8_t *name;
    uint16_t local_cnt = 1; // 局部变量索引
    uint16_t non_anonymous_cnt = 0; // 非匿名变量索引

    if (!lua_getstack(L, stack_lvl, ar))
    {
        return RSLT_ERR_INVALID_PARAM;
    }

    do
    {
        name = lua_getlocal(L, ar, local_cnt++);
        if (name != NULL)
        {
            // 过滤内部变量(*temporary)或者是(for index)|(for limit)|(for step)
            if (name[0] != '(')
            {
                if (non_anonymous_cnt == var_idx)
                {
                    var->name = safestd_strdup(name);
                    get_var_value(L, -1, var); // 处理值
                    lua_pop(L, 1); // 弹出值

                    return RSLT_SUCCESS;
                }
                non_anonymous_cnt++;
            }
            lua_pop(L, 1); // 弹出值
        }
    } while (name != NULL);

    return RSLT_SUCCESS;
}

static int16_t get_upvalue_var_by_idx(lua_State* L, lua_Debug *ar, uint16_t stack_lvl, uint16_t var_idx, lc_db_resp_var_t *var)
{
    if (!lua_getstack(L, stack_lvl, ar))
    {
        return RSLT_ERR_INVALID_PARAM;
    }

    // 获取函数引用并压入栈
    lua_getinfo(L, "f", ar);
    get_function_nth_var(L, -1, var_idx, var);
    lua_pop(L, 1); // 弹出函数副本

    return RSLT_SUCCESS;
}

// 释放分割后的变量名数组
static void free_split_var_name(int8_t **parts, int16_t cnt)
{
    if (parts != NULL)
    {
        for (int16_t i = 0; i < cnt; i++)
        {
            free(parts[i]);
        }
        free(parts);
    }
}

// 分割变量名为多级字段
static int8_t **split_var_name(const int8_t *name, int16_t *cnt)
{
    int8_t** parts = NULL;
    int8_t** new_parts = NULL;
    const int8_t *start = name;
    const int8_t *end;
    int32_t len;

    if (!name || !cnt)
    {
        return NULL;
    }

    *cnt = 0;
    while (*start) // "a.b."情况则丢弃最后一个"."
    {
        end = strchr(start, '.');
        len = end ? (int32_t)(end - start) : strlen(start);

        new_parts = realloc(parts, sizeof(int8_t *) * (*cnt + 1));
        if (new_parts == NULL)
        {
            break;
        }
        parts = new_parts;

        parts[*cnt] = safestd_strndup(start, len);
        if (parts[*cnt] == NULL)
        {
            break;
        }

        (*cnt)++;
        start = end ? end + 1 : start + len; // 跳过分隔符
    }

    if (*start)
    {
        free_split_var_name(parts, *cnt);
        parts = NULL;
        *cnt = 0;
    }

    return parts;
}

// 嵌套设置table成员变量
static int16_t set_table_member_var(lua_State* L, int8_t **names, int16_t names_cnt, int16_t start_idx, int16_t table_stack_idx, int16_t val_stack_idx)
{
     // 转换为绝对索引
    val_stack_idx = lua_absindex(L, val_stack_idx);

    lua_pushvalue(L, table_stack_idx); // 复制table
    for (int16_t i = start_idx; i < names_cnt - 1; i++)
    {
#if CFG_LUA_USE_ROTABLE
        // 若为rotable，则直接返回
        if (lua_isrotable(L, -1))
        {
            lua_pop(L, 1); // 弹出rotable
            return RSLT_ERR_ACCESS_DENIED;
        }
#endif
        if (!lua_istable(L, -1))
        {
            lua_pop(L, 1); // 弹出非table
            return RSLT_ERR_OBJ_NOT_FOUND;
        }
        lua_getfield(L, -1, names[i]);
        lua_remove(L, -2);
    }

#if CFG_LUA_USE_ROTABLE
    // 若为rotable，则直接返回
    if (lua_isrotable(L, -1))
    {
        lua_pop(L, 1); // 弹出rotable
        return RSLT_ERR_ACCESS_DENIED;
    }
#endif
    if (!lua_istable(L, -1))
    {
        lua_pop(L, 1); // 弹出非table
        return RSLT_ERR_OBJ_NOT_FOUND;
    }

    lua_pushvalue(L, val_stack_idx); // 复制新变量值
    lua_setfield(L, -2, names[names_cnt - 1]);
    lua_pop(L, 1); // 弹出table

    return RSLT_SUCCESS;
}

// 嵌套查询table成员变量
static int16_t get_table_member_var(lua_State* L, int8_t **names, int16_t names_cnt, int16_t start_idx, int16_t table_stack_idx, int16_t val_stack_idx)
{
     // 转换为绝对索引
    val_stack_idx = lua_absindex(L, val_stack_idx);

    lua_pushvalue(L, table_stack_idx); // 复制table
    for (int16_t i = start_idx; i < names_cnt; i++)
    {
        // 可以获取rotable
        if (!lua_istablex(L, -1))
        {
            lua_pop(L, 1); // 弹出非table
            return RSLT_ERR_OBJ_NOT_FOUND;
        }
        lua_getfield(L, -1, names[i]);
        lua_remove(L, -2);
    }

    lua_replace(L, val_stack_idx); //

    return RSLT_SUCCESS;
}


// 设置全局变量
static int16_t set_global_var_by_name(lua_State* L, int8_t **names, int16_t names_cnt, int16_t val_stack_idx)
{
    int16_t rtn;

     // 转换为绝对索引
    val_stack_idx = lua_absindex(L, val_stack_idx);

    if (names_cnt == 1)
    {
        // lua_getglobal(L, names[0]); // 获取全局变量
        // // 判断是否存在该变量，仅修改现有变量-》但此处不合理当变量本身值为nil时便无法继续修改参数
        // if (lua_isnil(L, -1))
        // {
        //     lua_pop(L, 1); // 弹出nil
        //     return RSLT_ERR_OBJ_NOT_FOUND;
        // }
        // lua_pop(L, 1); // 弹出获取的变量

        lua_pushvalue(L, val_stack_idx); // 复制新变量值
        lua_setglobal(L, names[0]);

        return RSLT_SUCCESS;
    }
    else
    {
        lua_getglobal(L, names[0]); // 获取全局变量
        rtn = set_table_member_var(L, names, names_cnt, 1, -1, val_stack_idx);
        lua_pop(L, 1); // 弹出获取的变量

        return rtn;
    }
}

// 设置局部变量
static int16_t set_local_var_by_name(lua_State* L, lua_Debug *ar, uint16_t stack_lvl, int8_t **names, int16_t names_cnt, int16_t val_stack_idx)
{
    int16_t rtn;
    int16_t idx = 1;
    const int8_t *name;

     // 转换为绝对索引
    val_stack_idx = lua_absindex(L, val_stack_idx);

    if (!lua_getstack(L, stack_lvl, ar))
    {
        return RSLT_ERR_INVALID_PARAM;
    }

    while (1)
    {
        name = lua_getlocal(L, ar, idx++);
        if (name == NULL)
        {
            return RSLT_ERR_OBJ_NOT_FOUND;
        }

        if (strcmp(name, names[0]) == 0)
        {
            if (names_cnt == 1)
            {
                lua_pushvalue(L, val_stack_idx); // 复制新变量值
                lua_setlocal(L, ar, idx - 1);
            }
            else
            {
                rtn = set_table_member_var(L, names, names_cnt, 1, -1, val_stack_idx);
                if (rtn != RSLT_SUCCESS)
                {
                    lua_pop(L, 1); // 弹出本地变量
                    continue;
                }
            }

            lua_pop(L, 1); // 弹出本地变量
            return RSLT_SUCCESS;
        }
        lua_pop(L, 1); // 弹出本地变量
    }
}

// 设置函数上值
static int16_t set_upvalue_var_by_name(lua_State* L, lua_Debug *ar, uint16_t stack_lvl, int8_t **names, int16_t names_cnt, int16_t val_stack_idx)
{
    int16_t rtn;
    int16_t idx = 1;
    const int8_t *name;

     // 转换为绝对索引
    val_stack_idx = lua_absindex(L, val_stack_idx);

    if (!lua_getstack(L, stack_lvl, ar))
    {
        return RSLT_ERR_INVALID_PARAM;
    }

    // 获取函数引用并压入栈
    lua_getinfo(L, "f", ar);
    if (lua_iscfunction(L, -1)) // 不处理C闭包的上值
    {
        lua_pop(L, 1); // 弹出函数副本
        return RSLT_ERR_INVALID_PARAM;
    }

    while (1)
    {
        name = lua_getupvalue(L, -1, idx++);
        if (name == NULL)
        {
            lua_pop(L, 1); // 弹出函数副本
            return RSLT_ERR_OBJ_NOT_FOUND;
        }

        if (strcmp(name, names[0]) == 0)
        {
            if (names_cnt == 1)
            {
                lua_pushvalue(L, val_stack_idx); // 复制新变量值
                lua_setupvalue(L, -3, idx - 1);
            }
            else
            {
                rtn = set_table_member_var(L, names, names_cnt, 1, -1, val_stack_idx);
                if (rtn != RSLT_SUCCESS)
                {
                    lua_pop(L, 1); // 弹出上值变量
                    continue;
                }
            }

            lua_pop(L, 2); // 弹出上值变量与函数副本
            return RSLT_SUCCESS;
        }
        lua_pop(L, 1); // 弹出上值变量
    }
}

// 根据ref标识设置变量
static int16_t set_var_by_refname(lua_State* L, uint16_t ref, int8_t **names, int16_t names_cnt, int16_t val_stack_idx)
{
    int16_t rtn;

     // 转换为绝对索引
    val_stack_idx = lua_absindex(L, val_stack_idx);

    ensure_var_ref_table(L);

    lua_getfield(L, -1, "refs");
    lua_rawgeti(L, -1, ref);
    if (lua_isnil(L, -1))
    {
        lua_pop(L, 3); // 弹出nil、refs表、主表
        return RSLT_ERR_INVALID_PARAM;
    }

    // 根据类型处理
    int32_t value_type = lua_type(L, -1);
    switch (value_type)
    {
        case LUA_TTABLE: // 目前仅处理纯table的变量
#if CFG_LUA_USE_ROTABLE
        case LUA_TROTABLE:
#endif
            rtn = set_table_member_var(L, names, names_cnt, 0, -1, val_stack_idx);
            break;

        case LUA_TFUNCTION:
            // 暂不处理，可传入栈层次修改正在调用函数的上值
            rtn = RSLT_ERR_INVALID_PARAM;
            break;

        case LUA_TUSERDATA:
            // 暂不处理
            rtn = RSLT_ERR_INVALID_PARAM;
            break;

        default:
            rtn = RSLT_ERR_INVALID_PARAM;
            break;
    }

    lua_pop(L, 3); // 弹出value、refs表、主表
    return rtn;
}

static int16_t get_global_var_by_name(lua_State* L, int8_t **names, int16_t names_cnt, int16_t val_stack_idx)
{
    int16_t rtn;

     // 转换为绝对索引
    val_stack_idx = lua_absindex(L, val_stack_idx);

    lua_getglobal(L, names[0]); // 获取全局变量
    if (names_cnt == 1)
    {
        lua_replace(L, val_stack_idx); // 赋值到变量值位置
        return RSLT_SUCCESS;
    }
    else
    {
        rtn = get_table_member_var(L, names, names_cnt, 1, -1, val_stack_idx);
        lua_pop(L, 1); // 弹出获取的变量
        return rtn;
    }
}

static int16_t get_local_var_by_name(lua_State* L, lua_Debug *ar, uint16_t stack_lvl, int8_t **names, int16_t names_cnt, int16_t val_stack_idx)
{
    int16_t rtn;
    int16_t idx = 1;
    const int8_t *name;

     // 转换为绝对索引
    val_stack_idx = lua_absindex(L, val_stack_idx);

    if (!lua_getstack(L, stack_lvl, ar))
    {
        return RSLT_ERR_INVALID_PARAM;
    }

    while (1)
    {
        name = lua_getlocal(L, ar, idx++);
        if (name == NULL)
        {
            return RSLT_ERR_OBJ_NOT_FOUND;
        }

        if (strcmp(name, names[0]) == 0)
        {
            if (names_cnt == 1)
            {
                lua_pushvalue(L, -1); // 复制获取的本地变量
                lua_replace(L, val_stack_idx); // 赋值到变量值位置
            }
            else
            {
                rtn = get_table_member_var(L, names, names_cnt, 1, -1, val_stack_idx);
                if (rtn != RSLT_SUCCESS)
                {
                    lua_pop(L, 1); // 弹出本地变量
                    continue;
                }
            }

            lua_pop(L, 1); // 弹出本地变量
            return RSLT_SUCCESS;
        }
        lua_pop(L, 1); // 弹出本地变量
    }
}

static int16_t get_upvalue_var_by_name(lua_State* L, lua_Debug *ar, uint16_t stack_lvl, int8_t **names, int16_t names_cnt, int16_t val_stack_idx)
{
    int16_t rtn;
    int16_t idx = 1;
    const int8_t *name;

     // 转换为绝对索引
    val_stack_idx = lua_absindex(L, val_stack_idx);

    if (!lua_getstack(L, stack_lvl, ar))
    {
        return RSLT_ERR_INVALID_PARAM;
    }

    // 获取函数引用并压入栈
    lua_getinfo(L, "f", ar);
    if (lua_iscfunction(L, -1)) // 不处理C闭包的上值
    {
        lua_pop(L, 1); // 弹出函数副本
        return RSLT_ERR_INVALID_PARAM;
    }

    while (1)
    {
        name = lua_getupvalue(L, -1, idx++);
        if (name == NULL)
        {
            lua_pop(L, 1); // 弹出函数副本
            return RSLT_ERR_OBJ_NOT_FOUND;
        }

        if (strcmp(name, names[0]) == 0)
        {
            if (names_cnt == 1)
            {
                lua_pushvalue(L, -1); // 复制获取的上值变量
                lua_replace(L, val_stack_idx); // 赋值到变量值位置
            }
            else
            {
                rtn = get_table_member_var(L, names, names_cnt, 1, -1, val_stack_idx);
                if (rtn != RSLT_SUCCESS)
                {
                    lua_pop(L, 1); // 弹出上值变量
                    continue;
                }
            }

            lua_pop(L, 2); // 弹出上值变量与函数副本
            return RSLT_SUCCESS;
        }
        lua_pop(L, 1); // 弹出上值变量
    }
}

static int16_t find_var_val(lua_State *L, lua_Debug *ar, const int8_t *name, uint16_t stack_lvl, int16_t val_stack_idx)
{
    int16_t rtn;
    int8_t **names;
    int16_t names_cnt;

     // 转换为绝对索引
    val_stack_idx = lua_absindex(L, val_stack_idx);

    names = split_var_name(name, &names_cnt);
    if (names == NULL)
    {
        return RSLT_ERR_INVALID_PARAM;
    }
    // 尝试查询顺序：局部变量->上值变量->全局变量
    if ((rtn = get_local_var_by_name(L, ar, stack_lvl, names, names_cnt, val_stack_idx)) != RSLT_SUCCESS)
    {
        if ((rtn = get_upvalue_var_by_name(L, ar, stack_lvl, names, names_cnt, val_stack_idx)) != RSLT_SUCCESS)
        {
            rtn = get_global_var_by_name(L, names, names_cnt, val_stack_idx);
        }
    }

    free_split_var_name(names, names_cnt);
    return rtn;
}

static int16_t push_value_from_string(lua_State *L, const int8_t *value)
{
    if (strcmp(value, "nil") == 0) // 处理nil
    {
        lua_pushnil(L);
        return RSLT_SUCCESS;
    }
    else if (strcmp(value, "true") == 0) // 处理布尔值
    {
        lua_pushboolean(L, 1);
        return RSLT_SUCCESS;
    }
    else if (strcmp(value, "false") == 0)
    {
        lua_pushboolean(L, 0);
        return RSLT_SUCCESS;
    }

    // 处理数字
    int8_t* end;
    double number = strtod(value, &end);
    if (end != value)
    {
        lua_pushnumber(L, number);
        return RSLT_SUCCESS;
    }

    // 处理字符串
    uint16_t len = strlen(value);
    if ((value[0] == '"' && value[len - 1] == '"') || \
        (value[0] == '\'' && value[len - 1] == '\''))
    {
        lua_pushlstring(L, value + 1, len - 2); // 去掉引号
        return RSLT_SUCCESS;
    }

    // 处理引用变量
    lua_Debug ar;
    // 预留栈空间来存储寻到的变量
    lua_pushnil(L);
    int16_t val_stack_idx = lua_gettop(L);
    int16_t rtn = find_var_val(L, &ar, value, 0, val_stack_idx);
    if (rtn == RSLT_SUCCESS)
    {
        return RSLT_SUCCESS;
    }
    lua_pop(L, 1); // 弹出nil

    return RSLT_ERR_DATA_INCORRECT;
}

static int16_t db_get_var_val(lua_State *L, lua_Debug *ar, lc_db_ctrl_t *db_ctrl, lc_db_req_get_var_t *req, lc_db_resp_var_t *resp)
{
    int16_t rtn;

    init_resp_var(resp);
    switch (req->ref_id)
    {
        case LC_DB_VAR_SCOPE_GLOBAL: // 全局变量
            rtn = get_global_var_by_idx(L, req->index, resp);
            break;

        case LC_DB_VAR_SCOPE_LOCAL: // 局部变量
            rtn = get_local_var_by_idx(L, ar, req->stack_lvl, req->index, resp);
            break;

        case LC_DB_VAR_SCOPE_UPVALUE: // 上值
            rtn = get_upvalue_var_by_idx(L, ar, req->stack_lvl, req->index, resp);
            break;

        default: // 参考表
            rtn = get_var_by_refidx(L, req->ref_id, req->index, resp);
            break;
    }

    return rtn;
}

static int16_t db_set_var_val(lua_State *L, lua_Debug *ar, lc_db_ctrl_t *db_ctrl, lc_db_req_set_var_t *req, lc_db_resp_var_t *resp)
{
    int16_t rtn;
    int8_t **names;
    int16_t names_cnt;
    int16_t val_stack_idx;

    init_resp_var(resp);
    names = split_var_name(req->name, &names_cnt);
    if (names == NULL)
    {
        return RSLT_ERR_INVALID_PARAM;
    }
    rtn = push_value_from_string(L, req->new_val);
    if (rtn != RSLT_SUCCESS)
    {
        free_split_var_name(names, names_cnt);
        return rtn;
    }
    val_stack_idx = lua_gettop(L);
    switch (req->ref_id)
    {
        case LC_DB_VAR_SCOPE_GLOBAL: // 全局变量
            rtn = set_global_var_by_name(L, names, names_cnt, val_stack_idx);
            break;

        case LC_DB_VAR_SCOPE_LOCAL: // 局部变量
            rtn = set_local_var_by_name(L, ar, req->stack_lvl, names, names_cnt, val_stack_idx);
            break;

        case LC_DB_VAR_SCOPE_UPVALUE: // 上值
            rtn = set_upvalue_var_by_name(L, ar, req->stack_lvl, names, names_cnt, val_stack_idx);
            break;

        default: // 参考表
            rtn = set_var_by_refname(L, req->ref_id, names, names_cnt, val_stack_idx);
            break;
    }
    if (rtn == RSLT_SUCCESS)
    {
        resp->name = safestd_strdup(names[names_cnt - 1]); // 返回末端变量名
        get_var_value(L, -1, resp); // 处理值
    }
    lua_pop(L, 1); // 弹出值

    free_split_var_name(names, names_cnt);
    return rtn;
}

static int16_t db_get_watch_var_val(lua_State *L, lua_Debug *ar, lc_db_ctrl_t *db_ctrl, lc_db_req_get_watch_var_t *req, lc_db_resp_var_t *resp)
{
    // int16_t rtn;
    // int8_t **names;
    // int16_t names_cnt;
    // int16_t val_stack_idx;

    // init_resp_var(resp);
    // names = split_var_name(req->name, &names_cnt);
    // if (names == NULL)
    // {
    //     return RSLT_ERR_INVALID_PARAM;
    // }
    // // 预留栈空间来存储寻到的变量
    // lua_pushnil(L);
    // val_stack_idx = lua_gettop(L);
    // // 尝试查询顺序本地变量->上值变量->全局变量
    // if (get_local_var_by_name(L, ar, req->stack_lvl, names, names_cnt, val_stack_idx) != RSLT_SUCCESS)
    // {
    //     if (get_upvalue_var_by_name(L, ar, req->stack_lvl, names, names_cnt, val_stack_idx) != RSLT_SUCCESS)
    //     {
    //         rtn = get_global_var_by_name(L, names, names_cnt, val_stack_idx);
    //     }
    // }
    // if (rtn == RSLT_SUCCESS)
    // {
    //     resp->name = safestd_strdup(req->name); // 返回与请求一致的变量名
    //     get_var_value(L, -1, resp); // 处理值
    // }
    // lua_pop(L, 1); // 弹出值

    // free_split_var_name(names, names_cnt);

    int16_t rtn;
    int16_t val_stack_idx;

    init_resp_var(resp);
    // 预留栈空间来存储寻到的变量
    lua_pushnil(L);
    val_stack_idx = lua_gettop(L);
    rtn = find_var_val(L, ar, req->name, req->stack_lvl, val_stack_idx);
    if (rtn == RSLT_SUCCESS)
    {
        resp->name = safestd_strdup(req->name); // 返回与请求一致的变量名
        get_var_value(L, -1, resp); // 处理值
    }
    lua_pop(L, 1); // 弹出nil

    return rtn;
}

static int16_t db_set_watch_var_val(lua_State *L, lua_Debug *ar, lc_db_ctrl_t *db_ctrl, lc_db_req_set_watch_var_t *req, lc_db_resp_var_t *resp)
{
    int16_t rtn;
    int8_t **names;
    int16_t names_cnt;
    int16_t val_stack_idx;

    init_resp_var(resp);
    names = split_var_name(req->name, &names_cnt);
    if (names == NULL)
    {
        return RSLT_ERR_INVALID_PARAM;
    }
    rtn = push_value_from_string(L, req->new_val);
    if (rtn != RSLT_SUCCESS)
    {
        free_split_var_name(names, names_cnt);
        return rtn;
    }
    val_stack_idx = lua_gettop(L);
    // 尝试设置顺序：局部变量->上值变量->全局变量
    if ((rtn = set_local_var_by_name(L, ar, req->stack_lvl, names, names_cnt, val_stack_idx)) != RSLT_SUCCESS)
    {
        if ((rtn = set_upvalue_var_by_name(L, ar, req->stack_lvl, names, names_cnt, val_stack_idx)) != RSLT_SUCCESS)
        {
            rtn = set_global_var_by_name(L, names, names_cnt, val_stack_idx);
        }
    }
    if (rtn == RSLT_SUCCESS)
    {
        resp->name = safestd_strdup(req->name); // 返回与请求一致的变量名
        get_var_value(L, -1, resp); // 处理值
    }
    lua_pop(L, 1); // 弹出值

    free_split_var_name(names, names_cnt);
    return rtn;
}

//---------------------------------------- lua variable ------------------------------------------//

//========================================= db cmd handler =========================================//
// static int16_t db_cmd_func_status(lua_State *L, lua_Debug *ar, lc_db_ctrl_t *db_ctrl, int8_t *req_packet, int8_t **resp_packet)
// {
//     int8_t *dat_p = NULL;

//     // 编码响应数据包
//     int16_t rtn = resp_packet_malloc(resp_packet, &dat_p, sizeof(db_ctrl->status));
//     if (rtn != RSLT_SUCCESS)
//     {
//         return rtn;
//     }

//     stream_write_data(&dat_p, &db_ctrl->status, sizeof(db_ctrl->status));

//     return RSLT_SUCCESS;
// }

static int16_t db_cmd_func_continue(lua_State *L, lua_Debug *ar, lc_db_ctrl_t *db_ctrl, int8_t *req_packet, int8_t **resp_packet)
{
    db_ctrl->status = LC_DB_STATUS_RUNNING;

    if (L == NULL)
    {
        return RSLT_ERR_OBJ_NOT_CREATED;
    }

    // 清除参考表
    remove_var_ref_table(L);

    return RSLT_SUCCESS;
}

static int16_t db_cmd_func_stop(lua_State *L, lua_Debug *ar, lc_db_ctrl_t *db_ctrl, int8_t *req_packet, int8_t **resp_packet)
{
    db_ctrl->status = LC_DB_STATUS_RUN_STOP;

    return RSLT_SUCCESS;
}

static int16_t db_cmd_func_step_in(lua_State *L, lua_Debug *ar, lc_db_ctrl_t *db_ctrl, int8_t *req_packet, int8_t **resp_packet)
{
    db_ctrl->status = LC_DB_STATUS_STEP_IN;

    if (L == NULL)
    {
        return RSLT_ERR_OBJ_NOT_CREATED;
    }

    // 清除参考表
    remove_var_ref_table(L);

    // 设置hook为全触发模式，及时触发
    lc_db_set_hook_mod(db_ctrl, L, LC_DB_HOOK_MOD_FULL, false, false);

    return RSLT_SUCCESS;
}

static int16_t db_cmd_func_step_out(lua_State *L, lua_Debug *ar, lc_db_ctrl_t *db_ctrl, int8_t *req_packet, int8_t **resp_packet)
{
    db_ctrl->status = LC_DB_STATUS_STEP_OUT;
    db_ctrl->step_out_cnt = 0;

    if (L == NULL)
    {
        return RSLT_ERR_OBJ_NOT_CREATED;
    }

    // 清除参考表
    remove_var_ref_table(L);

    // 设置hook为全触发模式，及时触发
    lc_db_set_hook_mod(db_ctrl, L, LC_DB_HOOK_MOD_FULL, false, false);

    return RSLT_SUCCESS;
}

static int16_t db_cmd_func_step_over(lua_State *L, lua_Debug *ar, lc_db_ctrl_t *db_ctrl, int8_t *req_packet, int8_t **resp_packet)
{
    db_ctrl->status = LC_DB_STATUS_STEP_OVER;
    db_ctrl->step_over_cnt = 0;

    if (L == NULL)
    {
        return RSLT_ERR_OBJ_NOT_CREATED;
    }

    // 清除参考表
    remove_var_ref_table(L);

    // 设置hook为全触发模式，及时触发
    lc_db_set_hook_mod(db_ctrl, L, LC_DB_HOOK_MOD_FULL, false, false);

    return RSLT_SUCCESS;
}

static int16_t db_cmd_func_append_bp(lua_State *L, lua_Debug *ar, lc_db_ctrl_t *db_ctrl, int8_t *req_packet, int8_t **resp_packet)
{
    int8_t *dat_p = req_packet + sizeof(lc_cmd_packet_header_t);
    lc_db_bp_info_t *bp_info = (lc_db_bp_info_t *)malloc(sizeof(lc_db_bp_info_t));
    CHECK_MALLOC(bp_info, NULL, NULL);
    bp_info->path = NULL;
    bp_info->condition = NULL;
    uint16_t list_len;

    if (L == NULL)
    {
        return RSLT_ERR_OBJ_NOT_CREATED;
    }

    // 解析请求数据包
    stream_read_string(&dat_p, &bp_info->path); // 断点路径
    CHECK_MALLOC(bp_info->path, free_bp_info, bp_info);
    stream_read_data(&dat_p, &bp_info->line, sizeof(bp_info->line)); // 断点行号
    stream_read_data(&dat_p, &bp_info->enable, sizeof(bp_info->enable)); // 断点是否启用
    stream_read_data(&dat_p, &bp_info->type, sizeof(bp_info->type)); // 断点类型
    stream_read_string(&dat_p, &bp_info->condition); // 断点条件
    CHECK_MALLOC(bp_info->condition, free_bp_info, bp_info);
    // 检查数据包长度是否合法
    if (dat_p - (req_packet + sizeof(lc_cmd_packet_header_t)) > ((lc_cmd_packet_header_t*)req_packet)->dat_len)
    {
        free_bp_info(bp_info);
        return RSLT_ERR_INVALID_PARAM;
    }

    // 添加断点信息到链表中
    if (link_list_append(db_ctrl->bp_list, bp_info) != 0)
    {
        free_bp_info(bp_info);
        return RSLT_ERR_NO_SPACE;
    }

    // 设置hook为全触发模式，及时触发
    lc_db_set_hook_mod(db_ctrl, L, LC_DB_HOOK_MOD_FULL, false, false);

    // 编码响应数据包
    int16_t rtn = resp_packet_malloc(resp_packet, &dat_p, sizeof(list_len));
    if (rtn != RSLT_SUCCESS)
    {
        return rtn;
    }

    list_len = link_list_get_length(db_ctrl->bp_list);
    stream_write_data(&dat_p, &list_len, sizeof(list_len)); // 断点个数

    return RSLT_SUCCESS;
}

static int16_t db_cmd_func_remove_bp(lua_State *L, lua_Debug *ar, lc_db_ctrl_t *db_ctrl, int8_t *req_packet, int8_t **resp_packet)
{
    int8_t *dat_p = req_packet + sizeof(lc_cmd_packet_header_t);
    uint16_t index;
    uint16_t list_len;

    // 解析请求数据包
    stream_read_data(&dat_p, &index, sizeof(index)); // 断点索引
    // 检查数据包长度是否合法
    if (dat_p - (req_packet + sizeof(lc_cmd_packet_header_t)) > ((lc_cmd_packet_header_t*)req_packet)->dat_len)
    {
        return RSLT_ERR_INVALID_PARAM;
    }

    // 删除断点信息
    if (link_list_remove(db_ctrl->bp_list, index) != 0)
    {
        return RSLT_ERR_NO_DATA;
    }

    // 编码响应数据包
    int16_t rtn = resp_packet_malloc(resp_packet, &dat_p, sizeof(list_len));
    if (rtn != RSLT_SUCCESS)
    {
        return rtn;
    }

    list_len = link_list_get_length(db_ctrl->bp_list);
    stream_write_data(&dat_p, &list_len, sizeof(list_len)); // 断点个数

    return RSLT_SUCCESS;
}

static int16_t db_cmd_func_update_bp(lua_State *L, lua_Debug *ar, lc_db_ctrl_t *db_ctrl, int8_t *req_packet, int8_t **resp_packet)
{
//    int16_t rtn = RSLT_SUCCESS;
    int8_t *dat_p = req_packet + sizeof(lc_cmd_packet_header_t);
    lc_db_bp_info_t *bp_info = (lc_db_bp_info_t *)calloc(1, sizeof(lc_db_bp_info_t));
    CHECK_MALLOC(bp_info, NULL, NULL);

    // 解析请求数据包
    uint16_t index;
    stream_read_data(&dat_p, &index, sizeof(index)); // 断点索引
    stream_read_string(&dat_p, &bp_info->path); // 断点路径
    CHECK_MALLOC(bp_info->path, free_bp_info, bp_info);
    stream_read_data(&dat_p, &bp_info->line, sizeof(bp_info->line)); // 断点行号
    stream_read_data(&dat_p, &bp_info->enable, sizeof(bp_info->enable)); // 断点是否启用
    stream_read_data(&dat_p, &bp_info->type, sizeof(bp_info->type)); // 断点类型
    stream_read_string(&dat_p, &bp_info->condition); // 断点条件
    CHECK_MALLOC(bp_info->condition, free_bp_info, bp_info);
    // 检查数据包长度是否合法
    if (dat_p - (req_packet + sizeof(lc_cmd_packet_header_t)) > ((lc_cmd_packet_header_t*)req_packet)->dat_len)
    {
        free_bp_info(bp_info);
        return RSLT_ERR_INVALID_PARAM;
    }

    // 删除旧的断点信息
    if (link_list_remove(db_ctrl->bp_list, index) != 0)
    {
        free_bp_info(bp_info);
        return RSLT_ERR_NO_DATA;
    }

    // 添加新的断点信息到链表中
    if (link_list_insert(db_ctrl->bp_list, index, bp_info) != 0)
    {
        free_bp_info(bp_info);
        return RSLT_ERR_NO_SPACE;
    }

    return RSLT_SUCCESS;
}

static int16_t db_cmd_func_get_bp(lua_State *L, lua_Debug *ar, lc_db_ctrl_t *db_ctrl, int8_t *req_packet, int8_t **resp_packet)
{
    int8_t *dat_p = req_packet + sizeof(lc_cmd_packet_header_t);
    lc_db_bp_info_t *bp_info;
    lc_db_bp_info_t empty_bp_info;
    ZERO_STRUCT(empty_bp_info);
    // empty_bp_info.path = SPACE_STR;
    // empty_bp_info.condition = SPACE_STR;

    // 解析请求数据包
    uint16_t index;
    stream_read_data(&dat_p, &index, sizeof(index)); // 断点索引
    // 检查数据包长度是否合法
    if (dat_p - (req_packet + sizeof(lc_cmd_packet_header_t)) > ((lc_cmd_packet_header_t*)req_packet)->dat_len)
    {
        return RSLT_ERR_INVALID_PARAM;
    }

    // 获取断点信息
    if (link_list_get(db_ctrl->bp_list, index, (void **)&bp_info) != 0)
    {
        // 链表中没有任何断点信息，则返回空的断点信息
        if (index == 0)
        {
            bp_info = &empty_bp_info;
        }
        else
        {
            return RSLT_ERR_NO_DATA;
        }
    }

    // 编码响应数据包
    int16_t rtn = resp_packet_malloc(resp_packet, &dat_p, sizeof(lc_db_bp_info_t) + STR_LENGTH(bp_info->path) + STR_LENGTH(bp_info->condition));
    if (rtn != RSLT_SUCCESS)
    {
        return rtn;
    }

    uint16_t list_len = link_list_get_length(db_ctrl->bp_list);
    stream_write_data(&dat_p, &list_len, sizeof(list_len)); // 断点个数
    stream_write_data(&dat_p, &index, sizeof(index)); // 断点索引
    stream_write_string(&dat_p, bp_info->path);
    stream_write_data(&dat_p, &bp_info->line, sizeof(bp_info->line));
    stream_write_data(&dat_p, &bp_info->enable, sizeof(bp_info->enable));
    stream_write_data(&dat_p, &bp_info->type, sizeof(bp_info->type));
    stream_write_string(&dat_p, bp_info->condition);

    return RSLT_SUCCESS;
}

static int16_t db_cmd_func_clear_bp(lua_State *L, lua_Debug *ar, lc_db_ctrl_t *db_ctrl, int8_t *req_packet, int8_t **resp_packet)
{
    // 清空断点信息
    link_list_clear(db_ctrl->bp_list);

    return RSLT_SUCCESS;
}

static int16_t db_cmd_func_get_stack_info(lua_State *L, lua_Debug *ar, lc_db_ctrl_t *db_ctrl, int8_t *req_packet, int8_t **resp_packet)
{
    int16_t rtn;
    int8_t *dat_p = req_packet + sizeof(lc_cmd_packet_header_t);
    uint16_t stack_lvl;
    lc_db_resp_stack_info_t resp;

    if ((db_ctrl->status < LC_DB_STATUS_ENTRY_STOP))
    {
        return RSLT_ERR_ACCESS_DENIED;
    }

    if (L == NULL || ar == NULL)
    {
        return RSLT_ERR_OBJ_NOT_CREATED;
    }

    ZERO_STRUCT(resp);

    // 解析请求数据包
    stream_read_data(&dat_p, &stack_lvl, sizeof(stack_lvl)); // 获取当前访问的栈层级
    // 检查数据包长度是否合法
    if (dat_p - (req_packet + sizeof(lc_cmd_packet_header_t)) > ((lc_cmd_packet_header_t*)req_packet)->dat_len)
    {
        return RSLT_ERR_INVALID_PARAM;
    }

    // 获取指定栈层次信息
    rtn = db_get_stack_info(L, ar, db_ctrl, stack_lvl, &resp);
    if (rtn != RSLT_SUCCESS)
    {
        free_resp_stack_info(&resp);
        return rtn;
    }

    // 编码响应数据包

    rtn = resp_packet_malloc(resp_packet, &dat_p, sizeof(lc_db_resp_stack_info_t) + STR_LENGTH(resp.path) + STR_LENGTH(resp.func_name));
    if (rtn != RSLT_SUCCESS)
    {
        free_resp_stack_info(&resp);
        return rtn;
    }

    stream_write_data(&dat_p, &resp.stack_depth, sizeof(resp.stack_depth)); // 栈深度
    stream_write_data(&dat_p, &resp.stack_lvl, sizeof(resp.stack_lvl)); // 栈层级
    stream_write_string(&dat_p, resp.path);  // 路径
    stream_write_data(&dat_p, &resp.line, sizeof(resp.line)); // 行号
    stream_write_string(&dat_p, resp.func_name); // 函数名

    free_resp_stack_info(&resp);
    return RSLT_SUCCESS;
}

static int16_t db_cmd_func_get_var(lua_State *L, lua_Debug *ar, lc_db_ctrl_t *db_ctrl, int8_t *req_packet, int8_t **resp_packet)
{
    int16_t rtn;
    int8_t *dat_p = req_packet + sizeof(lc_cmd_packet_header_t);
    lc_db_req_get_var_t req;
    lc_db_resp_var_t resp;

    if ((db_ctrl->status < LC_DB_STATUS_ENTRY_STOP))
    {
        return RSLT_ERR_ACCESS_DENIED;
    }

    if (L == NULL || ar == NULL)
    {
        return RSLT_ERR_OBJ_NOT_CREATED;
    }

    ZERO_STRUCT(req);
    ZERO_STRUCT(resp);

    // 解析请求数据包
    stream_read_data(&dat_p, &req.ref_id, sizeof(req.ref_id)); // 变量引用ID
    stream_read_data(&dat_p, &req.index, sizeof(req.index)); // 变量索引
    stream_read_data(&dat_p, &req.stack_lvl, sizeof(req.stack_lvl)); // 栈层级
    // 检查数据包长度是否合法
    if (dat_p - (req_packet + sizeof(lc_cmd_packet_header_t)) > ((lc_cmd_packet_header_t*)req_packet)->dat_len)
    {
        return RSLT_ERR_INVALID_PARAM;
    }

    // 获取变量信息
    rtn = db_get_var_val(L, ar, db_ctrl, &req, &resp);
    if (rtn != RSLT_SUCCESS)
    {
        free_resp_var(&resp);
        return rtn;
    }

    // 编码响应数据包
    rtn = resp_packet_malloc(resp_packet, &dat_p, sizeof(lc_db_resp_var_t) + STR_LENGTH(resp.name) + STR_LENGTH(resp.val));
    if (rtn != RSLT_SUCCESS)
    {
        free_resp_var(&resp);
        return rtn;
    }

    stream_write_data(&dat_p, &resp.ref_id, sizeof(resp.ref_id)); // 变量引用ID
    stream_write_data(&dat_p, &resp.num, sizeof(resp.num)); // 变量索引
    stream_write_data(&dat_p, &resp.type, sizeof(resp.type)); // 栈层级
    stream_write_string(&dat_p, resp.name); // 变量名称
    stream_write_string(&dat_p, resp.val); // 变量值

    free_resp_var(&resp);
    return RSLT_SUCCESS;
}

static int16_t db_cmd_func_set_var(lua_State *L, lua_Debug *ar, lc_db_ctrl_t *db_ctrl, int8_t *req_packet, int8_t **resp_packet)
{
    int16_t rtn;
    int8_t *dat_p = req_packet + sizeof(lc_cmd_packet_header_t);
    lc_db_req_set_var_t req;
    lc_db_resp_var_t resp;

    if ((db_ctrl->status < LC_DB_STATUS_ENTRY_STOP))
    {
        return RSLT_ERR_ACCESS_DENIED;
    }

    if (L == NULL || ar == NULL)
    {
        return RSLT_ERR_OBJ_NOT_CREATED;
    }

    ZERO_STRUCT(req);
    ZERO_STRUCT(resp);

    // 解析请求数据包
    stream_read_data(&dat_p, &req.ref_id, sizeof(req.ref_id)); // 变量引用ID
    stream_read_data(&dat_p, &req.stack_lvl, sizeof(req.stack_lvl)); // 栈层级
    stream_read_string(&dat_p, &req.name); // 变量名称
    stream_read_string(&dat_p, &req.new_val); // 变量新值
    // 检查数据包长度是否合法
    if (dat_p - (req_packet + sizeof(lc_cmd_packet_header_t)) > ((lc_cmd_packet_header_t*)req_packet)->dat_len)
    {
        free_req_set_var(&req);
        return RSLT_ERR_INVALID_PARAM;
    }

    // 设置变量信息
    rtn = db_set_var_val(L, ar, db_ctrl, &req, &resp);
    free_req_set_var(&req);
    if (rtn!= RSLT_SUCCESS)
    {
        free_resp_var(&resp);
        return rtn;
    }

    // 编码响应数据包
    rtn = resp_packet_malloc(resp_packet, &dat_p, sizeof(lc_db_resp_var_t) + STR_LENGTH(resp.name) + STR_LENGTH(resp.val));
    if (rtn!= RSLT_SUCCESS)
    {
        free_resp_var(&resp);
        return rtn;
    }

    stream_write_data(&dat_p, &resp.ref_id, sizeof(resp.ref_id)); // 变量引用ID
    stream_write_data(&dat_p, &resp.num, sizeof(resp.num)); // 变量索引
    stream_write_data(&dat_p, &resp.type, sizeof(resp.type)); // 栈层级
    stream_write_string(&dat_p, resp.name); // 变量名称
    stream_write_string(&dat_p, resp.val); // 变量值

    free_resp_var(&resp);
    return RSLT_SUCCESS;
}

static int16_t db_cmd_func_get_watch_var(lua_State *L, lua_Debug *ar, lc_db_ctrl_t *db_ctrl, int8_t *req_packet, int8_t **resp_packet)
{
    int16_t rtn;
    int8_t *dat_p = req_packet + sizeof(lc_cmd_packet_header_t);
    lc_db_req_get_watch_var_t req;
    lc_db_resp_var_t resp;

    if ((db_ctrl->status < LC_DB_STATUS_ENTRY_STOP))
    {
        return RSLT_ERR_ACCESS_DENIED;
    }

    if (L == NULL || ar == NULL)
    {
        return RSLT_ERR_OBJ_NOT_CREATED;
    }

    ZERO_STRUCT(req);
    ZERO_STRUCT(resp);

    // 解析请求数据包
    stream_read_data(&dat_p, &req.stack_lvl, sizeof(req.stack_lvl)); // 栈层级
    stream_read_string(&dat_p, &req.name); // 变量名称
    // 检查数据包长度是否合法
    if (dat_p - (req_packet + sizeof(lc_cmd_packet_header_t)) > ((lc_cmd_packet_header_t*)req_packet)->dat_len)
    {
        free_req_get_watch_var(&req);
        return RSLT_ERR_INVALID_PARAM;
    }

    // 获取变量信息
    rtn = db_get_watch_var_val(L, ar, db_ctrl, &req, &resp);
    free_req_get_watch_var(&req);
    if (rtn!= RSLT_SUCCESS)
    {
        free_resp_var(&resp);
        return rtn;
    }

    // 编码响应数据包
    rtn = resp_packet_malloc(resp_packet, &dat_p, sizeof(lc_db_resp_var_t) + STR_LENGTH(resp.name) + STR_LENGTH(resp.val));
    if (rtn!= RSLT_SUCCESS)
    {
        free_resp_var(&resp);
        return rtn;
    }

    stream_write_data(&dat_p, &resp.ref_id, sizeof(resp.ref_id)); // 变量引用ID
    stream_write_data(&dat_p, &resp.num, sizeof(resp.num)); // 变量索引
    stream_write_data(&dat_p, &resp.type, sizeof(resp.type)); // 栈层级
    stream_write_string(&dat_p, resp.name); // 变量名称
    stream_write_string(&dat_p, resp.val); // 变量值

    free_resp_var(&resp);
    return RSLT_SUCCESS;
}

static int16_t db_cmd_func_set_watch_var(lua_State *L, lua_Debug *ar, lc_db_ctrl_t *db_ctrl, int8_t *req_packet, int8_t **resp_packet)
{
    int16_t rtn;
    int8_t *dat_p = req_packet + sizeof(lc_cmd_packet_header_t);
    lc_db_req_set_watch_var_t req;
    lc_db_resp_var_t resp;

    if ((db_ctrl->status < LC_DB_STATUS_ENTRY_STOP))
    {
        return RSLT_ERR_ACCESS_DENIED;
    }

    if (L == NULL || ar == NULL)
    {
        return RSLT_ERR_OBJ_NOT_CREATED;
    }

    ZERO_STRUCT(req);
    ZERO_STRUCT(resp);

    // 解析请求数据包
    stream_read_data(&dat_p, &req.stack_lvl, sizeof(req.stack_lvl)); // 栈层级
    stream_read_string(&dat_p, &req.name); // 变量名称
    stream_read_string(&dat_p, &req.new_val); // 变量新值
    // 检查数据包长度是否合法
    if (dat_p - (req_packet + sizeof(lc_cmd_packet_header_t)) > ((lc_cmd_packet_header_t*)req_packet)->dat_len)
    {
        free_req_set_watch_var(&req);
        return RSLT_ERR_INVALID_PARAM;
    }

    // 获取变量信息
    rtn = db_set_watch_var_val(L, ar, db_ctrl, &req, &resp);
    free_req_set_watch_var(&req);
    if (rtn!= RSLT_SUCCESS)
    {
        free_resp_var(&resp);
        return rtn;
    }

    // 编码响应数据包
    rtn = resp_packet_malloc(resp_packet, &dat_p, sizeof(lc_db_resp_var_t) + STR_LENGTH(resp.name) + STR_LENGTH(resp.val));
    if (rtn!= RSLT_SUCCESS)
    {
        free_resp_var(&resp);
        return rtn;
    }

    stream_write_data(&dat_p, &resp.ref_id, sizeof(resp.ref_id)); // 变量引用ID
    stream_write_data(&dat_p, &resp.num, sizeof(resp.num)); // 变量索引
    stream_write_data(&dat_p, &resp.type, sizeof(resp.type)); // 栈层级
    stream_write_string(&dat_p, resp.name); // 变量名称
    stream_write_string(&dat_p, resp.val); // 变量值

    free_resp_var(&resp);
    return RSLT_SUCCESS;
}
//----------------------------------------- db cmd handler -----------------------------------------//

// 处理调试指令
static int16_t db_cmd_handle(lua_State *L, lua_Debug *ar, lc_db_ctrl_t *db_ctrl)
{
    int16_t rtn = RSLT_SUCCESS;
    int8_t *req_packet;
    int8_t *resp_packet = NULL;
    lc_cmd_packet_header_t *req_header;
    lc_cmd_packet_header_t *resp_header;
    db_cmd_handler_cb_t handler_cb;

    // 从任务请求队列中获取数据包
    if (lc_db_rece_from_req_inner(db_ctrl, &req_packet, 0) == pdPASS)
    {
        // test
        // TEST_IO_HIGH(2);

        req_header = (lc_cmd_packet_header_t *)req_packet;

        if  (req_header->cmd_id >= LC_CMD_DEBUG_ID_START && req_header->cmd_id <= LC_CMD_DEBUG_ID_END)
        {
            if (req_header->rw == LC_CMD_FRAG_RW_READ)
            {
                handler_cb = s_db_mng.rhandler_cb[req_header->cmd_id - LC_CMD_DEBUG_ID_START];
            }
            else
            {
                handler_cb = s_db_mng.whandler_cb[req_header->cmd_id - LC_CMD_DEBUG_ID_START];
            }
            if (handler_cb == NULL)
            {
                rtn = RSLT_ERR_CMD_NOT_SUPPORT;
            }
            else
            {
                rtn = handler_cb(L, ar, db_ctrl, req_packet, &resp_packet);
            }
        }
        else
        {
            rtn = RSLT_ERR_CMD_NOT_SUPPORT;
        }

        if (resp_packet == NULL)
        {
            resp_packet = (int8_t *)malloc(sizeof(lc_cmd_packet_header_t));
            if (resp_packet == NULL)
            {
                // 打印内存申请失败信息

                // 释放请求数据包的内存空间
                free(req_packet);

                // 直接返回导致异步指令处理的线程死等，因此返回空指针
                lc_db_send_to_resp_inner(db_ctrl, NULL, portMAX_DELAY);

                return RSLT_ERR_MALLOC_MEM;
            }
            ((lc_cmd_packet_header_t *)resp_packet)->dat_len = 0;
        }

        resp_header = (lc_cmd_packet_header_t *)resp_packet;
        resp_header->cmd_id = req_header->cmd_id;
        resp_header->result = rtn;

        // 释放请求数据包的内存空间
        free(req_packet);

        // 将响应数据包插入响应队列
        lc_db_send_to_resp_inner(db_ctrl, &resp_packet, portMAX_DELAY);

        // test
        // TEST_IO_LOW(2);
    }

    return rtn;
}

static const int8_t *get_relative_path(const int8_t *path)
{
    const int8_t *rel_path = path;

    if (strncmp(path, "/", 1) == 0)
    {
        rel_path = string_revfindchar(path, '/', 1);
        if (rel_path != NULL)
        {
            rel_path++;
        }
    }
    else if (strncmp(path, "./", 2) == 0)
    {
        rel_path = path + 2;
    }

    return rel_path;
}

static bool compare_breakpoint_path(const int8_t *bp_path, const int8_t *lua_path)
{
    const int8_t *bp_rel_path;
    const int8_t *lua_rel_path;

    if (strncmp(bp_path, "/", 1) == 0 && strncmp(lua_path, "/", 1) == 0)
    {
        // 绝对路径
        if (strcmp(bp_path, lua_path) == 0)
        {
            return true;
        }
    }
    else
    {
        // 相对路径
        bp_rel_path = get_relative_path(bp_path);
        lua_rel_path = get_relative_path(lua_path);
        if (bp_rel_path == NULL || lua_rel_path == NULL)
        {
            return false;
        }

        if (strcmp(bp_rel_path, lua_rel_path) == 0)
        {
            return true;
        }
    }

    return false;
}

static bool func_has_breakpoint(lua_Debug *ar, lc_db_ctrl_t *db_ctrl, const int8_t *exec_path)
{
    int16_t rtn;
    lc_db_bp_info_t *bp_info;
    const int8_t *bp_path;

    rtn = link_list_get_first(db_ctrl->bp_list, (void **)&bp_info);
    while (rtn == 0 && bp_info != NULL)
    {
        // 检查断点是否启用与行号是否匹配
        if (bp_info->enable != 0 && bp_info->line >= ar->linedefined && bp_info->line <= ar->lastlinedefined)
        {
            // 文件名匹配
            if (strlen(bp_info->path) == 0)
            {
                // 未指定文件名，使用当前正在执行的文件名
                bp_path = exec_path;
            }
            else
            {
                bp_path = bp_info->path;
            }

            if (*(ar->source) == '@' && compare_breakpoint_path(bp_path, ar->source + 1))
            {
                return true;
            }
        }

        rtn = link_list_get_next(db_ctrl->bp_list, (void **)&bp_info);
    }

    return false;
}

// 调整hook模式会影响指令的响应速度，已弃用本函数
static void adjust_hook_mod(lua_State *L, lua_Debug *ar, lc_db_ctrl_t *db_ctrl, const int8_t *exec_path)
{
    if (db_ctrl->status == LC_DB_STATUS_RUNNING)
    {
        if (ar->event == LUA_HOOKCALL || ar->event == LUA_HOOKRET)
        {
            lc_db_set_hook_mod(db_ctrl, L, LC_DB_HOOK_MOD_FULL, false, false);
        }
        else
        {
            if (link_list_get_length(db_ctrl->bp_list))
            {
                if (func_has_breakpoint(ar, db_ctrl, exec_path))
                {
                    lc_db_set_hook_mod(db_ctrl, L, LC_DB_HOOK_MOD_FULL, false, false);
                }
                else
                {
                    lc_db_set_hook_mod(db_ctrl, L, LC_DB_HOOK_MOD_MID, false, false);
                }
            }
            else
            {
                // 此处有问题，没断点时响应请求特别慢
                lc_db_set_hook_mod(db_ctrl, L, LC_DB_HOOK_MOD_LITE, false, false);
            }
        }
    }
}

// 检查是否命中断点
static bool is_hit_breakpoint(lua_Debug *ar, lc_db_ctrl_t *db_ctrl, const int8_t *exec_path)
{
    int16_t rtn;
    lc_db_bp_info_t *bp_info;
    const int8_t *bp_path;

    rtn = link_list_get_first(db_ctrl->bp_list, (void **)&bp_info);
    while (rtn == 0 && bp_info != NULL)
    {
        // 检查断点是否启用与行号是否匹配
        if (bp_info->enable != 0 && bp_info->line == ar->currentline)
        {
            // 文件名匹配
            if (strlen(bp_info->path) == 0)
            {
                // 未指定文件名，使用当前正在执行的文件名
                bp_path = exec_path;
            }
            else
            {
                bp_path = bp_info->path;
            }

            if (*(ar->source) == '@' && compare_breakpoint_path(bp_path, ar->source + 1))
            {
                // 断点类型
                if (bp_info->type == LC_DB_BP_TYPE_LINE) // 行断点
                {
                    return true;
                }
                else if (bp_info->type == LC_DB_BP_TYPE_COND) // 条件断点
                {
                    // 执行条件表达式
                    // 待实现

                    return true;
                }
                else if (bp_info->type == LC_DB_BP_TYPE_COND) // 日志断点
                {
                    // 日志输出
                    // 待实现

                    return false;
                }
                else
                {
                    return false;
                }
            }
        }

        rtn = link_list_get_next(db_ctrl->bp_list, (void **)&bp_info);
    }

    return false;
}

/**********************
 *  GLOBAL FUNCTIONS
 **********************/
int16_t lc_db_init(struct lc_task_handle *task_handle_p)
{
    lc_db_ctrl_t *db_ctrl;

    for (int16_t i = 0; i < CFG_TASK_MAX_NUM; i++)
    {
        task_handle_p->task[i].db_ctrl = &s_db_mng.ctrl[i];
    }

    // 注册调试指令处理函数

    s_db_mng.rhandler_cb[LC_CMD_ID_CONTINUE - LC_CMD_DEBUG_ID_START] = NULL;
    s_db_mng.whandler_cb[LC_CMD_ID_CONTINUE - LC_CMD_DEBUG_ID_START] = db_cmd_func_continue;

    s_db_mng.rhandler_cb[LC_CMD_ID_STOP - LC_CMD_DEBUG_ID_START] = NULL;
    s_db_mng.whandler_cb[LC_CMD_ID_STOP - LC_CMD_DEBUG_ID_START] = db_cmd_func_stop;

    s_db_mng.rhandler_cb[LC_CMD_ID_STEP_IN - LC_CMD_DEBUG_ID_START] = NULL;
    s_db_mng.whandler_cb[LC_CMD_ID_STEP_IN - LC_CMD_DEBUG_ID_START] = db_cmd_func_step_in;

    s_db_mng.rhandler_cb[LC_CMD_ID_STEP_OUT - LC_CMD_DEBUG_ID_START] = NULL;
    s_db_mng.whandler_cb[LC_CMD_ID_STEP_OUT - LC_CMD_DEBUG_ID_START] = db_cmd_func_step_out;

    s_db_mng.rhandler_cb[LC_CMD_ID_STEP_OVER - LC_CMD_DEBUG_ID_START] = NULL;
    s_db_mng.whandler_cb[LC_CMD_ID_STEP_OVER - LC_CMD_DEBUG_ID_START] = db_cmd_func_step_over;

    s_db_mng.rhandler_cb[LC_CMD_ID_APPEND_BP - LC_CMD_DEBUG_ID_START] = NULL;
    s_db_mng.whandler_cb[LC_CMD_ID_APPEND_BP - LC_CMD_DEBUG_ID_START] = db_cmd_func_append_bp;

    s_db_mng.rhandler_cb[LC_CMD_ID_REMOVE_BP - LC_CMD_DEBUG_ID_START] = NULL;
    s_db_mng.whandler_cb[LC_CMD_ID_REMOVE_BP - LC_CMD_DEBUG_ID_START] = db_cmd_func_remove_bp;

    s_db_mng.rhandler_cb[LC_CMD_ID_UPDATE_BP - LC_CMD_DEBUG_ID_START] = NULL;
    s_db_mng.whandler_cb[LC_CMD_ID_UPDATE_BP - LC_CMD_DEBUG_ID_START] = db_cmd_func_update_bp;

    s_db_mng.rhandler_cb[LC_CMD_ID_GET_BP - LC_CMD_DEBUG_ID_START] = db_cmd_func_get_bp;
    s_db_mng.whandler_cb[LC_CMD_ID_GET_BP - LC_CMD_DEBUG_ID_START] = NULL;

    s_db_mng.rhandler_cb[LC_CMD_ID_CLEAR_BP - LC_CMD_DEBUG_ID_START] = NULL;
    s_db_mng.whandler_cb[LC_CMD_ID_CLEAR_BP - LC_CMD_DEBUG_ID_START] = db_cmd_func_clear_bp;

    s_db_mng.rhandler_cb[LC_CMD_ID_STACK_INFO - LC_CMD_DEBUG_ID_START] = db_cmd_func_get_stack_info;
    s_db_mng.whandler_cb[LC_CMD_ID_STACK_INFO - LC_CMD_DEBUG_ID_START] = NULL;

    s_db_mng.rhandler_cb[LC_CMD_ID_VAR - LC_CMD_DEBUG_ID_START] = db_cmd_func_get_var;
    s_db_mng.whandler_cb[LC_CMD_ID_VAR - LC_CMD_DEBUG_ID_START] = db_cmd_func_set_var;

    s_db_mng.rhandler_cb[LC_CMD_ID_WATCH_VAR - LC_CMD_DEBUG_ID_START] = db_cmd_func_get_watch_var;
    s_db_mng.whandler_cb[LC_CMD_ID_WATCH_VAR - LC_CMD_DEBUG_ID_START] = db_cmd_func_set_watch_var;


    // 初始化调试管理结构体
    for (int16_t i = 0; i < CFG_TASK_MAX_NUM; i++)
    {
        db_ctrl = &s_db_mng.ctrl[i];
        // 创建请求与响应队列，用于与异步指令任务通信
        db_ctrl->req = xQueueCreate(LC_DB_CMD_QUEUE_LEN, sizeof(void *));
        db_ctrl->resp = xQueueCreate(LC_DB_CMD_QUEUE_LEN, sizeof(void *));
        if (db_ctrl->req == NULL || db_ctrl->resp == NULL)
        {
            return RSLT_ERR_OBJ_CREATED_FAIL;
        }

        // 创建断点链表
        db_ctrl->bp_list = link_list_create(free_bp_info);
        if (db_ctrl->bp_list == NULL)
        {
            return RSLT_ERR_OBJ_CREATED_FAIL;
        }

        db_ctrl->status = LC_DB_STATUS_INVALID;
        db_ctrl->stack_depth = 0;

        // 创建hook的设置锁
        mtx_init(&db_ctrl->hook_mtx, NULL, MUTEX_TYPE_BINARY, 0);
        db_ctrl->modified_hook = true;
        // db_ctrl->is_running_hook = false;
    }

    return RSLT_SUCCESS;
}

int16_t lc_db_reset(uint16_t task_id)
{
    lc_db_ctrl_t *db_ctrl = &s_db_mng.ctrl[task_id];
    int8_t *req_packet;

    // 清空请求队列
    if (lc_db_rece_from_req_inner(db_ctrl, &req_packet, 0) == pdPASS)
    {
        free(req_packet);
    }

    // 清空断点信息
    link_list_clear(db_ctrl->bp_list);

    db_ctrl->status = LC_DB_STATUS_INVALID;
    db_ctrl->stack_depth = 0;

    db_ctrl->modified_hook = true;
    // db_ctrl->is_running_hook = false;

    return RSLT_SUCCESS;
}

int16_t lc_db_task_end_cb(uint16_t task_id)
{
    lc_db_ctrl_t *db_ctrl = &s_db_mng.ctrl[task_id];

    db_ctrl->status = LC_DB_STATUS_INVALID;

    // 任务恢复成release模式时，可能执行发生错误，这时is_running_hook为true，需要清除，不然会导致ACmdThread阻塞
    // db_ctrl->is_running_hook = false;

    return RSLT_SUCCESS;
}

// // 强制设置hook行触发，同时禁止hook的修改，防止hook被修改后，任务线程无法及时进入hook函数处理停止
// void lc_db_term_force_hook(lc_db_ctrl_t *db_ctrl, lua_State *L)
// {
//     mtx_lock(&db_ctrl->hook_mtx);
//     // lua_forcehook(L);
//     db_ctrl->modified_hook = true;
//     lc_db_set_hook_mod(db_ctrl, L, LC_DB_HOOK_MOD_FULL, false, false);
//     db_ctrl->modified_hook = false;
//     mtx_unlock(&db_ctrl->hook_mtx);
// }


void lc_db_set_hook_mod(lc_db_ctrl_t *db_ctrl, lua_State *L, lc_db_hook_mod_t mod, bool start_en, bool end_dis)
{
    mtx_lock(&db_ctrl->hook_mtx);
    if (start_en)
    {
        db_ctrl->modified_hook = true;
    }
    if (db_ctrl->modified_hook)
    {
        switch (mod)
        {
            case LC_DB_HOOK_MOD_NONE:
                lua_sethook(L, NULL, 0, 0); // 取消所有钩子函数
                break;

            case LC_DB_HOOK_MOD_LITE:
                lua_sethook(L, lc_db_hook_cb, LUA_MASKCOUNT, 1000); // 执行1000条指令后调用钩子函数
                break;

            case LC_DB_HOOK_MOD_MID:
                lua_sethook(L, lc_db_hook_cb, LUA_MASKCALL | LUA_MASKRET | LUA_MASKCOUNT, 1000); // 调用、返回、执行1000条指令后调用钩子函数
                break;

            case LC_DB_HOOK_MOD_FULL:
                lua_sethook(L, lc_db_hook_cb, LUA_MASKCALL | LUA_MASKRET | LUA_MASKLINE, 0); // 所有事件后调用钩子函数
                break;

            default:
                break;
        }
    }
    if (end_dis)
    {
        // 禁止hook的修改，防止任务线程无法及时进入hook函数处理停止
        db_ctrl->modified_hook = false;
    }
    mtx_unlock(&db_ctrl->hook_mtx);
}

BaseType_t lc_db_send_to_req(uint16_t task_id, void *packet, TickType_t wait)
{
    return lc_db_send_to_req_inner(&s_db_mng.ctrl[task_id], packet, wait);
}

BaseType_t lc_db_rece_from_resp(uint16_t task_id, void *packet, TickType_t wait)
{
    return lc_db_rece_from_resp_inner(&s_db_mng.ctrl[task_id], packet, wait);
}

#define CHECK_PRE_STOP_TASK(task_ctx) \
    if (task_ctx->status == LC_TASK_STATE_PRE_STOP) \
    { \
        db_ctrl->status = LC_DB_STATUS_INVALID; \
        lua_pushstring(L, INITIATIVE_TERM_THREAD_STR); \
        lua_error(L); \
    }

// 检查优化等级非Debug则退出，当任务状态为预停止时，不能禁用hook，否则会导致任务线程无法及时进入hook函数处理停止
#define CHECK_OPTIMIZE_IS_DEBUG(task_ctx, db_ctrl, L) \
    if (*(task_ctx->optimize) != LC_OPTIMIZE_TYPE_DEBUG) \
    { \
        lc_db_set_hook_mod(db_ctrl, L, LC_DB_HOOK_MOD_NONE, false, false); \
        db_ctrl->status = LC_DB_STATUS_INVALID; \
        return ; \
    }

static void lc_db_honk_cb_inner(lua_State *L, lua_Debug *ar, lc_task_context_t *task_ctx)
{
    lc_db_ctrl_t *db_ctrl = task_ctx->db_ctrl;

    // 检查是否终止任务
    CHECK_PRE_STOP_TASK(task_ctx);

    // 检查非Debug则退出
    CHECK_OPTIMIZE_IS_DEBUG(task_ctx, db_ctrl, L);

    if (db_ctrl->status == LC_DB_STATUS_INVALID)
    {
        // 切换到Debug时初始化状态
        db_ctrl->status = LC_DB_STATUS_RUNNING;
    }

    // lua程序进入点暂停
    if (task_ctx->first_hook)
    {
        db_ctrl->status = LC_DB_STATUS_ENTRY_STOP;
        task_ctx->first_hook = false;
    }

    // 获取当前执行调试信息
    lua_getinfo(L, "Sl", ar);

    // 处理调试指令
    db_cmd_handle(L, ar, db_ctrl);

    // 过滤掉任何与C代码相关的上下文（包括元方法、模块函数等）
    if (strcmp(ar->source, "=[C]") == 0)
    {
        return ;
    }
    // 过滤动态字符串代码段
    if (strstr(ar->short_src, "[string \"") != NULL)
    {
        if (strchr(ar->source, '\n') != NULL || strchr(ar->source, ';') != NULL || strchr(ar->source, '=') != NULL)
        {
            return ;
        }
    }
    // // 简单粗暴过滤掉C代码与动态字符串代码段
    // if (ar->source[0] == '=')
    // {
    //     return;
    // }

    switch (db_ctrl->status)
    {
        case LC_DB_STATUS_STEP_IN:
            if (ar->event == LUA_HOOKLINE)
            {
                db_ctrl->status = LC_DB_STATUS_STEP_IN_STOP;
            }
            break;

        case LC_DB_STATUS_STEP_OUT:
            if (db_ctrl->step_out_cnt <= -1)
            {
                db_ctrl->status = LC_DB_STATUS_STEP_OUT_STOP;
            }
            if (ar->event == LUA_HOOKCALL)
            {
                db_ctrl->step_out_cnt++;
            }
            else if (ar->event == LUA_HOOKRET)
            {
                db_ctrl->step_out_cnt--;
            }
            break;

        case LC_DB_STATUS_STEP_OVER:
            if (ar->event == LUA_HOOKLINE)
            {
                if (db_ctrl->step_over_cnt <= 0)
                {
                    db_ctrl->status = LC_DB_STATUS_STEP_OVER_STOP;
                }
            }
            else if (ar->event == LUA_HOOKCALL)
            {
                db_ctrl->step_over_cnt++;
            }
            else if (ar->event == LUA_HOOKRET)
            {
                db_ctrl->step_over_cnt--;
            }
            break;

        default:
            break;
    }

    // 检查是否命中断点
    if (is_hit_breakpoint(ar, db_ctrl, task_ctx->exec_path))
    {
        db_ctrl->status = LC_DB_STATUS_BREAKPOINT_STOP;
    }

    // 调整hook模式
    // adjust_hook_mod(L, ar, db_ctrl, task_ctx->exec_path); // 调整hook模式会影响指令的响应速度，注释掉

    while (db_ctrl->status >= LC_DB_STATUS_ENTRY_STOP)
    {
        // 检查是否终止任务
        CHECK_PRE_STOP_TASK(task_ctx);

        // 检查非Debug则退出
        CHECK_OPTIMIZE_IS_DEBUG(task_ctx, db_ctrl, L);

        // 等待调试指令
        db_cmd_handle(L, ar, db_ctrl);
    }

}

// 调试钩子回调函数
void lc_db_hook_cb(lua_State *L, lua_Debug *ar)
{
    // 从注册表中获取task_context的指针
    lua_rawgetp(L, LUA_REGISTRYINDEX, &task_context_key);
    if (lua_isnil(L, -1))
    {
        luaL_error(L, "Task context not found in registry.");
        return ;
    }
    lc_task_context_t* task_ctx = (lc_task_context_t*)lua_touserdata(L, -1);
    lua_pop(L, 1);

    // lc_db_ctrl_t *db_ctrl = task_ctx->db_ctrl;

    // db_ctrl->is_running_hook = true;
    lc_db_honk_cb_inner(L, ar, task_ctx);
    // db_ctrl->is_running_hook = false;
}

// // 等待钩子回调函数退出
// void lc_db_wait_hook_exit(lc_db_ctrl_t *db_ctrl)
// {
//     // while (db_ctrl->is_running_hook)
//     while (db_ctrl->status != LC_DB_STATUS_INVALID)
//     {
//         ;
//     }
// }

// 执行sleep lua函数时，无法进入hook回调函数处理指令相关逻辑，需要手动处理
void lc_db_insleep_handle(lua_State *L, struct lc_task_context *task_ctx)
{
    lc_db_ctrl_t *db_ctrl = task_ctx->db_ctrl;

    // 检查是否终止任务
    CHECK_PRE_STOP_TASK(task_ctx);

    // 检查非Debug则退出
    CHECK_OPTIMIZE_IS_DEBUG(task_ctx, db_ctrl, L);

    // 处理调试指令
    db_cmd_handle(L, NULL, db_ctrl);
}
