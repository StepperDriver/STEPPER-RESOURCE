/*
 * Copyright (c) 2024-2025
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "drv_enet.h"
#include "hal_enet.h"      /* The Network Abstraction Layer */
#include "misc_export.h"
#include "lwip/udp.h"
#include "lwip/tcp.h"
#include "lwip/pbuf.h"
#include "lwip/sys.h"
#include <string.h>
#include "misc_config.h"
#include "common.h"

/* Ports and Queue Configurations */
#define UDP_LOCAL_PORT             0xFFF2
#define TCP_LOCAL_PORT             502  // Modbus TCP Standard Port
#define MAX_UDP_QUEUED_PACKETS     8
#define MAX_UDP_PAYLOAD_SIZE       ENET_RX_BUFF_SIZE
#define MAX_MODBUS_FRAME_SIZE      260
#define CLIENT_RX_BUF_SIZE         512
#define MAX_TCP_CLIENTS            4
#define MAX_APP_MSG_QUEUE          8

/* Extern declarations for your network interfaces */
extern struct netif gnetif;
extern struct netif g_virtual_netif;

/* HAL Device Instances */
static hal_enet_t udp_dev;
static hal_enet_t tcp_dev;

/* ===================================================================== *
 * 1. UDP Module Implementation (Bound to Main Physical Netif)
 * ===================================================================== */
typedef struct {
    uint8_t data[MAX_UDP_PAYLOAD_SIZE];
    uint16_t len;
    ip_addr_t sender_ip;
    uint16_t sender_port;
} udp_msg_t;

typedef struct {
    udp_msg_t messages[MAX_UDP_QUEUED_PACKETS];
    uint8_t head;
    uint8_t tail;
    uint8_t count;
} udp_rx_queue_t;

static udp_rx_queue_t g_udp_rx_queue = {0};
static struct udp_pcb *app_udp_pcb = NULL;
static ip_addr_t current_active_udp_ip;
static uint16_t  current_active_udp_port = 0;

/* UDP LwIP Receive Callback */
static void app_udp_recv_callback(void *arg, struct udp_pcb *upcb, struct pbuf *p, const ip_addr_t *addr, u16_t port)
{
    uint16_t copy_len;
    udp_msg_t *msg;
    SYS_ARCH_DECL_PROTECT(lev);

    (void)arg;
    (void)upcb;

    if (p == NULL) {
        return;
    }

    SYS_ARCH_PROTECT(lev);    
    uint16_t count = g_udp_rx_queue.head >= g_udp_rx_queue.tail ? (g_udp_rx_queue.head - g_udp_rx_queue.tail) : (MAX_UDP_QUEUED_PACKETS - g_udp_rx_queue.tail + g_udp_rx_queue.head);
    if (count < MAX_UDP_QUEUED_PACKETS - 1) {
    //if (g_udp_rx_queue.count < MAX_UDP_QUEUED_PACKETS) {
        msg = &g_udp_rx_queue.messages[g_udp_rx_queue.head];
        copy_len = (p->tot_len < MAX_UDP_PAYLOAD_SIZE) ? p->tot_len : MAX_UDP_PAYLOAD_SIZE;
        msg->len = copy_len;
        pbuf_copy_partial(p, msg->data, copy_len, 0);
        ip_addr_copy(msg->sender_ip, *addr);
        msg->sender_port = port;
        g_udp_rx_queue.head = (g_udp_rx_queue.head + 1) % MAX_UDP_QUEUED_PACKETS;
        //g_udp_rx_queue.count++;

        // test
        //uint16_t cnt_temp = g_udp_rx_queue.head > g_udp_rx_queue.tail ? (g_udp_rx_queue.head - g_udp_rx_queue.tail) : (MAX_UDP_QUEUED_PACKETS - g_udp_rx_queue.tail + g_udp_rx_queue.head);
        //if (cnt_temp != g_udp_rx_queue.count) {
            //g_udp_rx_queue.count = cnt_temp;
        //}
    }
    SYS_ARCH_UNPROTECT(lev);

    pbuf_free(p);
}
/* UDP HAL Ops Implementation */
static int32_t _udp_receive(hal_enet_t * const me, uint8_t *data, uint32_t max_len)
{
    (void)me;
    udp_msg_t msg = {0};
    uint16_t copy_len = 0;

    SYS_ARCH_DECL_PROTECT(lev);
    SYS_ARCH_PROTECT(lev);
    uint16_t count = g_udp_rx_queue.head >= g_udp_rx_queue.tail ? (g_udp_rx_queue.head - g_udp_rx_queue.tail) : (MAX_UDP_QUEUED_PACKETS - g_udp_rx_queue.tail + g_udp_rx_queue.head);
    if (count > 0) {
    //if (g_udp_rx_queue.count > 0) {
        msg = g_udp_rx_queue.messages[g_udp_rx_queue.tail];
        g_udp_rx_queue.tail = (g_udp_rx_queue.tail + 1) % MAX_UDP_QUEUED_PACKETS;
        //g_udp_rx_queue.count--;
    }
    SYS_ARCH_UNPROTECT(lev);

    if (msg.len > 0) {
        copy_len = (msg.len < max_len) ? msg.len : max_len;
        memcpy(data, msg.data, copy_len);
        ip_addr_copy(current_active_udp_ip, msg.sender_ip);
        current_active_udp_port = msg.sender_port;
    }
    return (copy_len > 0) ? (int32_t)copy_len : 0;
}
static int16_t _udp_send(hal_enet_t * const me, uint8_t *data, uint32_t len)
{
    (void)me;
    if (app_udp_pcb == NULL || current_active_udp_port == 0) return -1;

    struct pbuf *p = pbuf_alloc(PBUF_TRANSPORT, len, PBUF_RAM);
    if (p == NULL) return -1;

    pbuf_take(p, data, len);
    err_t err = udp_sendto(app_udp_pcb, p, &current_active_udp_ip, current_active_udp_port);
    pbuf_free(p);

    return (err == ERR_OK) ? 0 : -1;
}

