#include "probe_reg_touch_probe_port.h"
#include "probe_reg_touch_probe_cfg.h"



uint16_t probe_port_get_touch_probe_function_60b8(uint16_t axis)
{
#ifdef PROBE_PORT_GET_TOUCH_PROBE_FUNCTION_60B8
    return (uint16_t)PROBE_PORT_GET_TOUCH_PROBE_FUNCTION_60B8(axis);
#else
    (void)axis;
    return 0u;
#endif
}

uint16_t probe_port_get_touch_probe_status_60b9(uint16_t axis)
{
#ifdef PROBE_PORT_GET_TOUCH_PROBE_STATUS_60B9
    return (uint16_t)PROBE_PORT_GET_TOUCH_PROBE_STATUS_60B9(axis);
#else
    (void)axis;
    return 0u;
#endif
}

int32_t probe_port_get_touch_probe_pos1_pos_60ba(uint16_t axis)
{
#ifdef PROBE_PORT_GET_TOUCH_PROBE_POS1_POS_60BA
    return (int32_t)PROBE_PORT_GET_TOUCH_PROBE_POS1_POS_60BA(axis);
#else
    (void)axis;
    return 0;
#endif
}

int32_t probe_port_get_touch_probe_pos1_neg_60bb(uint16_t axis)
{
#ifdef PROBE_PORT_GET_TOUCH_PROBE_POS1_NEG_60BB
    return (int32_t)PROBE_PORT_GET_TOUCH_PROBE_POS1_NEG_60BB(axis);
#else
    (void)axis;
    return 0;
#endif
}

int32_t probe_port_get_touch_probe_pos2_pos_60bc(uint16_t axis)
{
#ifdef PROBE_PORT_GET_TOUCH_PROBE_POS2_POS_60BC
    return (int32_t)PROBE_PORT_GET_TOUCH_PROBE_POS2_POS_60BC(axis);
#else
    (void)axis;
    return 0;
#endif
}

int32_t probe_port_get_touch_probe_pos2_neg_60bd(uint16_t axis)
{
#ifdef PROBE_PORT_GET_TOUCH_PROBE_POS2_NEG_60BD
    return (int32_t)PROBE_PORT_GET_TOUCH_PROBE_POS2_NEG_60BD(axis);
#else
    (void)axis;
    return 0;
#endif
}


void probe_port_set_touch_probe_status_60b9(uint16_t axis, uint16_t value)
{
#ifdef PROBE_PORT_SET_TOUCH_PROBE_STATUS_60B9
    PROBE_PORT_SET_TOUCH_PROBE_STATUS_60B9(axis, value);
#else
    (void)axis;
    (void)value;
#endif
}

void probe_port_set_touch_probe_pos1_pos_60ba(uint16_t axis, int32_t value)
{
#ifdef PROBE_PORT_SET_TOUCH_PROBE_POS1_POS_60BA
    PROBE_PORT_SET_TOUCH_PROBE_POS1_POS_60BA(axis, value);
#else
    (void)axis;
    (void)value;
#endif
}

void probe_port_set_touch_probe_pos1_neg_60bb(uint16_t axis, int32_t value)
{
#ifdef PROBE_PORT_SET_TOUCH_PROBE_POS1_NEG_60BB
    PROBE_PORT_SET_TOUCH_PROBE_POS1_NEG_60BB(axis, value);
#else
    (void)axis;
    (void)value;
#endif
}

void probe_port_set_touch_probe_pos2_pos_60bc(uint16_t axis, int32_t value)
{
#ifdef PROBE_PORT_SET_TOUCH_PROBE_POS2_POS_60BC
    PROBE_PORT_SET_TOUCH_PROBE_POS2_POS_60BC(axis, value);
#else
    (void)axis;
    (void)value;
#endif
}

void probe_port_set_touch_probe_pos2_neg_60bd(uint16_t axis, int32_t value)
{
#ifdef PROBE_PORT_SET_TOUCH_PROBE_POS2_NEG_60BD
    PROBE_PORT_SET_TOUCH_PROBE_POS2_NEG_60BD(axis, value);
#else
    (void)axis;
    (void)value;
#endif
}
