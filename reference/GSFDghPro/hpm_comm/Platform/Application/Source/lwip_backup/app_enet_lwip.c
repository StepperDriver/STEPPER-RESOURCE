/*
 * Copyright (c) 2024-2025
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "app_enet_lwip.h"
#include "lwip/udp.h"
#include "lwip/tcp.h"
#include "lwip/pbuf.h"
#include "lwip/sys.h"
#include <string.h>

/* Extern declarations for your network interfaces defined in app_net_init.c */
/* Replace 'hpm_netif' with whatever your main physical netif variable is named */
extern struct netif gnetif;       
extern struct netif g_virtual_netif; 

/* ===================================================================== *
 * UDP Module Implementation (Bound to Main Physical Netif)
 * ===================================================================== */
typedef struct {
    struct pbuf *p;       /* LwIP packet pointer */
    ip_addr_t sender_ip;  /* Sender IP address */
    uint16_t sender_port; /* Sender port */
} udp_msg_t;

typedef struct {
    udp_msg_t messages[MAX_UDP_QUEUED_PACKETS];
    uint8_t head;  /* Write index */
    uint8_t tail;  /* Read index */
    uint8_t count; /* Current packet count */
} udp_rx_queue_t;

static udp_rx_queue_t g_udp_rx_queue = { .head = 0, .tail = 0, .count = 0 };
static struct udp_pcb *app_udp_pcb = NULL;

/* Cache the last sender info for echo/reply functionality */
static ip_addr_t current_active_udp_ip;
static uint16_t  current_active_udp_port = 0;

/* UDP low-level receive callback */
static void app_udp_recv_callback(void *arg, struct udp_pcb *upcb, struct pbuf *p, const ip_addr_t *addr, u16_t port)
{
    (void)arg;
    (void)upcb;

    if (p != NULL) {
        if (g_udp_rx_queue.count < MAX_UDP_QUEUED_PACKETS) {
            /* Store pbuf pointer in queue, do not free memory yet */
            g_udp_rx_queue.messages[g_udp_rx_queue.head].p = p;
            ip_addr_copy(g_udp_rx_queue.messages[g_udp_rx_queue.head].sender_ip, *addr);
            g_udp_rx_queue.messages[g_udp_rx_queue.head].sender_port = port;

            g_udp_rx_queue.head = (g_udp_rx_queue.head + 1) % MAX_UDP_QUEUED_PACKETS;
            g_udp_rx_queue.count++;
        } else {
            pbuf_free(p); /* Queue full, drop packet to prevent memory leak */
        }
    }
}

void app_udp_init(void)
{
    app_udp_pcb = udp_new();
    if (app_udp_pcb != NULL) {
        /* BIND SPECIFICALLY TO MAIN PHYSICAL NETIF IP */
        udp_bind(app_udp_pcb, &gnetif.ip_addr, UDP_LOCAL_PORT);
        udp_recv(app_udp_pcb, app_udp_recv_callback, NULL);
    }
}

uint16_t app_udp_receive(uint8_t *user_buf, uint16_t max_len) 
{
    udp_msg_t msg = {0};
    uint16_t copy_len = 0;

    SYS_ARCH_DECL_PROTECT(lev);
    SYS_ARCH_PROTECT(lev);
    if (g_udp_rx_queue.count > 0) {
        msg = g_udp_rx_queue.messages[g_udp_rx_queue.tail];
        g_udp_rx_queue.tail = (g_udp_rx_queue.tail + 1) % MAX_UDP_QUEUED_PACKETS;
        g_udp_rx_queue.count--;
    }
    SYS_ARCH_UNPROTECT(lev);

    if (msg.p != NULL) {
        copy_len = (msg.p->tot_len < max_len) ? msg.p->tot_len : max_len;
        pbuf_copy_partial(msg.p, user_buf, copy_len, 0);
        
        /* Record sender info for potential app_udp_send reply */
        ip_addr_copy(current_active_udp_ip, msg.sender_ip);
        current_active_udp_port = msg.sender_port;
        
        pbuf_free(msg.p);
    }

    return copy_len;
}

uint16_t app_udp_send(uint8_t *data, uint16_t len) 
{
    if (app_udp_pcb == NULL || current_active_udp_port == 0) return ERR_VAL;

    struct pbuf *p = pbuf_alloc(PBUF_TRANSPORT, len, PBUF_RAM);
    if (p == NULL) return ERR_MEM;

    pbuf_take(p, data, len);
    err_t err = udp_sendto(app_udp_pcb, p, &current_active_udp_ip, current_active_udp_port);
    pbuf_free(p);
    
    return err;
}

