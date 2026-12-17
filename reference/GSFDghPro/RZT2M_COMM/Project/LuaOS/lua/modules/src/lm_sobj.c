/*********************
 *      INCLUDES
 *********************/
#include "lm_sobj.h"
#include "objdef.h"
#include "EcatObjTrans.h"

/*********************
 *      DEFINES
 *********************/
#define LM_OBJ_VIRTUAL_TEST_EN 0

/**********************
 *      TYPEDEFS
 **********************/
typedef union
{
    struct
    {
        uint32_t subindex : 8;
        uint32_t index : 16;
        uint32_t rsvd : 8;
    } bit;
    uint32_t all;
} lm_obj_key_t;

typedef enum 
{
    LM_OBJ_VAL_TYPE_NONE = 0,
    LM_OBJ_VAL_TYPE_INT8,
    LM_OBJ_VAL_TYPE_INT16,
    LM_OBJ_VAL_TYPE_INT32,
    LM_OBJ_VAL_TYPE_INT64,
    LM_OBJ_VAL_TYPE_UINT8,
    LM_OBJ_VAL_TYPE_UINT16, 
    LM_OBJ_VAL_TYPE_UINT32,
    LM_OBJ_VAL_TYPE_UINT64,
    LM_OBJ_VAL_TYPE_FLOAT,
    LM_OBJ_VAL_TYPE_DOUBLE,
    LM_OBJ_VAL_TYPE_STRING,
} lm_obj_val_type_t;

typedef union 
{
    int8_t     int8_val;
    int16_t    int16_val;
    int32_t    int32_val;
    int64_t    int64_val;
    uint8_t    uint8_val;
    uint16_t   uint16_val;
    uint32_t   uint32_val;
    uint64_t   uint64_val;
    char*      str_val;    // 字符串需手动管理内存
    float      float_val;
    double     double_val;
} lm_obj_val_t;

typedef struct
{
    lm_obj_key_t key;
    int16_t type;
    lm_obj_val_t val;
    const void *obj_entry;
    uint16_t obj_access;
    uint16_t bit_length;
    bool remote;
} lm_obj_t;

#if LM_OBJ_VIRTUAL_TEST_EN
typedef struct
{
    lm_obj_key_t key;  
    int16_t type;
    lm_obj_val_t val;
} lm_obj_test_item_t;
#endif

/**********************
 *  STATIC VARIABLES
 **********************/
#if LM_OBJ_VIRTUAL_TEST_EN
static int8_t s_test_str[200] = "This is a test string for Sobj module.";
static lm_obj_test_item_t s_test_items[] = 
{
    {{.all = 0x100000}, LM_OBJ_VAL_TYPE_INT8,   {.int8_val = (int8_t)-8}},
    {{.all = 0x100100}, LM_OBJ_VAL_TYPE_INT16,  {.int16_val = -16}},
    {{.all = 0x100200}, LM_OBJ_VAL_TYPE_INT32,  {.int32_val = -32}},
    {{.all = 0x100300}, LM_OBJ_VAL_TYPE_INT64,  {.int64_val = -64}},
    {{.all = 0x100400}, LM_OBJ_VAL_TYPE_UINT8,  {.uint8_val = 8}},
    {{.all = 0x100500}, LM_OBJ_VAL_TYPE_UINT16, {.uint16_val = 16}},
    {{.all = 0x100600}, LM_OBJ_VAL_TYPE_UINT32, {.uint32_val = 32}},
    {{.all = 0x100700}, LM_OBJ_VAL_TYPE_UINT64, {.uint64_val = 64}},
    {{.all = 0x100800}, LM_OBJ_VAL_TYPE_FLOAT,  {.float_val = 3.14f}},
    {{.all = 0x100900}, LM_OBJ_VAL_TYPE_DOUBLE, {.double_val = 3.1415926}},
    {{.all = 0x100A00}, LM_OBJ_VAL_TYPE_STRING, {.str_val = s_test_str}},
};
static int32_t s_test_item_cnt = sizeof(s_test_items) / sizeof(s_test_items[0]);
#endif


/**********************
 *  GLOBAL VARIABLES
 **********************/

/**********************
 *  STATIC FUNCTIONS
 **********************/
