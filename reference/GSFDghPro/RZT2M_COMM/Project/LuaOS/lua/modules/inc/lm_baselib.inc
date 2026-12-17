#include "lua.h"
#include "lauxlib.h"

#include "lc_debug.h"
#include "lc_task.h"

#include "bsp_api.h"


int32_t luac(const char *src, const char *dst);

int32_t stackDump(lua_State *L)
{
    int32_t i;
    int32_t top = lua_gettop(L);

    safestd_printf("top %d\n", top);
    safestd_printf("------------------------\n");

    for (i = 1; i <= top; i++)
    {  /* repeat for each level */
      int32_t t = lua_type(L, i);
      switch (t)
      {

        case LUA_TSTRING:  /* strings */
          safestd_printf("%d (%d): ", i, t);
          safestd_printf("`%s'\n", lua_tostring(L, i));
          break;

        case LUA_TBOOLEAN:  /* booleans */
          safestd_printf("%d (%d): ", i, t);
          safestd_printf(lua_toboolean(L, i) ? "true" : "false");
          safestd_printf("\n");
          break;

        case LUA_TNUMBER:  /* numbers */
  		  safestd_printf("%d (%d): ", i, t);
          safestd_printf("%g\n", lua_tonumber(L, i));
          break;

        default:  /* other values */
          safestd_printf("%d (%d): ", i, t);
          safestd_printf("%s\n", lua_typename(L, t));
          break;

      }
    }
    safestd_printf("\n\n");  /* end the listing */

    return 0;
}

static int32_t luaB_try (lua_State *L)
{
	int32_t i, status;

    // At least one function is needed
    luaL_checkany(L, 1);

    // Check that all arguments are functions
    int32_t total = lua_gettop(L);

    for(i=1;i <= total;i++)
    {
    	luaL_checktype(L, i, LUA_TFUNCTION);
    }

    // Call try function
	lua_insert(L, 1);
    if (lua_gettop(L) > 2)
    {
    	lua_insert(L, 1);
    }

    status = lua_pcall(L, 0, 0, 0);
    if ((status != LUA_OK) && (status != LUA_YIELD))
    {
    	// The is an error

    	// Get and parse error message, with format
		// where:line-number error-code:error-message
		//
		// where and line-number are mandatory
		// error-code is optional
		const char *msg = lua_tostring(L, -1);

		const char *whereEnd = NULL;
		const char *lineEnd = NULL;
		const char *messageStart = NULL;;
		int32_t error_code;

		whereEnd = strchr(msg,':');
		if (whereEnd)
        {
			lineEnd = strchr(whereEnd + 1,':');
		}

		if (lineEnd)
        {
			if (!sscanf(lineEnd + 2,"%d:", &error_code))
            {
				error_code = 0;
				messageStart = lineEnd + 2;
			}
            else
            {
				messageStart = strchr(lineEnd + 2,':');
				messageStart++;
			}
		}

		// Remove error message
		lua_pop(L, 1);

		if (lua_gettop(L) > 0)
        {
			// Have catch function
    		// Call catch

    		if (lua_gettop(L) > 1)
            {
    			lua_insert(L, 1);
    		}

    		// Push where (where error occurs)
    		if (whereEnd)
            {
    			lua_pushlstring(L, msg, whereEnd - msg);
    		}
            else
            {
    			lua_pushnil(L);
    		}

            // Push line (line number where error occurs)
    		if (lineEnd)
            {
    			lua_pushlstring(L, whereEnd + 1, lineEnd -whereEnd - 1);
    		}
            else
            {
    			lua_pushnil(L);
    		}

            // Push error code
            if (!error_code)
            {
                // No error code, push nil value
                lua_pushnil(L);
            }
            else
            {
                lua_pushinteger(L, error_code);
            }

            // Push error message
            if (messageStart)
            {
            	lua_pushstring(L, messageStart);
            }
            else
            {
            	lua_pushstring(L, msg);
            }

    		status = lua_pcall(L, 4, 0, 0);
    	    if ((status != LUA_OK) && (status != LUA_YIELD))
            {
    	    	// Catch function has failed, raise an error
				return luaL_error(L, msg);
    	    }
    	}
    }

    if (total == 3)
    {
    	status = lua_pcall(L, 0, 0, 0);
    	if ((status != LUA_OK) && (status != LUA_YIELD))
        {
	    	// Finally function has failed, raise an error
			return luaL_error(L, lua_tostring(L, -1));
    	}
    }

    return 0;
}

static int32_t luaB_compile (lua_State *L)
{
	const char *src = luaL_checkstring(L, 1);
	const char *dst = luaL_optstring(L, 2, "");

	if (strcmp(src, dst) == 0)
    {
		luaL_error(L, "%s and %s are identical. Can't compile.", src, dst);
	}

	if (!*dst)
    {
		char *tmp;

		tmp = malloc(strlen(src) + 2);
		if (!tmp)
        {
			luaL_error(L, "not enough memory");
		}

		strcpy(tmp, src);
		strcat(tmp, "c");

		luac(src, (const char *)tmp);

		free(tmp);
	}
    else
    {
		luac(src, dst);
	}

	return 0;
}


// static int32_t luaB_nop (lua_State *L)
// {
//     return 0;
// }

