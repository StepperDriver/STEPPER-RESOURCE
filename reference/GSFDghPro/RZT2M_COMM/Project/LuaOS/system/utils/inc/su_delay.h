#ifndef __SU_DELAY_H__
#define __SU_DELAY_H__

extern unsigned int _read_core_timer(void);

void delay(unsigned int msec);
void udelay(unsigned int usec);

#endif /* !__SU_DELAY_H__ */