static int16_t get_servo_obj_type(lm_obj_t *obj)
{
#if LM_OBJ_VIRTUAL_TEST_EN
    for (int32_t i = 0; i < s_test_item_cnt; i++)
    {
        if (s_test_items[i].key.all == obj->key.all)
        {
            obj->type = s_test_items[i].type;
            return RSLT_SUCCESS;
        }
    }

    return RSLT_ERR_OBJ_NOT_FOUND;
#else
    uint16_t index = obj->key.bit.index;
    uint16_t subindex = obj->key.bit.subindex;
    OBJCONST TOBJECT OBJMEM * volatile pObjEntry;
    if(index >= OBJ_ADPOINTPOS_START_ADDR && index <= OBJ_ADPOINTPOS_END_ADDR) // 不清楚为何这样写，所有的AdpoinPos都是同一类型，数据区也共用？
    {
        pObjEntry = OBJ_GetObjectHandle(OBJ_ADPOINTPOS_START_ADDR);//这个得加互斥锁
    }
    else
    {
        pObjEntry = OBJ_GetObjectHandle(index);//这个得加互斥锁
    }
    obj->obj_entry = pObjEntry;
    if(obj->obj_entry == NULL)
    {
        return RSLT_ERR_OBJ_NOT_FOUND;
    }

    uint8_t obj_code = (pObjEntry->ObjDesc.ObjFlags & OBJFLAGS_OBJCODEMASK) >> OBJFLAGS_OBJCODESHIFT;
    uint16_t max_subindex = (pObjEntry->ObjDesc.ObjFlags & OBJFLAGS_MAXSUBINDEXMASK) >> OBJFLAGS_MAXSUBINDEXSHIFT;
    uint16_t data_type;
    OBJCONST TSDOINFOENTRYDESC OBJMEM *desc = OBJ_GetEntryDesc(pObjEntry, (UINT8)subindex);
    if (obj_code == OBJCODE_VAR && subindex == 0)
    {
        data_type = pObjEntry->ObjDesc.DataType;
    }
    else if ((obj_code == OBJCODE_ARR || obj_code == OBJCODE_REC) && subindex <= max_subindex)
    {
        data_type = desc->DataType;
    }
    else
    {
        return RSLT_ERR_INVALID_PARAM;
    }
    obj->obj_access = desc->ObjAccess;
    obj->bit_length = desc->BitLength;
    obj->remote = desc->core_share_method.bit.ptr_remote;

    switch(data_type)
    {
    case DEFTYPE_INTEGER8:
        obj->type = LM_OBJ_VAL_TYPE_INT8;
        break;

    case DEFTYPE_UNSIGNED8:
        obj->type = LM_OBJ_VAL_TYPE_UINT8;
        break;

    case DEFTYPE_INTEGER16:
        obj->type = LM_OBJ_VAL_TYPE_INT16;
        break;

    case DEFTYPE_UNSIGNED16:
        obj->type = LM_OBJ_VAL_TYPE_UINT16;
        break;

    case DEFTYPE_INTEGER32:
        obj->type = LM_OBJ_VAL_TYPE_INT32;
        break;

    case DEFTYPE_UNSIGNED32:
        obj->type = LM_OBJ_VAL_TYPE_UINT32;
        break;

    case DEFTYPE_INTEGER64:
        obj->type = LM_OBJ_VAL_TYPE_INT64;
        break;

    case DEFTYPE_UNSIGNED64:
        obj->type = LM_OBJ_VAL_TYPE_UINT64;
        break;

    case DEFTYPE_REAL32:
        obj->type = LM_OBJ_VAL_TYPE_FLOAT;
        break;

    case DEFTYPE_REAL64:
        obj->type = LM_OBJ_VAL_TYPE_DOUBLE;
        break;

    // case DEFTYPE_VISIBLESTRING:
    //     obj->type = LM_OBJ_VAL_TYPE_STRING;
    //     break;

    default:
        // 不支持其他数据类型
        return RSLT_ERR_DATA_TYPE_MISMATCH;
    }

    return RSLT_SUCCESS;
#endif
}

