#include "poscmp_reg_out_port.h"
#include "poscmp_reg_out_cfg.h"



uint16_t poscmp_port_get_position_compare_ctrl_20ad(uint16_t axis)
{
#ifdef POSCMP_PORT_GET_POSITION_COMPARE_CTRL_20AD
    return (uint16_t)POSCMP_PORT_GET_POSITION_COMPARE_CTRL_20AD(axis);
#else
    (void)axis;
    return 0u;
#endif
}

uint16_t poscmp_port_get_position_compare_status_20ae(uint16_t axis)
{
#ifdef POSCMP_PORT_GET_POSITION_COMPARE_STATUS_20AE
    return (uint16_t)POSCMP_PORT_GET_POSITION_COMPARE_STATUS_20AE(axis);
#else
    (void)axis;
    return 0u;
#endif
}

void poscmp_port_set_position_compare_status_20ae(uint16_t axis,
                                                 uint16_t channel_mask,
                                                 uint16_t value)
{
#if defined(POSCMP_PORT_GET_POSITION_COMPARE_STATUS_20AE) && \
    defined(POSCMP_PORT_SET_POSITION_COMPARE_STATUS_20AE)
    uint16_t status;

    /* Reject a whole-word clear or an invalid channel mask. */
    if ((channel_mask != PCOM20AE_CH1_MASK) &&
        (channel_mask != PCOM20AE_CH2_MASK)) {
        return;
    }

    status = poscmp_port_get_position_compare_status_20ae(axis);
    status = (uint16_t)((status & (uint16_t)~channel_mask) |
                        (value & channel_mask));
    POSCMP_PORT_SET_POSITION_COMPARE_STATUS_20AE(axis, status);
#else
    (void)axis;
    (void)channel_mask;
    (void)value;
#endif
}
