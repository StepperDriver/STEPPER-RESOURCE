#ifndef _GS_ETHER_H_
#define _GS_ETHER_H_

#include "d_common_api.h"

DRIVER_HEADER

/*
 * UDP/PDU receive interface.
 * pt: output buffer, must be at least EN_MAX_PACKET_LEN bytes.
 * return: received length, or -1 on error / no data.
 */
int16_t udp_pdu_recv(uint8_t *pt);

/*
 * UDP/PDU send interface.
 * pt: input packet buffer.
 * len: packet length, must not exceed EN_MAX_PACKET_LEN.
 * Region: UDP_MBX_REG / UDP_MBX_RESET_REG / UDP_PDU_REG.
 * return: 0 on success, negative or error code on failure.
 */
int32_t udp_pdu_send(int8_t *pt, uint16_t len, int8_t Region);

/*
 * Check whether mailbox TX queue has free space.
 * return: 0 = available, -1 = full / unavailable.
 */
int16_t gs_getrn_auxthority(void);

/*
 * Check whether MC TX PDU queue has free space.
 * return: 0 = available, -1 = full / unavailable.
 */
int16_t rn_pdo_queuesize(void);

/*
 * Init UDP related packet queues.
 */
void gs_udp_init(void);

DRIVER_FOOTER

#endif /* _D_ETHER_H_ */