static int16_t get_servo_obj_val(lm_obj_t *obj)
{
#if LM_OBJ_VIRTUAL_TEST_EN
    for (int32_t i = 0; i < s_test_item_cnt; i++)
    {
        if (s_test_items[i].key.all == obj->key.all)
        {
            if (obj->type == LM_OBJ_VAL_TYPE_STRING)
            {
                obj->val.str_val = safestd_strdup(s_test_items[i].val.str_val);
            }
            else
            {
                obj->val = s_test_items[i].val;
            }
            return RSLT_SUCCESS;
        }
    }

    return RSLT_ERR_OBJ_NOT_FOUND;
#else
    // 检查访问权限
    if ((obj->obj_access & ACCESS_READ) == 0)
    {
        return RSLT_ERR_ACCESS_DENIED;
    }

    uint16_t index = obj->key.bit.index;
    uint16_t subindex = obj->key.bit.subindex;
    OBJCONST TOBJECT OBJMEM * volatile pObjEntry = (OBJCONST TOBJECT OBJMEM *)obj->obj_entry;
    
    ecatReadObjTrans(index, subindex, 0);

    if (obj->remote == 0)
    {
        if (pObjEntry->pVarPtr == NULL)
        {
            return RSLT_ERR_OBJ_NOT_CREATED;
        }

        int8_t *p_data = (int8_t *)pObjEntry->pVarPtr;
        uint16_t bit_offset = OBJ_GetEntryOffset((UINT8)subindex, pObjEntry); //跳过前面的子索引的大小
        p_data += (bit_offset >> 3);
        
        switch (obj->type)
        {
            case LM_OBJ_VAL_TYPE_INT8:
                obj->val.int8_val = *((int8_t *)p_data);
                break;

            case LM_OBJ_VAL_TYPE_INT16:
                obj->val.int16_val = *((int16_t *)p_data);
                break;

            case LM_OBJ_VAL_TYPE_INT32:
                obj->val.int32_val = *((int32_t *)p_data);
                break;

            case LM_OBJ_VAL_TYPE_INT64:
                obj->val.int64_val = *((int64_t *)p_data);
                break;

            case LM_OBJ_VAL_TYPE_UINT8:
                obj->val.uint8_val = *((uint8_t *)p_data);
                break;

            case LM_OBJ_VAL_TYPE_UINT16:
                obj->val.uint16_val = *((uint16_t *)p_data);
                break;

            case LM_OBJ_VAL_TYPE_UINT32:
                obj->val.uint32_val = *((uint32_t *)p_data);
                break;

            case LM_OBJ_VAL_TYPE_UINT64:
                obj->val.uint64_val = *((uint64_t *)p_data);
                break;

            case LM_OBJ_VAL_TYPE_FLOAT:
                obj->val.float_val = *((float *)p_data);
                break;

            case LM_OBJ_VAL_TYPE_DOUBLE:
                obj->val.double_val = *((double *)p_data);
                break;

            // case LM_OBJ_VAL_TYPE_STRING:
            //     obj->val.str_val = safestd_strdup((int8_t *)p_data);
            //     break;

            default:
                return RSLT_ERR_INVALID_PARAM; // 未知类型
        }
    }
    else
    {            
        if (pObjEntry->AdRead != NULL)
        {
            // 注意读回数据的长度最大不可超过8字节
            if (pObjEntry->AdRead(index, subindex, 0, 0, (uint8_t *)&obj->val.uint64_val, (void *)pObjEntry))
            {
                return RSLT_ERR_READ_DATA;
            }
        }
        else
        {
            return RSLT_ERR_OBJ_NOT_CREATED; 
        }
    }

    return RSLT_SUCCESS;
#endif
}

