#include "su_errno.h"
#include "sp_pthread.h"

extern struct mtx once_mtx;

int pthread_once(pthread_once_t *once_control, void (*init_routine)(void))
{
    // Init once_control, if not
    mtx_lock(&once_mtx);

    if (once_control->mutex.sem == NULL)
    {
        mtx_init(&once_control->mutex, NULL, MUTEX_TYPE_BINARY, 0);
    }

    // Excec init_routine, if needed
    if (mtx_trylock(&once_control->mutex))
    {
        init_routine();
    }

    mtx_unlock(&once_mtx);  
    
    return 0;
}
