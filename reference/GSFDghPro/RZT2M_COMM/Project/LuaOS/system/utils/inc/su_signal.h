#ifndef __SU_SIGNAL_H__
#define __SU_SIGNAL_H__

#define SIGINT  32

typedef void (*sig_t)(int);

#ifndef HAVE_SIG_ATOMIC_T
typedef int sig_atomic_t;
#define HAVE_SIG_ATOMIC_T
#endif

void SIG_DFL(int s);
void SIG_IGN(int s);
void SIG_ERR(int s);

void _signal_init();
sig_t signal(int s, sig_t h);

#endif /* !__SU_SIGNAL_H__ */
