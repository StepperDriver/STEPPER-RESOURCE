#include "su_errno.h"
#include <stdlib.h>
#include "sp_pthread.h"

extern struct list thread_list;

void pthread_cleanup_push(void (*routine)(void *), void *arg)
{
    struct pthread *thread;
    struct pthread_clean *clean;
    int res, idx;
    
    // Get current thread
    res = list_get(&thread_list, pthread_self(), (void **)&thread);
    if (res == 0)
    {
        clean =(struct pthread_clean *) malloc(sizeof(struct pthread_clean));
        if (!clean)
        {
            return;
        }
        
        clean->clean = routine;
        clean->args = arg;
        
        list_add(&thread->clean_list, clean, &idx);
    }
}
