

#include "agile_modbus.h"
#include "app_modbus_slaves.h"
#include "agile_modbus_slave_util.h"

#include "board.h"
#include "hal_enet.h"
#include "gs_device_manager.h"

// 声明外部的数据字典 (在 app_modbus_data.c 中定义)
extern const agile_modbus_slave_util_t slave_util;

// 缓冲区分配 (非 Cache 区域以支持底层的 DMA)
ATTR_PLACE_AT_NONCACHEABLE_INIT static uint8_t rtu_read_buf[AGILE_MODBUS_MAX_ADU_LENGTH];
ATTR_PLACE_AT_NONCACHEABLE_INIT static uint8_t rtu_send_buf[AGILE_MODBUS_MAX_ADU_LENGTH];

static agile_modbus_rtu_t ctx_rtu;
static hal_device_t *modbus_uart_dev = NULL;

/* Buffers for Modbus TCP data frame (placed in non-cacheable RAM if required by MAC/DMA) */
ATTR_PLACE_AT_NONCACHEABLE_INIT static uint8_t tcp_read_buf[AGILE_MODBUS_MAX_ADU_LENGTH];
ATTR_PLACE_AT_NONCACHEABLE_INIT static uint8_t tcp_send_buf[AGILE_MODBUS_MAX_ADU_LENGTH];

/* Agile Modbus TCP context */
static agile_modbus_tcp_t ctx_tcp;


int app_modbus_rtu_init(hal_device_t *uart_dev, uint8_t slave_id)
{
    if (uart_dev == NULL) {
        return -1;
    }
    
    modbus_uart_dev = uart_dev;

    // 初始化 Agile Modbus RTU 上下文
    agile_modbus_rtu_init(&ctx_rtu, rtu_send_buf, sizeof(rtu_send_buf), rtu_read_buf, sizeof(rtu_read_buf));
    
    // 设置从机地址
    agile_modbus_set_slave(&ctx_rtu._ctx, slave_id);

    return 0;
}

void app_modbus_rtu_process(void)
{
    if (modbus_uart_dev == NULL) {
        return;
    }

    // 1. 尝试从抽象层获取一帧数据
    int32_t recv_len = hal_uart_receive_data(modbus_uart_dev, ctx_rtu._ctx.read_buf, AGILE_MODBUS_MAX_ADU_LENGTH);

    if (recv_len > 0) {
        // 2. 将数据送入 Agile Modbus 进行解析处理
        int rc = agile_modbus_slave_handle(&ctx_rtu._ctx, recv_len, 0, agile_modbus_slave_util_callback, &slave_util, NULL);
        
        // 3. 如果需要应答主站
        if (rc > 0) {
            // 发送数据，底层 _send_data 已包含切 RS485 发送和启 DMA 逻辑
            hal_uart_send_data(modbus_uart_dev, ctx_rtu._ctx.send_buf, rc);
            
            // 阻塞或轮询等待发送完成，底层 _wait_tx_done 会自动切回接收模式
            hal_uart_wait_tx_done(modbus_uart_dev);
        }
    }
}

void app_modbus_rtu_set_slave_id(uint8_t slave_id)
{
    // 纯软件操作，修改 Agile 核心的上下文即可
    agile_modbus_set_slave(&ctx_rtu._ctx, slave_id);
}

int16_t app_modbus_rtu_set_baudrate(uint32_t baudrate)
{
    // 硬件操作，调用抽象层去重配底层 UART
    if (modbus_uart_dev != NULL) {
        return hal_uart_set_baudrate(modbus_uart_dev, baudrate);
    }
    return -1;
}


//int app_modbus_tcp_init(uint8_t slave_id)
//{
//    /* 1. Initialize the underlying TCP server (LwIP PCB binding, listen, etc.) */
//    app_tcp_server_init();

//    /* 2. Initialize Agile Modbus TCP context with buffers */
//    agile_modbus_tcp_init(&ctx_tcp, tcp_send_buf, sizeof(tcp_send_buf), tcp_read_buf, sizeof(tcp_read_buf));
    
//    /* 3. Set Modbus slave ID */
//    agile_modbus_set_slave(&ctx_tcp._ctx, slave_id);

//    return 0;
//}

