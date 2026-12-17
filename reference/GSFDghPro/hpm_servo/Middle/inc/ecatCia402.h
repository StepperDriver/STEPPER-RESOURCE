#ifndef _ECAT_CAI402_H_
#define _ECAT_CAI402_H_

#include "misc_basic.h"

#define FIELDBUS_TYPE_ETHERCAT    1

#define FIELDBUS_BUS_TEST         0

typedef struct
{
    uint16_t net_bus_type;          /* 0x2300, 2Byte, R
                                       0: gLinkII
                                       1: EtherCAT */
    uint32_t ecat_bus_period_ns;    /* 0x2302, 4Byte, W, 单位 1ns */
} gs_ecat_ctl_t;



int16_t EcatSevMachine(void *p_sev,int16_t n_axis);
int16_t EcatSevInnData(void *p_sev,int16_t n_axis);

#endif
