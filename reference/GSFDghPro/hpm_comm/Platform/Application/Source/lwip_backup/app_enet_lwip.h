/*
 * Copyright (c) 2024-2025
 * SPDX-License-Identifier: BSD-3-Clause
 *
 * Description: UDP/TCP Application Layer Interface based on LwIP RAW API
 */

#ifndef APP_ENET_LWIP_H
#define APP_ENET_LWIP_H

#include <stdint.h>
#include "lwip/netif.h"
#include "lwip/err.h"

/* ================= 端口与缓存配置宏 ================= */
#define UDP_LOCAL_PORT             5001
#define TCP_LOCAL_PORT             502  // Modbus TCP 标准端口

#define MAX_UDP_QUEUED_PACKETS     8    // UDP 接收队列深度
#define MAX_MODBUS_FRAME_SIZE      260  // Modbus TCP 单帧最大不超过 260 字节
#define CLIENT_RX_BUF_SIZE         512  // 客户端底层流缓存区，必须大于单帧最大长度
#define MAX_TCP_CLIENTS            4    // 允许同时连接的 TCP 客户端数量
#define MAX_APP_MSG_QUEUE          8    // TCP 应用层完整报文消息队列深度

/* ================= UDP 接口 ================= */
void     app_udp_init(void);
uint16_t app_udp_receive(uint8_t *user_buf, uint16_t max_len);
uint16_t app_udp_send(uint8_t *data, uint16_t len);
void     app_udp_set_local_config(const char *ip, const char *netmask, const char *gw, uint16_t port);
void     app_udp_set_local_config_u32( uint32_t ip_u32, uint32_t netmask_u32, uint32_t gw_u32, uint16_t port);

/* ================= TCP 接口 ================= */
void     app_tcp_server_init(void);
uint16_t app_tcp_receive(uint8_t *user_buf, uint16_t max_len);
uint16_t app_tcp_send(uint8_t *data, uint16_t len);
void     app_tcp_set_local_config(const char *ip, const char *netmask, const char *gw, uint16_t port);
void     app_tcp_set_local_config_u32(uint32_t ip_u32, uint32_t netmask_u32, uint32_t gw_u32, uint16_t port); 

#endif /* APP_ENET_LWIP_H */
