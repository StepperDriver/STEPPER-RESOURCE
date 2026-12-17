#ifndef POSCMP_REG_OUT_CFG_H
#define POSCMP_REG_OUT_CFG_H

/*
 * Project mapping for the position compare objects.
 *
 * 0x20AD PCOMCNTRL1 "Configures the Position Compare IO Output", UNSIGNED16, RW + RxPDO
 * 0x20AE PCOMSTS    "the Position Compare Status",               UNSIGNED16, RO + TxPDO
 *
 * This file follows the same port-layer style as probe_reg_touch_probe_cfg.h:
 * define POSCMP_PORT_* macros here to bind the driver to your PDO object mirror.
 * If a macro is not defined, poscmp_reg_out_port.c provides a safe stub.
 */

#ifdef POSCMP_OUT_EXAMPLE
#include <stdint.h>
extern uint16_t g_demo_20ad;
extern uint16_t g_demo_20ae;
#define POSCMP_PORT_GET_POSITION_COMPARE_CTRL_20AD(axis)     ((void)(axis), g_demo_20ad)
#define POSCMP_PORT_GET_POSITION_COMPARE_STATUS_20AE(axis)   ((void)(axis), g_demo_20ae)
#define POSCMP_PORT_SET_POSITION_COMPARE_STATUS_20AE(axis, value)   ((void)(axis), g_demo_20ae = (uint16_t)(value))
#endif

#if 1

#include "cia402appl.h"

/*
 * 0x20AD/0x20AE are declared as VALUE_PTR_REMOTE_MEMORY objects, so they are not
 * members of CiA402Objects yet. Add the two members below to CiA402Objects
 * (next to objTouchProbeFunction/objTouchProbeStatus) and keep this mapping,
 * or redirect these macros to your remote-memory / shm accessors.
 *
 *   UINT16 objPositionCompareCtrl;    // 0x20AD
 *   UINT16 objPositionCompareStatus;  // 0x20AE
 */
#define POSCMP_PORT_GET_POSITION_COMPARE_CTRL_20AD(axis)     (LocalAxes[(axis)].Objects.objPosCmpCtl)
#define POSCMP_PORT_GET_POSITION_COMPARE_STATUS_20AE(axis)   (LocalAxes[(axis)].Objects.objPosCmpSts)

#define POSCMP_PORT_SET_POSITION_COMPARE_STATUS_20AE(axis, value) \
    (LocalAxes[(axis)].Objects.objPosCmpSts = (UINT16)(value))

#endif

#endif /* POSCMP_REG_OUT_CFG_H */