void app_udp_set_local_config(const char *ip, const char *netmask, const char *gw, uint16_t port) 
{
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
        /* Bind to the newly configured netif IP */
        udp_bind(app_udp_pcb, &gnetif.ip_addr, port);
        udp_recv(app_udp_pcb, app_udp_recv_callback, NULL);
    }
}

void app_udp_set_local_config_u32(uint32_t ip_u32, uint32_t netmask_u32, uint32_t gw_u32, uint16_t port) 
{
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
}

/* ===================================================================== *
 * TCP Module Implementation (Bound to Virtual Netif)
 * ===================================================================== */

/* Client private stream buffer (Solves TCP fragmentation/concatenation) */
typedef struct {
    uint8_t  used;                       /* Is this slot active? */
    struct tcp_pcb *tpcb;                /* Bound TCP control block */
    uint8_t  stream_buf[CLIENT_RX_BUF_SIZE]; /* TCP byte stream buffer */
    uint16_t stream_len;                 /* Current valid data length in buffer */
} tcp_client_ctx_t;

static tcp_client_ctx_t client_pool[MAX_TCP_CLIENTS];

/* App layer thread-safe queue (Guarantees complete Modbus frames) */
typedef struct {
    uint8_t  frame_data[MAX_MODBUS_FRAME_SIZE]; /* Complete frame payload */
    uint16_t frame_len;                         /* Frame payload length */
    struct tcp_pcb *tpcb;                       /* Origin client (for reply) */
} app_msg_t;

typedef struct {
    app_msg_t messages[MAX_APP_MSG_QUEUE];
    uint8_t head;
    uint8_t tail;
    uint8_t count;
} app_rx_queue_t;

static app_rx_queue_t g_tcp_app_queue = {0};

/* Track current active context for app-level sending */
static struct tcp_pcb *current_active_tpcb = NULL;

/* Track the listening server PCB so we can restart it if IP changes */
static struct tcp_pcb *app_tcp_server_pcb = NULL;

/* Allocate a client context from the pool */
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

/* Error callback: Prevents context leak on physical cable disconnect */
static void app_tcp_err_callback(void *arg, err_t err) 
{
    tcp_client_ctx_t *ctx = (tcp_client_ctx_t *)arg;
    if (ctx != NULL) {
        ctx->used = 0; /* Release context pool slot */
        if (current_active_tpcb == ctx->tpcb) {
            current_active_tpcb = NULL;
        }
    }
}

/* Core TCP Receive Callback */
static err_t app_tcp_recv_callback(void *arg, struct tcp_pcb *tpcb, struct pbuf *p, err_t err) 
{
    tcp_client_ctx_t *ctx = (tcp_client_ctx_t *)arg;

    /* 1. Client actively closed connection */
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

    /* 2. Buffer overflow protection */
    if (ctx->stream_len + p->tot_len > CLIENT_RX_BUF_SIZE) {
        pbuf_free(p);
        ctx->used = 0;
        tcp_abort(tpcb); 
        return ERR_ABRT;
    }

    /* 3. Append new fragment data to the client's private stream buffer end */
    pbuf_copy_partial(p, &ctx->stream_buf[ctx->stream_len], p->tot_len, 0);
    ctx->stream_len += p->tot_len;
    
    /* Acknowledge data reception to sender */
    tcp_recved(tpcb, p->tot_len);
    pbuf_free(p); 

    /* 4. Core Parsing Logic: Modbus TCP header requires at least 6 bytes */
    SYS_ARCH_DECL_PROTECT(lev);

    while (ctx->stream_len >= 6) {
        /* Bytes 4 & 5 indicate following data length */
        uint16_t follow_len = (ctx->stream_buf[4] << 8) | ctx->stream_buf[5];
        uint16_t total_frame_len = 6 + follow_len;

        /* Force disconnect if claimed length exceeds maximum Modbus limits */
        if (total_frame_len > MAX_MODBUS_FRAME_SIZE) {
            ctx->used = 0;
            tcp_abort(tpcb);
            return ERR_ABRT;
        }

        /* Check if buffer contains the complete frame */
        if (ctx->stream_len >= total_frame_len) {
            SYS_ARCH_PROTECT(lev);
            if (g_tcp_app_queue.count < MAX_APP_MSG_QUEUE) {
                app_msg_t *msg = &g_tcp_app_queue.messages[g_tcp_app_queue.head];
                
                /* Copy complete frame and record origin tpcb */
                memcpy(msg->frame_data, ctx->stream_buf, total_frame_len);
                msg->frame_len = total_frame_len;
                msg->tpcb = ctx->tpcb;
                
                g_tcp_app_queue.head = (g_tcp_app_queue.head + 1) % MAX_APP_MSG_QUEUE;
                g_tcp_app_queue.count++;
            }
            SYS_ARCH_UNPROTECT(lev);

            /* Critical Cleanup: Remove processed frame from buffer and shift remaining data */
            uint16_t remain_len = ctx->stream_len - total_frame_len;
            if (remain_len > 0) {
                memmove(ctx->stream_buf, &ctx->stream_buf[total_frame_len], remain_len);
            }
            ctx->stream_len = remain_len;
            
        } else {
            /* Data is incomplete (fragmented), break and wait for next TCP callback */
            break;
        }
    }

    return ERR_OK;
}