static int16_t _udp_set_config(hal_enet_t * const me, const char *ip, const char *netmask, const char *gw, uint16_t port)
{
    (void)me;
    ip_addr_t new_ip, new_netmask, new_gw;
    ipaddr_aton(ip, &new_ip);
    ipaddr_aton(netmask, &new_netmask);
    ipaddr_aton(gw, &new_gw);

    netif_set_addr(&gnetif, ip_2_ip4(&new_ip), ip_2_ip4(&new_netmask), ip_2_ip4(&new_gw));

    if (app_udp_pcb != NULL) {
        udp_remove(app_udp_pcb);
    }
    app_udp_pcb = udp_new();
    if (app_udp_pcb != NULL) {
        udp_bind(app_udp_pcb, &gnetif.ip_addr, port);
        udp_recv(app_udp_pcb, app_udp_recv_callback, NULL);
    }
    return 0;
}

static int16_t _udp_set_config_u32(hal_enet_t * const me, uint32_t ip_u32, uint32_t netmask_u32, uint32_t gw_u32, uint16_t port)
{
    (void)me;
    ip4_addr_t new_ip, new_netmask, new_gw;
    new_ip.addr      = lwip_htonl(ip_u32);
    new_netmask.addr = lwip_htonl(netmask_u32);
    new_gw.addr      = lwip_htonl(gw_u32);

    netif_set_addr(&gnetif, &new_ip, &new_netmask, &new_gw);

    if (app_udp_pcb != NULL) {
        udp_remove(app_udp_pcb);
    }
    app_udp_pcb = udp_new();
    if (app_udp_pcb != NULL) {
        udp_bind(app_udp_pcb, &gnetif.ip_addr, port);
        udp_recv(app_udp_pcb, app_udp_recv_callback, NULL);
    }
    return 0;
}

static const hal_enet_ops_t udp_ops = {
    .receive_data   = _udp_receive,
    .send_data      = _udp_send,
    .set_config     = _udp_set_config,
    .set_config_u32 = _udp_set_config_u32,
};

/* ===================================================================== *
 * 2. TCP Module Implementation (Bound to Virtual Netif)
 * ===================================================================== */
typedef struct {
    uint8_t  used;
    struct tcp_pcb *tpcb;
    uint8_t  stream_buf[CLIENT_RX_BUF_SIZE];
    uint16_t stream_len;
} tcp_client_ctx_t;

static tcp_client_ctx_t client_pool[MAX_TCP_CLIENTS];

typedef struct {
    uint8_t  frame_data[MAX_MODBUS_FRAME_SIZE];
    uint16_t frame_len;
    struct tcp_pcb *tpcb;
} app_msg_t;

typedef struct {
    app_msg_t messages[MAX_APP_MSG_QUEUE];
    uint8_t head;
    uint8_t tail;
    uint8_t count;
} app_rx_queue_t;

static app_rx_queue_t g_tcp_app_queue = {0};
static struct tcp_pcb *current_active_tpcb = NULL;
static struct tcp_pcb *app_tcp_server_pcb = NULL;

