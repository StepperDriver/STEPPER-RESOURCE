#include "su_errno.h"
#include "su_mutex.h"
#include "sp_pthread.h"

extern struct mtx cond_mtx;

int pthread_cond_init(pthread_cond_t *cond, const pthread_condattr_t *attr)
{
	// Atrr values in this implementation are not allowed
	if (attr)
    {
		return EINVAL;
	}

	mtx_lock(&cond_mtx);

	if (cond->referenced > 0)
    {
		mtx_unlock(&cond_mtx);
		return EBUSY;
	}

    if (!cond->mutex.sem)
    {
        mtx_init(&cond->mutex, NULL, MUTEX_TYPE_BINARY, 0);
        if (!cond->mutex.sem)
        {
        	mtx_unlock(&cond_mtx);
        	return ENOMEM;
        }
    }
    else
    {
    	mtx_unlock(&cond_mtx);
    	return EBUSY;
    }
    
    cond->referenced = 0;

    mtx_unlock(&cond_mtx);

	return 0;
}

int pthread_cond_destroy(pthread_cond_t *cond)
{
	mtx_lock(&cond_mtx);

	if (cond->referenced > 0)
    {
		mtx_unlock(&cond_mtx);
		return EBUSY;
	}

    if (cond->mutex.sem)
    {
        mtx_destroy(&cond->mutex);
    }
    else
    {
    	mtx_unlock(&cond_mtx);
    	return EINVAL;
    }

    mtx_unlock(&cond_mtx);
	
	return 0; 
}

int pthread_cond_wait(pthread_cond_t *cond, pthread_mutex_t *mutex)
{
	if (!cond->mutex.sem)
    {
		return EINVAL;
	}

	// At this point cond is protected by mutex, so is not necessary to use
	// cond_mtx
	cond->referenced++;

    // Wait for condition
    mtx_lock(&cond->mutex);

    // If current thread is the first that calls to pthread_cond_wait, lock
    // again for block thread
    if (cond->referenced == 1)
    {
        mtx_lock(&cond->mutex);

    }

    pthread_mutex_unlock(mutex);

    return 0;
}
  
int pthread_cond_timedwait(pthread_cond_t *cond, 
    pthread_mutex_t *mutex, const struct timespec *abstime)
{ 
    
	if (!cond->mutex.sem)
    {
		return EINVAL;
	}

	// At this point cond is protected by mutex, so is not necessary to use
	// cond_mtx
	cond->referenced++;

    // If current thread is the first that calls to pthread_cond_wait, lock
    // again for block thread
    if (cond->referenced == 1)
    {
        mtx_lock(&cond->mutex);
    }

    // Wait for condition
    if (xSemaphoreTake(cond->mutex.sem, (1000 * abstime->tv_sec) / portTICK_PERIOD_MS ) != pdTRUE)
    {
        return ETIMEDOUT;
    }
    
    pthread_mutex_unlock(mutex);
    
    return 0;
}

int pthread_cond_signal(pthread_cond_t *cond)
{
	if (!cond->mutex.sem)
    {
		return EINVAL;
	}

	// At this point cond is protected by mutex, prior to calling pthread_cond_wait or
	// pthread_cond_timedwait. pthread_cond_init / pthread_cond_destroy fails due to
	// cond->referenced > 0, so is not necessary to use cond_mtx
	cond->referenced--;

	// Release cond
	mtx_unlock(&cond->mutex);

    return 0;
}
