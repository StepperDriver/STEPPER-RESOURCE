#include "su_errno.h"
#include "sp_pthread.h"

int pthread_join(pthread_t thread, void **value_ptr) 
{
    int res;
    
    res = _pthread_join(thread);
    if (res) 
    {
        errno = res;
        return res;
    }
    
    return 0;
}
