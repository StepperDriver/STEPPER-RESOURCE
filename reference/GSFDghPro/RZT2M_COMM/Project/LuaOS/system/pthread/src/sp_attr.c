#include "common.h"

#include "freertos_kernel/include/FreeRTOS.h"

#include "su_errno.h"
#include "sp_pthread.h"

int pthread_attr_init(pthread_attr_t *attr)
{
    attr->name[0] = '\0';
    attr->stack_size = CFG_RTOS_THREAD_STACK_SIZE;
    attr->sched_priority = CFG_RTOS_THREAD_PRIORITY;
    attr->initial_state = PTHREAD_INITIAL_STATE_RUN;
    attr->cpuset = PTHREAD_NO_AFFINITY;
    
    return 0;
}

int pthread_attr_destroy(pthread_attr_t *attr)
{
    return 0;
}

int pthread_attr_setname(pthread_attr_t *attr, const char *name)
{
    strncpy(attr->name, name, sizeof(attr->name) - 1);
    attr->name[sizeof(attr->name) - 1] = '\0';
    
    return 0;
}

int pthread_attr_setstacksize(pthread_attr_t *attr, size_t stacksize)
{
    if (stacksize < PTHREAD_STACK_MIN)
    {
        errno = EINVAL;
        return errno;
    }
    
    attr->stack_size = stacksize;
    
    return 0;
}

int pthread_attr_setinitialstate(pthread_attr_t *attr, int initial_state)
{
    if ((initial_state != PTHREAD_INITIAL_STATE_RUN) && (initial_state != PTHREAD_INITIAL_STATE_SUSPEND))
    {
        errno = EINVAL;
        return errno;
    }
    
    attr->initial_state = initial_state;
    
    return 0;
}

int pthread_attr_getstacksize(const pthread_attr_t *attr, size_t *stacksize)
{
    *stacksize = attr->stack_size;
    
    return 0;
}

int pthread_attr_setschedparam(pthread_attr_t *attr, const struct sched_param *param)
{
    if ((param->sched_priority > configMAX_PRIORITIES - 1) || (param->sched_priority < 1))
    {
        errno = EINVAL;
        return errno;
    }

    attr->sched_priority = param->sched_priority;

    return 0;
}

int pthread_attr_getschedparam(const pthread_attr_t *attr, struct sched_param *param)
{
	param->sched_priority = attr->sched_priority;

	return 0;
}

int pthread_attr_setdetachstate(pthread_attr_t *attr, int detachstate)
{
    return 0;
}

int pthread_setcancelstate(int state, int *oldstate)
{
    return 0;
}

int pthread_attr_setaffinity_np(pthread_attr_t *attr, size_t cpusetsize, const cpu_set_t *cpuset)
{
	if ((*cpuset < 0) || (*cpuset > CFG_PROCESSORS_NUM))
    {
		errno = EINVAL;
		return errno;
	}

	attr->cpuset = *cpuset;

	return 0;
}

int pthread_attr_getaffinity_np(const pthread_attr_t *attr, size_t cpusetsize, cpu_set_t *cpuset)
{
	if ((*cpuset < 0) || (*cpuset > CFG_PROCESSORS_NUM))
    {
		errno = EINVAL;
		return errno;
	}

	*cpuset = attr->cpuset;

	return 0;
}
