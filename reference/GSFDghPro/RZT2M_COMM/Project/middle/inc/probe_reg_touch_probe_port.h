#ifndef PROBE_REG_TOUCH_PROBE_PORT_H
#define PROBE_REG_TOUCH_PROBE_PORT_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* EtherCAT object accessors. Bind these through probe_reg_touch_probe_cfg.h. */
uint16_t probe_port_get_touch_probe_function_60b8(uint16_t axis);
uint16_t probe_port_get_touch_probe_status_60b9(uint16_t axis);
int32_t  probe_port_get_touch_probe_pos1_pos_60ba(uint16_t axis);
int32_t  probe_port_get_touch_probe_pos1_neg_60bb(uint16_t axis);
int32_t  probe_port_get_touch_probe_pos2_pos_60bc(uint16_t axis);
int32_t  probe_port_get_touch_probe_pos2_neg_60bd(uint16_t axis);

void probe_port_set_touch_probe_status_60b9(uint16_t axis, uint16_t value);
void probe_port_set_touch_probe_pos1_pos_60ba(uint16_t axis, int32_t value);
void probe_port_set_touch_probe_pos1_neg_60bb(uint16_t axis, int32_t value);
void probe_port_set_touch_probe_pos2_pos_60bc(uint16_t axis, int32_t value);
void probe_port_set_touch_probe_pos2_neg_60bd(uint16_t axis, int32_t value);

#ifdef __cplusplus
}
#endif

#endif /* PROBE_REG_TOUCH_PROBE_PORT_H */
