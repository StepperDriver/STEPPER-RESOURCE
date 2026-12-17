#ifndef __DRV_SYSCTL_H
#define __DRV_SYSCTL_H

#include "misc_basic.h"
#include "hpm_soc.h"

#ifdef __cplusplus
extern "C" {
#endif


typedef struct drv_sysctrl_data
{
	SYSCTL_Type * base;
	uint32_t core1_entry;

}drv_sysctrl_data_t;






int16_t drv_sysctl_init(void);

#ifdef __cplusplus
}
#endif

#endif
