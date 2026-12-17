#ifndef PROBE_REG_TOUCH_PROBE_CFG_H
#define PROBE_REG_TOUCH_PROBE_CFG_H

/*
 * Project mapping for EtherCAT Touch Probe objects.
 *
 * This file follows the same port-layer style as cia402_port_cfg.h:
 * define PROBE_PORT_* macros here to bind the driver to your PDO object mirror.
 * If a macro is not defined, probe_reg_touch_probe_port.c provides a safe stub.
 */

#ifdef PROBE_TOUCH_PROBE_EXAMPLE
#include <stdint.h>
extern uint16_t g_demo_60b8;
extern uint16_t g_demo_60b9;
extern int32_t g_demo_60ba;
extern int32_t g_demo_60bb;
extern int32_t g_demo_60bc;
extern int32_t g_demo_60bd;
#define PROBE_PORT_GET_TOUCH_PROBE_FUNCTION_60B8(axis)   ((void)(axis), g_demo_60b8)
#define PROBE_PORT_GET_TOUCH_PROBE_STATUS_60B9(axis)     ((void)(axis), g_demo_60b9)
#define PROBE_PORT_GET_TOUCH_PROBE_POS1_POS_60BA(axis)   ((void)(axis), g_demo_60ba)
#define PROBE_PORT_GET_TOUCH_PROBE_POS1_NEG_60BB(axis)   ((void)(axis), g_demo_60bb)
#define PROBE_PORT_GET_TOUCH_PROBE_POS2_POS_60BC(axis)   ((void)(axis), g_demo_60bc)
#define PROBE_PORT_GET_TOUCH_PROBE_POS2_NEG_60BD(axis)   ((void)(axis), g_demo_60bd)
#endif

#if 1

#include "cia402appl.h"

/* Example mapping, edit to your project object names. */
#define PROBE_PORT_GET_TOUCH_PROBE_FUNCTION_60B8(axis)   (LocalAxes[(axis)].Objects.objTouchProbeFunction)
#define PROBE_PORT_GET_TOUCH_PROBE_STATUS_60B9(axis)     (LocalAxes[(axis)].Objects.objTouchProbeStatus)
#define PROBE_PORT_GET_TOUCH_PROBE_POS1_POS_60BA(axis)   (LocalAxes[(axis)].Objects.objTouchProbePos1PosValue)
#define PROBE_PORT_GET_TOUCH_PROBE_POS1_NEG_60BB(axis)   (LocalAxes[(axis)].Objects.objTouchProbeFallPos1PosValue)
#define PROBE_PORT_GET_TOUCH_PROBE_POS2_POS_60BC(axis)   (LocalAxes[(axis)].Objects.objTouchProbePos2PosValue)
#define PROBE_PORT_GET_TOUCH_PROBE_POS2_NEG_60BD(axis)   (LocalAxes[(axis)].Objects.objTouchProbeFallPos2PosValue)

#define PROBE_PORT_SET_TOUCH_PROBE_STATUS_60B9(axis, value)     (LocalAxes[(axis)].Objects.objTouchProbeStatus = (UINT16)(value))
#define PROBE_PORT_SET_TOUCH_PROBE_POS1_POS_60BA(axis, value)   (LocalAxes[(axis)].Objects.objTouchProbePos1PosValue = (INT32)(value))
#define PROBE_PORT_SET_TOUCH_PROBE_POS1_NEG_60BB(axis, value)   (LocalAxes[(axis)].Objects.objTouchProbeFallPos1PosValue = (INT32)(value))
#define PROBE_PORT_SET_TOUCH_PROBE_POS2_POS_60BC(axis, value)   (LocalAxes[(axis)].Objects.objTouchProbePos2PosValue = (INT32)(value))
#define PROBE_PORT_SET_TOUCH_PROBE_POS2_NEG_60BD(axis, value)   (LocalAxes[(axis)].Objects.objTouchProbeFallPos2PosValue = (INT32)(value))

#endif

#endif /* PROBE_REG_TOUCH_PROBE_CFG_H */