static tcp_client_ctx_t* alloc_client_ctx(struct tcp_pcb *tpcb)
{
    for (int i = 0; i < MAX_TCP_CLIENTS; i++) {
        if (!client_pool[i].used) {
            client_pool[i].used = 1;
            client_pool[i].tpcb = tpcb;
            client_pool[i].stream_len = 0;
            return &client_pool[i];
        }
    }
    return NULL;
}

static void app_tcp_err_callback(void *arg, err_t err)
{
    tcp_client_ctx_t *ctx = (tcp_client_ctx_t *)arg;
    if (ctx != NULL) {
        ctx->used = 0;
        if (current_active_tpcb == ctx->tpcb) current_active_tpcb = NULL;
    }
}

static err_t app_tcp_recv_callback(void *arg, struct tcp_pcb *tpcb, struct pbuf *p, err_t err)
{
    tcp_client_ctx_t *ctx = (tcp_client_ctx_t *)arg;

    if (p == NULL) {
        if (ctx) ctx->used = 0;
        if (current_active_tpcb == tpcb) current_active_tpcb = NULL;
        tcp_close(tpcb);
        return ERR_OK;
    }

    if (err != ERR_OK || ctx == NULL) {
        pbuf_free(p);
        return ERR_OK;
    }

    if (ctx->stream_len + p->tot_len > CLIENT_RX_BUF_SIZE) {
        pbuf_free(p);
        ctx->used = 0;
        tcp_abort(tpcb);
        return ERR_ABRT;
    }

    pbuf_copy_partial(p, &ctx->stream_buf[ctx->stream_len], p->tot_len, 0);
    ctx->stream_len += p->tot_len;
    tcp_recved(tpcb, p->tot_len);
    pbuf_free(p);

    SYS_ARCH_DECL_PROTECT(lev);

    while (ctx->stream_len >= 6) {
        uint16_t follow_len = (ctx->stream_buf[4] << 8) | ctx->stream_buf[5];
        uint16_t total_frame_len = 6 + follow_len;

        if (total_frame_len > MAX_MODBUS_FRAME_SIZE) {
            ctx->used = 0;
            tcp_abort(tpcb);
            return ERR_ABRT;
        }

        if (ctx->stream_len >= total_frame_len) {
            SYS_ARCH_PROTECT(lev);
            if (g_tcp_app_queue.count < MAX_APP_MSG_QUEUE) {
                app_msg_t *msg = &g_tcp_app_queue.messages[g_tcp_app_queue.head];
                memcpy(msg->frame_data, ctx->stream_buf, total_frame_len);
                msg->frame_len = total_frame_len;
                msg->tpcb = ctx->tpcb;
                g_tcp_app_queue.head = (g_tcp_app_queue.head + 1) % MAX_APP_MSG_QUEUE;
                g_tcp_app_queue.count++;
            }
            SYS_ARCH_UNPROTECT(lev);

            uint16_t remain_len = ctx->stream_len - total_frame_len;
            if (remain_len > 0) {
                memmove(ctx->stream_buf, &ctx->stream_buf[total_frame_len], remain_len);
            }
            ctx->stream_len = remain_len;
        } else {
            break;
        }
    }
    return ERR_OK;
}

static err_t app_tcp_accept_callback(void *arg, struct tcp_pcb *newpcb, err_t err)
{
    if (err != ERR_OK || newpcb == NULL) return ERR_VAL;
    tcp_client_ctx_t *ctx = alloc_client_ctx(newpcb);
    if (ctx == NULL) return ERR_MEM;

    tcp_arg(newpcb, ctx);
    tcp_err(newpcb, app_tcp_err_callback);
    tcp_recv(newpcb, app_tcp_recv_callback);
    return ERR_OK;
}

/* TCP HAL Ops Implementation */
static int32_t _tcp_receive(hal_enet_t * const me, uint8_t *data, uint32_t max_len)
{
    (void)me;
    app_msg_t msg = {0};
    uint16_t copy_len = 0;

    SYS_ARCH_DECL_PROTECT(lev);
    SYS_ARCH_PROTECT(lev);
    if (g_tcp_app_queue.count > 0) {
        msg = g_tcp_app_queue.messages[g_tcp_app_queue.tail];
        g_tcp_app_queue.tail = (g_tcp_app_queue.tail + 1) % MAX_APP_MSG_QUEUE;
        g_tcp_app_queue.count--;
    }
    SYS_ARCH_UNPROTECT(lev);

    if (msg.frame_len > 0 && msg.tpcb != NULL) {
        copy_len = (msg.frame_len < max_len) ? msg.frame_len : max_len;
        memcpy(data, msg.frame_data, copy_len);
        current_active_tpcb = msg.tpcb;
    }
    return (copy_len > 0) ? (int32_t)copy_len : 0;
}

