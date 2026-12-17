#ifndef _RN_MAILBOX_H_
#define _RN_MAILBOX_H_

#include "d_bsp_api.h"

uint8_t rn_rx_pdu_push_stack(int8_t *data, int8_t region, uint16_t len);
uint8_t rn_tx_pdu_push_stack(int8_t *data, int8_t region, uint16_t len);
void rn_pdu_handler(void);
void rn_pdu_init(void);

#endif
