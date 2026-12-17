#if NEWLIB_HAVE_SLEEP == 0 || NEWLIB_HAVE_USLEEP == 0

#ifndef __SU_SLEEP_H__
#define __SU_SLEEP_H__

//#include <system/utils/types.h>

#if NEWLIB_HAVE_SLEEP == 0
unsigned sleep(unsigned int secs);
#endif

#if NEWLIB_HAVE_USLEEP == 0
int usleep(unsigned int usec);
#endif

#endif /* !__SU_SLEEP_H__ */

#endif