static int16_t _tcp_send(hal_enet_t * const me, uint8_t *data, uint32_t len)
{
    (void)me;
    if (current_active_tpcb == NULL) return -1;
    if (tcp_sndbuf(current_active_tpcb) < len) return -1;

    err_t err = tcp_write(current_active_tpcb, data, len, TCP_WRITE_FLAG_COPY);
    if (err == ERR_OK) {
        tcp_output(current_active_tpcb);
        return 0;
    }
    return -1;
}

static void reset_tcp_server_and_clients(struct netif *netif, uint16_t port)
{
    if (app_tcp_server_pcb != NULL) {
        tcp_close(app_tcp_server_pcb);
        app_tcp_server_pcb = NULL;
    }
    for (int i = 0; i < MAX_TCP_CLIENTS; i++) {
        if (client_pool[i].used && client_pool[i].tpcb != NULL) {
            tcp_abort(client_pool[i].tpcb);
            client_pool[i].used = 0;
        }
    }
    current_active_tpcb = NULL;

    app_tcp_server_pcb = tcp_new();
    if (app_tcp_server_pcb != NULL) {
        if (tcp_bind(app_tcp_server_pcb, &netif->ip_addr, port) == ERR_OK) {
            app_tcp_server_pcb = tcp_listen(app_tcp_server_pcb);
            tcp_accept(app_tcp_server_pcb, app_tcp_accept_callback);
        } else {
            tcp_close(app_tcp_server_pcb);
            app_tcp_server_pcb = NULL;
        }
    }
}

static int16_t _tcp_set_config(hal_enet_t * const me, const char *ip, const char *netmask, const char *gw, uint16_t port)
{
    (void)me;
    ip_addr_t new_ip, new_netmask, new_gw;
    ipaddr_aton(ip, &new_ip);
    ipaddr_aton(netmask, &new_netmask);
    ipaddr_aton(gw, &new_gw);

    netif_set_addr(&g_virtual_netif, ip_2_ip4(&new_ip), ip_2_ip4(&new_netmask), ip_2_ip4(&new_gw));
    reset_tcp_server_and_clients(&g_virtual_netif, port);
    return 0;
}

static int16_t _tcp_set_config_u32(hal_enet_t * const me, uint32_t ip_u32, uint32_t netmask_u32, uint32_t gw_u32, uint16_t port)
{
    (void)me;
    ip4_addr_t new_ip, new_netmask, new_gw;
    new_ip.addr      = lwip_htonl(ip_u32);
    new_netmask.addr = lwip_htonl(netmask_u32);
    new_gw.addr      = lwip_htonl(gw_u32);

    netif_set_addr(&g_virtual_netif, &new_ip, &new_netmask, &new_gw);
    reset_tcp_server_and_clients(&g_virtual_netif, port);
    return 0;
}

static const hal_enet_ops_t tcp_ops = {
    .receive_data   = _tcp_receive,
    .send_data      = _tcp_send,
    .set_config     = _tcp_set_config,
    .set_config_u32 = _tcp_set_config_u32,
};


/* ===================================================================== *
 * 3. Driver Initialization & Registration
 * ===================================================================== */
int16_t drv_enet_init(void)
{
    /* Initialize LwIP UDP PCB */
    app_udp_pcb = udp_new();
    if (app_udp_pcb != NULL) {
        udp_bind(app_udp_pcb, &gnetif.ip_addr, UDP_LOCAL_PORT);
        udp_recv(app_udp_pcb, app_udp_recv_callback, NULL);
    }

    /* Initialize LwIP TCP Server PCB */
    app_tcp_server_pcb = tcp_new();
    if (app_tcp_server_pcb != NULL) {
        if (tcp_bind(app_tcp_server_pcb, &g_virtual_netif.ip_addr, TCP_LOCAL_PORT) == ERR_OK) {
            app_tcp_server_pcb = tcp_listen(app_tcp_server_pcb);
            tcp_accept(app_tcp_server_pcb, app_tcp_accept_callback);
        }
    }

    /* Register to HAL Abstraction Layer */
    hal_enet_register(&udp_dev, DEV_NAME_ENET_UDP, &udp_ops, NULL);
    hal_enet_register(&tcp_dev, DEV_NAME_ENET_TCP, &tcp_ops, NULL);

    return 0; // SERVO_OK
}
// Automatically register driver during system init
MISC_INIT_DEVICE_EXPORT(drv_enet_init);
