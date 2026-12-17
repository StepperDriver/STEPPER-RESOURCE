#include "su_signal.h"
#include "sp_pthread.h"

void SIG_DFL(int s)
{
    return ;
}

void SIG_IGN(int s)
{
    return ;
}

void SIG_ERR(int s)
{
    return ;
}

void _signal_init() 
{
}

sig_t signal(int s, sig_t h) 
{
    return _pthread_signal(s, h);
}
