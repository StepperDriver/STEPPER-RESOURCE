/*
 * app_modbus_slaves.h
 * Modbus 协议适配层
 */
#ifndef __APP_MODBUS_SLAVES_H
#define __APP_MODBUS_SLAVES_H

#include "hal_serial.h"
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

//modbus rtu ----------------------------------------------------------------------
/**
 * @brief  Initialize the Modbus RTU slave
 * @param  uart_dev  Pointer to the UART hardware abstraction layer device
 * @param  slave_id  Local Modbus slave address
 * @return 0 on success, <0 on failure
 */
int app_modbus_rtu_init(hal_device_t *uart_dev, uint8_t slave_id);

/**
 * @brief  Modbus RTU core processing routine (called in a while(1) loop or a timer)
 */
void app_modbus_rtu_process(void);

/**
 * @brief  Dynamically set the Modbus protocol slave ID
 * @param  slave_id  New slave ID (1-247)
 */
void app_modbus_rtu_set_slave_id(uint8_t slave_id);

/**
 * @brief  Dynamically set the underlying UART baudrate
 * @param  baudrate  New baudrate (e.g., 9600, 115200)
 * @return 0 on success, <0 on failure
 */
int16_t app_modbus_rtu_set_baudrate(uint32_t baudrate);

#if 0
///**
// * @brief  Initialize the Modbus TCP slave protocol adaptor
// * @param  slave_id  Modbus slave address (Usually 0xFF or 1 for TCP)
// * @return 0 on success, <0 on failure
// */
//int app_modbus_tcp_init(uint8_t slave_id);

///**
// * @brief  Modbus TCP core processing routine (call inside main loop or task)
// */
//void app_modbus_tcp_process(void);

///**
// * @brief  Dynamically set the Modbus TCP slave ID
// * @param  slave_id  New slave ID (1-247, or 0xFF for TCP)
// */
//void app_modbus_tcp_set_slave_id(uint8_t slave_id);

///**
// * @brief  Dynamically modify the TCP IP and port using uint32_t values
// * @param  ip_u32       IP address (e.g., 0xC0A80164 for 192.168.1.100)
// * @param  netmask_u32  Netmask (e.g., 0xFFFFFF00 for 255.255.255.0)
// * @param  gw_u32       Gateway address
// * @param  port         TCP listening port
// * @return 0 on success, <0 on failure
// */
//int16_t app_modbus_tcp_set_config_u32(uint32_t ip_u32, uint32_t netmask_u32, uint32_t gw_u32, uint16_t port);
#endif

//modbus tcp ----------------------------------------------------------------------
/**
 * @brief  Initialize the Modbus TCP slave protocol adaptor
 * @param  tcp_dev   Pointer to the Ethernet TCP hardware abstraction device
 * @param  slave_id  Modbus slave address (Usually 0xFF or 1 for TCP)
 * @return 0 on success, <0 on failure
 */
int app_modbus_tcp_init(hal_device_t *tcp_dev, uint8_t slave_id);

/**
 * @brief  Modbus TCP core processing routine (call inside main loop or task)
 */
void app_modbus_tcp_process(void);

/**
 * @brief  Dynamically set the Modbus TCP slave ID
 * @param  slave_id  New slave ID (1-247, or 0xFF for TCP)
 */
void app_modbus_tcp_set_slave_id(uint8_t slave_id);

/**
 * @brief  Dynamically modify the TCP IP and port using uint32_t values
 * @param  ip_u32       IP address (e.g., 0xC0A80164 for 192.168.1.100)
 * @param  netmask_u32  Netmask (e.g., 0xFFFFFF00 for 255.255.255.0)
 * @param  gw_u32       Gateway address
 * @param  port         TCP listening port
 * @return 0 on success, <0 on failure
 */
int16_t app_modbus_tcp_set_config_u32(uint32_t ip_u32, uint32_t netmask_u32, uint32_t gw_u32, uint16_t port);

int16_t getModbusDataInv();


#ifdef __cplusplus
}
#endif

#endif
