#include "common.h"

// #include "iardef_attr.h"

#include "lua.h"
#include "freertos_kernel/include/FreeRTOS.h"
#include "freertos_kernel/include/task.h"
#include "sa_freertos.h"

#include <stdint.h>

uint8_t lua_rtos_int_enabled = 1;

// Global state
//static lua_State *gL = NULL;

#if 0
// Define a spinklock for protect critical regions in Lua RTOS
static portMUX_TYPE luartos_spinlock = portMUX_INITIALIZER_UNLOCKED;

// This is for determine if we are in an interrupt
extern unsigned port_interruptNesting[CFG_PROCESSORS_NUM];

void enter_critical_section()
{
	 if (port_interruptNesting[xPortGetCoreID()] != 0)
     {
		 portENTER_CRITICAL_ISR(&luartos_spinlock);
	 } else {
		 portENTER_CRITICAL(&luartos_spinlock);
	 }
}

void exit_critical_section()
{
	if (port_interruptNesting[xPortGetCoreID()] != 0)
    {
		 portEXIT_CRITICAL_ISR(&luartos_spinlock);
	 } else {
		 portEXIT_CRITICAL(&luartos_spinlock);
	 }
}
#endif

void uxSetThreadId(UBaseType_t id)
{
	lua_rtos_tcb_t *lua_rtos_tcb;
	
	// Get Lua RTOS specific TCB parts for current task
	if ((lua_rtos_tcb = pvTaskGetThreadLocalStoragePointer(xTaskGetCurrentTaskHandle(), CFG_THREAD_LOCAL_POINTER_ID)))
    {
		// Store thread id into Lua RTOS specific TCB parts
		lua_rtos_tcb->threadid = id;		
	}
}

UBaseType_t MA_IRAM uxGetThreadId()
{
	lua_rtos_tcb_t *lua_rtos_tcb;
	int threadid = 0;

	// Get Lua RTOS specific TCB parts for current task
	if ((lua_rtos_tcb = pvTaskGetThreadLocalStoragePointer(xTaskGetCurrentTaskHandle(), CFG_THREAD_LOCAL_POINTER_ID)))
    {
		// Get current thread od from Lua RTOS specific TCB parts
		threadid = lua_rtos_tcb->threadid;
	}

	return threadid;
}

void uxSetLuaTaskId(UBaseType_t id)
{
	lua_rtos_tcb_t *lua_rtos_tcb;
	
	// Get Lua RTOS specific TCB parts for current task
	if ((lua_rtos_tcb = pvTaskGetThreadLocalStoragePointer(xTaskGetCurrentTaskHandle(), CFG_THREAD_LOCAL_POINTER_ID)))
    {
		// Store lua task id into Lua RTOS specific TCB parts
		lua_rtos_tcb->luataskid = id;		
	}
}

UBaseType_t MA_IRAM uxGetLuaTaskId()
{
	lua_rtos_tcb_t *lua_rtos_tcb;
	int luataskid = -1;

	// Get Lua RTOS specific TCB parts for current task
	if ((lua_rtos_tcb = pvTaskGetThreadLocalStoragePointer(xTaskGetCurrentTaskHandle(), CFG_THREAD_LOCAL_POINTER_ID)))
    {
		// Get current lua task id from Lua RTOS specific TCB parts
		luataskid = lua_rtos_tcb->luataskid;
	}

	return luataskid;
}

void uxSetLuaState(lua_State* L)
{
	lua_rtos_tcb_t *lua_rtos_tcb;

	// Get Lua RTOS specific TCB parts for current task
	if ((lua_rtos_tcb = pvTaskGetThreadLocalStoragePointer(xTaskGetCurrentTaskHandle(), CFG_THREAD_LOCAL_POINTER_ID)))
    {
		// Store current lua state into Lua RTOS specific TCB parts
		lua_rtos_tcb->L = L;
	}

	// // If this is the first thread (Lua thread) store
	// // state in global state
	// if ((uxGetThreadId() == 1) && (gL == NULL))
    // {
	// 	gL = L;
	// }
}

lua_State* pvGetLuaState()
{
	lua_rtos_tcb_t *lua_rtos_tcb;
	lua_State *L = NULL;

	// Get Lua RTOS specific TCB parts for current task
	if ((lua_rtos_tcb = pvTaskGetThreadLocalStoragePointer(NULL, CFG_THREAD_LOCAL_POINTER_ID)))
    {

		// Get current lua state from Lua RTOS specific TCB parts
		L = lua_rtos_tcb->L;
	}

	// if (L == NULL)
    // {
	// 	L = gL;
	// }

	return L;
}

uint32_t uxGetSignaled(TaskHandle_t h)
{
	lua_rtos_tcb_t *lua_rtos_tcb;
	int signaled = 0;

	// Get Lua RTOS specific TCB parts for current task
	if ((lua_rtos_tcb = pvTaskGetThreadLocalStoragePointer(h, CFG_THREAD_LOCAL_POINTER_ID)))
    {
		// Get current signeled mask from Lua RTOS specific TCB parts
		signaled = lua_rtos_tcb->signaled;
	}

	return signaled;
}

void MA_IRAM uxSetSignaled(TaskHandle_t h, int s)
{
	lua_rtos_tcb_t *lua_rtos_tcb;

	// Get Lua RTOS specific TCB parts for current task
	if ((lua_rtos_tcb = pvTaskGetThreadLocalStoragePointer(h, CFG_THREAD_LOCAL_POINTER_ID)))
    {
		// Store current signaled mask into Lua RTOS specific TCB parts
		lua_rtos_tcb->signaled = s;		
	}
}

uint8_t uxGetCoreID(TaskHandle_t h)
{
	lua_rtos_tcb_t *lua_rtos_tcb;
	int coreid = 0;

	// Get Lua RTOS specific TCB parts for current task
	if ((lua_rtos_tcb = pvTaskGetThreadLocalStoragePointer(h, CFG_THREAD_LOCAL_POINTER_ID)))
    {
		// Get current signeled mask from Lua RTOS specific TCB parts
		coreid = lua_rtos_tcb->coreid;
	}

	return coreid;
}

int uxGetStack(TaskHandle_t h)
{
	lua_rtos_tcb_t *lua_rtos_tcb;
	int stack = 0;

	// Get Lua RTOS specific TCB parts for current task
	if ((lua_rtos_tcb = pvTaskGetThreadLocalStoragePointer(h, CFG_THREAD_LOCAL_POINTER_ID)))
    {
		// Get stack size from Lua RTOS specific TCB parts
		stack = lua_rtos_tcb->stack;
	}

	return stack;
}

void uxSetCoreID(int core)
{
	lua_rtos_tcb_t *lua_rtos_tcb;

	// Get Lua RTOS specific TCB parts for current task
	if ((lua_rtos_tcb = pvTaskGetThreadLocalStoragePointer(NULL, CFG_THREAD_LOCAL_POINTER_ID)))
    {
		// Store current signaled mask into Lua RTOS specific TCB parts
		lua_rtos_tcb->coreid = core;
	}
}

void uxSetStack(int stack)
{
	lua_rtos_tcb_t *lua_rtos_tcb;

	// Get Lua RTOS specific TCB parts for current task
	if ((lua_rtos_tcb = pvTaskGetThreadLocalStoragePointer(NULL, CFG_THREAD_LOCAL_POINTER_ID)))
    {
		// Store stack size into Lua RTOS specific TCB parts
		lua_rtos_tcb->stack = stack;
	}
}