//void app_modbus_tcp_process(void)
//{
//    /* 1. Try to fetch a complete frame from the TCP application layer queue */
//    uint16_t recv_len = app_tcp_receive(ctx_tcp._ctx.read_buf, AGILE_MODBUS_MAX_ADU_LENGTH);

//    if (recv_len > 0) 
//    {
//        /* 2. Pass the received frame to the Agile Modbus engine for protocol parsing */
//        /* It will automatically query 'slave_util' to read/write your business data */
//        int rc = agile_modbus_slave_handle(&ctx_tcp._ctx, recv_len, 0, agile_modbus_slave_util_callback, &slave_util, NULL);
        
//        /* 3. If a valid request was processed, send the response back via TCP */
//        if (rc > 0) 
//        {
//            app_tcp_send(ctx_tcp._ctx.send_buf, (uint16_t)rc);
//        }
//    }
//}

//void app_modbus_tcp_set_slave_id(uint8_t slave_id)
//{
//    /* * Slave ID is purely a software variable in the Agile Modbus context. 
//     * Updating it takes effect immediately for the next incoming TCP frame.
//     */
//    agile_modbus_set_slave(&ctx_tcp._ctx, slave_id);
//}

//int16_t app_modbus_tcp_set_config_u32(uint32_t ip_u32, uint32_t netmask_u32, uint32_t gw_u32, uint16_t port)
//{
   
//    app_tcp_set_local_config_u32(ip_u32, netmask_u32, gw_u32, port);


//    return SERVO_OK;
//}

static hal_device_t *modbus_tcp_dev = NULL;

int app_modbus_tcp_init(hal_device_t *tcp_dev, uint8_t slave_id)
{
    if (tcp_dev == NULL) {
        return -1;
    }
    
    /* 1. Store the bound network device */
    modbus_tcp_dev = tcp_dev;

    /* Note: The underlying TCP server is already initialized inside 
     * drv_enet_init(). We only need to configure the Agile Modbus buffers here. 
     */

    /* 2. Initialize Agile Modbus TCP context with buffers */
    agile_modbus_tcp_init(&ctx_tcp, tcp_send_buf, sizeof(tcp_send_buf), tcp_read_buf, sizeof(tcp_read_buf));
    
    /* 3. Set Modbus slave ID */
    agile_modbus_set_slave(&ctx_tcp._ctx, slave_id);

    return 0;
}

void app_modbus_tcp_process(void)
{
    if (modbus_tcp_dev == NULL) {
        return;
    }

    /* 1. Try to fetch a complete frame from the HAL Network Layer */
    int32_t recv_len = hal_enet_receive_data(modbus_tcp_dev, ctx_tcp._ctx.read_buf, AGILE_MODBUS_MAX_ADU_LENGTH);

    if (recv_len > 0) 
    {
        /* 2. Pass the received frame to the Agile Modbus engine for protocol parsing */
        /* It will automatically query 'slave_util' to read/write your business data */
        int rc = agile_modbus_slave_handle(&ctx_tcp._ctx, recv_len, 0, agile_modbus_slave_util_callback, &slave_util, NULL);
        
        /* 3. If a valid request was processed, send the response back via HAL */
        if (rc > 0) 
        {
            hal_enet_send_data(modbus_tcp_dev, ctx_tcp._ctx.send_buf, (uint32_t)rc);
        }
    }
}

void app_modbus_tcp_set_slave_id(uint8_t slave_id)
{
    /* * Slave ID is purely a software variable in the Agile Modbus context. 
     * Updating it takes effect immediately for the next incoming TCP frame.
     */
    agile_modbus_set_slave(&ctx_tcp._ctx, slave_id);
}

int16_t app_modbus_tcp_set_config_u32(uint32_t ip_u32, uint32_t netmask_u32, uint32_t gw_u32, uint16_t port)
{
    if (modbus_tcp_dev != NULL) {
        /* Delegate the configuration change directly to the HAL Enet layer */
        return hal_enet_set_config_u32(modbus_tcp_dev, ip_u32, netmask_u32, gw_u32, port);
    }
    
    return -1;
}

int16_t getModbusDataInv(void)
{
  return g_devices.dev_modbus[0].modbusByteRev;
}