static int16_t set_servo_obj_val(lm_obj_t *obj)
{
#if LM_OBJ_VIRTUAL_TEST_EN
    for (int32_t i = 0; i < s_test_item_cnt; i++)
    {
        if (s_test_items[i].key.all == obj->key.all)
        {
            if (obj->type == LM_OBJ_VAL_TYPE_STRING)
            {
                int8_t *temp_str = s_test_items[i].val.str_val;
                strncpy(temp_str, obj->val.str_val, sizeof(s_test_str) - 1);
                temp_str[sizeof(s_test_str) - 1] = '\0';
            }
            else
            {
                s_test_items[i].val = obj->val;
            }
            return RSLT_SUCCESS;
        }
    }

    return RSLT_ERR_OBJ_NOT_FOUND;
#else
    // 检查访问权限
    if ((obj->obj_access & ACCESS_WRITE) == 0)
    {
        return RSLT_ERR_ACCESS_DENIED;
    }

    uint16_t index = obj->key.bit.index;
    uint16_t subindex = obj->key.bit.subindex;
    OBJCONST TOBJECT OBJMEM * volatile pObjEntry = (OBJCONST TOBJECT OBJMEM *)obj->obj_entry;

    if (obj->remote == 0)
    {
        if (pObjEntry->pVarPtr == NULL)
        {
            return RSLT_ERR_OBJ_NOT_CREATED;
        }

        int8_t *p_data = (int8_t *)pObjEntry->pVarPtr;
        uint16_t bit_offset = OBJ_GetEntryOffset((UINT8)subindex, pObjEntry); //跳过前面的子索引的大小
        p_data += (bit_offset >> 3);

        switch (obj->type)
        {
            case LM_OBJ_VAL_TYPE_INT8:
                *((int8_t *)p_data) = obj->val.int8_val;
                break;

            case LM_OBJ_VAL_TYPE_INT16:
                *((int16_t *)p_data) = obj->val.int16_val;
                break;

            case LM_OBJ_VAL_TYPE_INT32:
                *((int32_t *)p_data) = obj->val.int32_val;
                break;

            case LM_OBJ_VAL_TYPE_INT64:
                *((int64_t *)p_data) = obj->val.int64_val;
                break;

            case LM_OBJ_VAL_TYPE_UINT8:
                *((uint8_t *)p_data) = obj->val.uint8_val;
                break;

            case LM_OBJ_VAL_TYPE_UINT16:
                *((uint16_t *)p_data) = obj->val.uint16_val;
                break;

            case LM_OBJ_VAL_TYPE_UINT32:
                *((uint32_t *)p_data) = obj->val.uint32_val;
                break;

            case LM_OBJ_VAL_TYPE_UINT64:
                *((uint64_t *)p_data) = obj->val.uint64_val;
                break;

            case LM_OBJ_VAL_TYPE_FLOAT:
                *((float *)p_data) = obj->val.float_val;
                break;

            case LM_OBJ_VAL_TYPE_DOUBLE:
                *((double *)p_data) = obj->val.double_val;
                break;

            // case LM_OBJ_VAL_TYPE_STRING:
            //     strncpy((int8_t *)p_data, obj->val.str_val, obj->bit_length >> 3);
            //     ((int8_t *)p_data)[obj->bit_length >> 3] = '\0';
            //     break;

            default:
                return RSLT_ERR_INVALID_PARAM; // 未知类型
        }
    }
    else
    {            
        if (pObjEntry->AdWrite != NULL)
        {
            // 注意写数据的长度最大不可超过8字节
            if (pObjEntry->AdWrite(index, subindex, 0, 0, (uint8_t *)&obj->val.uint64_val, (void *)pObjEntry))
            {
                return RSLT_ERR_WRITE_DATA;
            }
        }
        else
        {
            return RSLT_ERR_OBJ_NOT_CREATED; 
        }
    }
    
    ecatWriteObjTrans(index, subindex, 0);

    return RSLT_SUCCESS;
#endif
}

static int16_t check_key_valid(lua_State* L, lm_obj_t *obj) 
{
    // 检查key是否为数字
    if (!lua_isinteger(L, 2)) 
    {
        luaL_exception_msg(L, RSLT_ERR_LUA_EXEC_EXCEPTION, "sobj mod: The key must be integer numbers");
        return RSLT_ERR_DATA_INCORRECT;
    }
    
    // 检查key的范围
    obj->key.all = lua_tointeger(L, 2);
#if LM_OBJ_VIRTUAL_TEST_EN
    // if (*key < 0 || *key >= SOBJ_MAX_KEY) 
    // {
    //     luaL_exception_msg(L, RSLT_ERR_LUA_EXEC_EXCEPTION, "sobj mod: The key is out of range");
    //     return RSLT_ERR_OUT_OF_RANGE;
    // }
#else
    uint16_t index = obj->key.bit.index;
    if(index < ECAT_USER_OBJECT_START_INDEX && index != ECAT_USER_OBJECT_OTHER_INDEX)
    {
        luaL_exception_msg(L, RSLT_ERR_LUA_EXEC_EXCEPTION, "sobj mod: The key is out of range");
        return RSLT_ERR_OUT_OF_RANGE;
    }

#endif

    return RSLT_SUCCESS;
}

