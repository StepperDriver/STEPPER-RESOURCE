#include "common.h"

#include "su_errno.h"
#include "sp_pthread.h"

int pthread_create(pthread_t *thread, const pthread_attr_t *attr,
                          void *(*start_routine) (void *), void *args)
{
    
    const char *name = NULL;
	int priority;      // Priority
    int stacksize;     // Stack size
    int initial_state; // Initial state
    int cpu;           // CPU affinity

    int res;

    // Get some arguments need for the thread creation
    if (attr)
    {
        // 判断attr->name是否为非空字符
        if (attr->name[0] != '\0')
        {
            name = attr->name;
        }
        stacksize = attr->stack_size;
        if (stacksize < PTHREAD_STACK_MIN)
        {
            errno = EINVAL;
            return EINVAL;
        }
        priority = attr->sched_priority;
        initial_state = attr->initial_state;
        cpu = attr->cpuset;
    }
    else
    {
        stacksize = CFG_RTOS_THREAD_STACK_SIZE;
        initial_state = PTHREAD_INITIAL_STATE_RUN;
        priority = CFG_RTOS_THREAD_PRIORITY;

        if (CFG_PROCESSORS_NUM > 0)
        {
        	cpu = 0;
        }
        else
        {
        	cpu = PTHREAD_NO_AFFINITY;
        }
    }
     
    // Create a new pthread
    res = _pthread_create(thread, name, priority, stacksize, cpu, initial_state, start_routine, args);
    if (res)
    {
        errno = res;
        return res;
    }
       
    return 0;
}
