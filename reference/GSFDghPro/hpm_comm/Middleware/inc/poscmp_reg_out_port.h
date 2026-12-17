#ifndef POSCMP_REG_OUT_PORT_H
#define POSCMP_REG_OUT_PORT_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* EtherCAT / Modbus object accessors. Bind these through poscmp_reg_out_cfg.h. */
uint16_t poscmp_port_get_position_compare_ctrl_20ad(uint16_t axis);
uint16_t poscmp_port_get_position_compare_status_20ae(uint16_t axis);

/* Owned 0x20AE bits: enable and compare-event toggle for each channel. */
#define PCOM20AE_CH1_MASK ((uint16_t)0x0041u)
#define PCOM20AE_CH2_MASK ((uint16_t)0x4100u)

/* Update exactly one channel. Value is already aligned to its 0x20AE bits.
 * This is a read/modify/write operation; call from the serialized bus task.
 */
void poscmp_port_set_position_compare_status_20ae(uint16_t axis,
                                                 uint16_t channel_mask,
                                                 uint16_t value);

#ifdef __cplusplus
}
#endif

#endif /* POSCMP_REG_OUT_PORT_H */