static int16_t get_obj_type(lua_State* L, lm_obj_t *obj)
{
    int16_t rtn = get_servo_obj_type(obj);
    if (rtn != RSLT_SUCCESS)
    {
        // 获取类型失败
        luaL_exception_msg(L, RSLT_ERR_LUA_EXEC_EXCEPTION, "sobj mod: Get type failed");
    }

    return rtn;
}

static int16_t get_obj_val(lua_State* L, lm_obj_t *obj)
{
    int16_t rtn = get_servo_obj_val(obj);
    if (rtn != RSLT_SUCCESS)
    {
        // 获取值失败
        luaL_exception_msg(L, RSLT_ERR_LUA_EXEC_EXCEPTION, "sobj mod: Get value failed");
    }

    return rtn;
}

static int16_t set_obj_val(lua_State* L, lm_obj_t *obj)
{
    int16_t rtn = set_servo_obj_val(obj);
    if (rtn != RSLT_SUCCESS)
    {
        // 设置值失败
        luaL_exception_msg(L, RSLT_ERR_LUA_EXEC_EXCEPTION, "sobj mod: Set value failed");
    }

    return rtn;
}


static int32_t table_read_callback(lua_State* L) 
{
    int16_t rtn;
    lm_obj_t obj = {0};

    // lm_obj_key_t key = 0;
    // int16_t type = LM_OBJ_VAL_TYPE_NONE;
    // // OBJCONST TOBJECT OBJMEM * volatile pObjEntry = NULL;
    // void *obj_entry = NULL;
    // lm_obj_val_t val;

    // 检查key有效性
    rtn = check_key_valid(L, &obj);
    if (rtn != RSLT_SUCCESS)
    {
        return 0;
    }

    // 获取数据类型
    rtn = get_obj_type(L, &obj);
    if (rtn != RSLT_SUCCESS)
    {
        return 0;
    }

    // 获取数据值
    rtn = get_obj_val(L, &obj);
    if (rtn != RSLT_SUCCESS)
    {
        return 0;
    }

    lm_obj_val_t *val = &obj.val;
    // 根据类型返回value
    switch (obj.type)
    {
        case LM_OBJ_VAL_TYPE_INT8:
            lua_pushinteger(L, val->int8_val);
            break;

        case LM_OBJ_VAL_TYPE_INT16:
            lua_pushinteger(L, val->int16_val);
            break;

        case LM_OBJ_VAL_TYPE_INT32:
            lua_pushinteger(L, val->int32_val);
            break;

        case LM_OBJ_VAL_TYPE_INT64:
            lua_pushinteger(L, val->int64_val);
            break;

        case LM_OBJ_VAL_TYPE_UINT8:
            lua_pushinteger(L, val->uint8_val);
            break;

        case LM_OBJ_VAL_TYPE_UINT16:
            lua_pushinteger(L, val->uint16_val);
            break;

        case LM_OBJ_VAL_TYPE_UINT32:
            lua_pushinteger(L, val->uint32_val);
            break;

        case LM_OBJ_VAL_TYPE_UINT64:
            lua_pushinteger(L, val->uint64_val);
            break;

        case LM_OBJ_VAL_TYPE_FLOAT:
            lua_pushnumber(L, val->float_val);
            break;

        case LM_OBJ_VAL_TYPE_DOUBLE:
            lua_pushnumber(L, val->double_val);
            break;

        case LM_OBJ_VAL_TYPE_STRING:
            if (val->str_val != NULL)
            {
                lua_pushstring(L, val->str_val);
                free(val->str_val); // 动态分配的，需要释放
            }
            else
            {
                lua_pushstring(L, "");
            }
            break;

        default:
            return 0; // 未知类型
    }

    return 1;
}