/* Accept new connection callback */
static err_t app_tcp_accept_callback(void *arg, struct tcp_pcb *newpcb, err_t err) 
{
    if (err != ERR_OK || newpcb == NULL) return ERR_VAL;

    /* Allocate private context for new client */
    tcp_client_ctx_t *ctx = alloc_client_ctx(newpcb);
    if (ctx == NULL) {
        /* Reject if max concurrent clients exceeded */
        return ERR_MEM; 
    }

    tcp_arg(newpcb, ctx); 
    tcp_err(newpcb, app_tcp_err_callback); 
    tcp_recv(newpcb, app_tcp_recv_callback);
    return ERR_OK;
}

void app_tcp_server_init(void) 
{
    app_tcp_server_pcb = tcp_new();
    if (app_tcp_server_pcb != NULL) {
        /* BIND SPECIFICALLY TO VIRTUAL NETIF IP */
        if (tcp_bind(app_tcp_server_pcb, &g_virtual_netif.ip_addr, TCP_LOCAL_PORT) == ERR_OK) {
            app_tcp_server_pcb = tcp_listen(app_tcp_server_pcb);
            tcp_accept(app_tcp_server_pcb, app_tcp_accept_callback);
        } else {
            tcp_close(app_tcp_server_pcb);
            app_tcp_server_pcb = NULL;
        }
    }
}

uint16_t app_tcp_receive(uint8_t *user_buf, uint16_t max_len) 
{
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
        memcpy(user_buf, msg.frame_data, copy_len);
        
        /* Cache context for immediate reply */
        current_active_tpcb = msg.tpcb;
    }

    return copy_len;
}

uint16_t app_tcp_send(uint8_t *data, uint16_t len) 
{
    if (current_active_tpcb == NULL) return ERR_VAL;
    if (tcp_sndbuf(current_active_tpcb) < len) return ERR_MEM;

    err_t err = tcp_write(current_active_tpcb, data, len, TCP_WRITE_FLAG_COPY);
    if (err == ERR_OK) {
        tcp_output(current_active_tpcb);
    }
    return err;
}

/* ===================================================================== *
 * Advanced TCP IP & Port Re-configuration
 * ===================================================================== */

static void reset_tcp_server_and_clients(struct netif *netif, uint16_t port)
{
    /* 1. Close current listener to free the port */
    if (app_tcp_server_pcb != NULL) {
        tcp_close(app_tcp_server_pcb);
        app_tcp_server_pcb = NULL;
    }

    /* 2. Force disconnect all existing clients (Required when changing IP) */
    for (int i = 0; i < MAX_TCP_CLIENTS; i++) {
        if (client_pool[i].used && client_pool[i].tpcb != NULL) {
            tcp_abort(client_pool[i].tpcb);
            client_pool[i].used = 0;
        }
    }
    current_active_tpcb = NULL;

    /* 3. Restart the server with new bindings */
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

void app_tcp_set_local_config(const char *ip, const char *netmask, const char *gw, uint16_t port) 
{
    ip_addr_t new_ip, new_netmask, new_gw;

    ipaddr_aton(ip, &new_ip);
    ipaddr_aton(netmask, &new_netmask);
    ipaddr_aton(gw, &new_gw);

    /* Update the target Netif IP address */
    netif_set_addr(&g_virtual_netif, ip_2_ip4(&new_ip), ip_2_ip4(&new_netmask), ip_2_ip4(&new_gw));

    /* Reset server and clients to apply new bindings */
    reset_tcp_server_and_clients(&g_virtual_netif, port);
}

void app_tcp_set_local_config_u32(uint32_t ip_u32, uint32_t netmask_u32, uint32_t gw_u32, uint16_t port) 
{
    ip4_addr_t new_ip, new_netmask, new_gw;

    new_ip.addr      = lwip_htonl(ip_u32);
    new_netmask.addr = lwip_htonl(netmask_u32);
    new_gw.addr      = lwip_htonl(gw_u32);

    /* Update the target Netif IP address */
    netif_set_addr(&g_virtual_netif, &new_ip, &new_netmask, &new_gw);

    /* Reset server and clients to apply new bindings */
    reset_tcp_server_and_clients(&g_virtual_netif, port);
}