static int32_t intermitt_sleepms (lua_State *L, int64_t time_ms)
{
    if (time_ms < 0)
    {
        time_ms = 0;
    }

    // 从注册表中获取task_context的指针
    lua_rawgetp(L, LUA_REGISTRYINDEX, &task_context_key);
    if (lua_isnil(L, -1))
    {
        luaL_error(L, "Task context not found in registry.");
        return 0;
    }
    lc_task_context_t* task_ctx = (lc_task_context_t*)lua_touserdata(L, -1);
    lua_pop(L, 1);

    uint32_t record_tick = _pthread_gettick();
    while (1)
    {
        // // 直接结束是否过于粗暴，指令线程还在执行结束指令
        // if (task_ctx->status == LC_TASK_STATE_PRE_STOP)
        // {
        //     lua_pushstring(L, INITIATIVE_TERM_THREAD_STR);
        //     lua_error(L);
        // }
        lc_db_insleep_handle(L, task_ctx);

        int64_t elapsed_ms = (int64_t)(_pthread_gettick() - record_tick) * portTICK_PERIOD_MS;
        if (elapsed_ms >= time_ms)
        {
            break;
        }
        else if (time_ms - elapsed_ms > 10)
        {
            _pthread_sleepms(10);
        }
        else
        {
            _pthread_sleepms(time_ms - elapsed_ms);
        }
    }

    return 0;
}

static int32_t luaB_sleepms (lua_State *L)
{
    int64_t time_ms = (int64_t)luaL_checknumber(L, 1);
    // if (time_ms < 0)
    // {
    //     return 0;
    // }
    // else
    {
        return intermitt_sleepms(L, time_ms);
    }
}

static int32_t luaB_sleep (lua_State *L)
{
    int64_t time_s = (int64_t)luaL_checknumber(L, 1);
    // if (time_s < 0)
    // {
    //     return 0;
    // }
    // else
    {
        return intermitt_sleepms(L, time_s * 1000);
    }
}

void test_io_low(int32_t io_idx)
{
    switch (io_idx)
    {
        case 1:
            R_BSP_PinWrite(BSP_IO_PORT_15_PIN_3, BSP_IO_LEVEL_LOW);
            break;
        case 2:
            R_BSP_PinWrite(BSP_IO_PORT_16_PIN_1, BSP_IO_LEVEL_LOW);
            break;
        case 3:
            R_BSP_PinWrite(BSP_IO_PORT_15_PIN_5, BSP_IO_LEVEL_LOW);
            break;
        case 4:
            R_BSP_PinWrite(BSP_IO_PORT_14_PIN_5, BSP_IO_LEVEL_LOW);
            break;
        default:
            break;
    }
}

void test_io_high(int32_t io_idx)
{
    switch (io_idx)
    {
        case 1:
            R_BSP_PinWrite(BSP_IO_PORT_15_PIN_3, BSP_IO_LEVEL_HIGH);
            break;
        case 2:
            R_BSP_PinWrite(BSP_IO_PORT_16_PIN_1, BSP_IO_LEVEL_HIGH);
            break;
        case 3:
            R_BSP_PinWrite(BSP_IO_PORT_15_PIN_5, BSP_IO_LEVEL_HIGH);
            break;
        case 4:
            R_BSP_PinWrite(BSP_IO_PORT_14_PIN_5, BSP_IO_LEVEL_HIGH);
            break;
        default:
            break;
    }
}

void test_io_toggle(int32_t io_idx)
{
    switch (io_idx)
    {
        case 1:
            R_BSP_PinWrite(BSP_IO_PORT_15_PIN_3, R_BSP_PinRead(BSP_IO_PORT_15_PIN_3) == BSP_IO_LEVEL_HIGH ? BSP_IO_LEVEL_LOW : BSP_IO_LEVEL_HIGH);
            break;
        case 2:
            R_BSP_PinWrite(BSP_IO_PORT_16_PIN_1, R_BSP_PinRead(BSP_IO_PORT_16_PIN_1) == BSP_IO_LEVEL_HIGH ? BSP_IO_LEVEL_LOW : BSP_IO_LEVEL_HIGH);
            break;
        case 3:
            R_BSP_PinWrite(BSP_IO_PORT_15_PIN_5, R_BSP_PinRead(BSP_IO_PORT_15_PIN_5) == BSP_IO_LEVEL_HIGH ? BSP_IO_LEVEL_LOW : BSP_IO_LEVEL_HIGH);
            break;
        case 4:
            R_BSP_PinWrite(BSP_IO_PORT_14_PIN_5, R_BSP_PinRead(BSP_IO_PORT_14_PIN_5) == BSP_IO_LEVEL_HIGH ? BSP_IO_LEVEL_LOW : BSP_IO_LEVEL_HIGH);
            break;
        default:
            break;
    }
}

static int32_t luaB_testiolow(lua_State *L)
{
    // 获取io索引
    int32_t io_idx = luaL_checkinteger(L, 1);
    test_io_low(io_idx);

    return 0;
}

static int32_t luaB_testiohigh(lua_State *L)
{
    // 获取io索引
    int32_t io_idx = luaL_checkinteger(L, 1);
    test_io_high(io_idx);

    return 0;
}

static int32_t luaB_testiotoggle(lua_State *L)
{
    // 获取io索引
    int32_t io_idx = luaL_checkinteger(L, 1);
    test_io_toggle(io_idx);

    return 0;
}

// static int32_t luaB_ledon(lua_State *L)
// {
//     // 获取led索引
//     int32_t led_idx = luaL_checkinteger(L, 1);
//     test_io_low(led_idx);

//     return 0;
// }

// static int32_t luaB_ledoff(lua_State *L)
// {
//     // 获取led索引
//     int32_t led_idx = luaL_checkinteger(L, 1);
//     test_io_high(led_idx);

//     return 0;
// }

// static int32_t luaB_ledtoggle(lua_State *L)
// {
//     // 获取led索引
//     int32_t led_idx = luaL_checkinteger(L, 1);
//     test_io_toggle(led_idx);

//     return 0;
// }
