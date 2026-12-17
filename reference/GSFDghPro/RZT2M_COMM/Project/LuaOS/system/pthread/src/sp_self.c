#include "sp_pthread.h"

//#include "iardef_attr.h"

extern UBaseType_t uxGetThreadId();
extern UBaseType_t uxGetLuaTaskId();

pthread_t MA_IRAM pthread_self(void)
{
    return (pthread_t)uxGetThreadId();
}

int MA_IRAM pthread_self_taskid(void)
{
    return uxGetLuaTaskId();
}