static int32_t table_write_callback(lua_State* L) 
{
    int16_t rtn;
    lm_obj_t obj = {0};

    // 检查key有效性
    rtn = check_key_valid(L, &obj);
    if (rtn != RSLT_SUCCESS)
    {
        return 0;
    }

    // 获取数据类型
    rtn = get_obj_type(L, &obj);
    if (rtn != RSLT_SUCCESS)
    {
        return 0;
    }

    // 获取栈顶的值类型
    int16_t val_type = lua_type(L, 3);

    // 根据类型获取lua栈中的值
    lm_obj_val_t *val = &obj.val;
    bool is_valid = false;
    switch (obj.type)
    {
        case LM_OBJ_VAL_TYPE_INT8:
            if (val_type == LUA_TNUMBER) 
            {
                val->int8_val = (int8_t)lua_tointeger(L, 3);
                is_valid = true;
            }
            break;

        case LM_OBJ_VAL_TYPE_INT16:
            if (val_type == LUA_TNUMBER) 
            {
                val->int16_val = (int16_t)lua_tointeger(L, 3);
                is_valid = true;
            }
            break;

        case LM_OBJ_VAL_TYPE_INT32:
            if (val_type == LUA_TNUMBER) 
            {
                val->int32_val = (int32_t)lua_tointeger(L, 3);
                is_valid = true;
            }
            break;

        case LM_OBJ_VAL_TYPE_INT64:
            if (val_type == LUA_TNUMBER) 
            {
                val->int64_val = (int64_t)lua_tointeger(L, 3);
                is_valid = true;
            }
            break;

        case LM_OBJ_VAL_TYPE_UINT8:
            if (val_type == LUA_TNUMBER) 
            {
                val->uint8_val = (uint8_t)lua_tointeger(L, 3);
                is_valid = true;
            }
            break;

        case LM_OBJ_VAL_TYPE_UINT16:
            if (val_type == LUA_TNUMBER) 
            {
                val->uint16_val = (uint16_t)lua_tointeger(L, 3);
                is_valid = true;
            }
            break;
            
        case LM_OBJ_VAL_TYPE_UINT32:
            if (val_type == LUA_TNUMBER) 
            {
                val->uint32_val = (uint32_t)lua_tointeger(L, 3);
                is_valid = true;
            }
            break;

        case LM_OBJ_VAL_TYPE_UINT64:
            if (val_type == LUA_TNUMBER) 
            {
                val->uint64_val = (uint64_t)lua_tointeger(L, 3);
                is_valid = true;
            }
            break;

        case LM_OBJ_VAL_TYPE_FLOAT:
            if (val_type == LUA_TNUMBER) 
            {
                val->float_val = (float)lua_tonumber(L, 3);
                is_valid = true;
            }
            break;
            
        case LM_OBJ_VAL_TYPE_DOUBLE:
            if (val_type == LUA_TNUMBER) 
            {
                val->double_val = (double)lua_tonumber(L, 3);
                is_valid = true;
            }
            break;
            
        case LM_OBJ_VAL_TYPE_STRING:
            if (val_type == LUA_TSTRING) 
            {
                val->str_val = safestd_strdup(lua_tostring(L, 3));
                is_valid = true;
            }
            break;

        default:
            return 0; // 未知类型
    }

    if (is_valid == false)
    {
        luaL_exception_msg(L, RSLT_ERR_LUA_EXEC_EXCEPTION, "sobj mod: The type of the written value is inconsistent with the object's type");
        return 0;
    }

    // 设置值到对象中
    rtn = set_obj_val(L, &obj);
    if (obj.type == LM_OBJ_VAL_TYPE_STRING)
    {
        // 字符串类型需要释放内存
        free(val->str_val);
        val->str_val = NULL;
    }

    if (rtn != RSLT_SUCCESS)
    {
        return 0;
    }
    else
    {
        return 1;
    }
}


/**********************
 *  GLOBAL FUNCTIONS
 **********************/
const LUA_REG_TYPE sobj[] = 
{
    { LSTRKEY("__metatable"),	LROVAL(sobj) },
    { LSTRKEY("__index"),       LFUNCVAL(table_read_callback) },
    { LSTRKEY("__newindex"),    LFUNCVAL(table_write_callback) },
	{ LNILKEY, LNILVAL }
};

int luaopen_sobj(lua_State* L) 
{
    return 0;
} 
 
LE_MODULE_REGISTER(SOBJ, sobj, luaopen_sobj);
