#ifndef __DRV_MODBUS_H
#define __DRV_MODBUS_H

#include "misc_basic.h"
#include "modbus_slave.h"


#ifdef __cplusplus
extern "C" {
#endif


//init peripheral function
#define RS485_GPTMR               HPM_GPTMR2
#define RS485_GPTMR_CH            0
#define RS485_GPTMR_IRQ           IRQn_GPTMR2
#define RS485_GPTMR_CLOCK         clock_gptmr2


#define RS485_UART                HPM_UART5
#define RS485_UART_IRQ            IRQn_UART5
#define RS485_UART_CLK_NAME       clock_uart5

#define RS485_TX_GPIO             IOC_PAD_PC23
#define RS485_RX_GPIO             IOC_PAD_PC22
#define RS485_DE_GPIO             IOC_PAD_PC21

#define RS485_UART_DRV_RETRY_COUNT 5000U


/**
 * @brief   modbus slave user data
 */
typedef struct slave_user_data
{

    const uint32_t *const p_mapping;

}modbus_slave_user_data_t;




/**
 * @brief   modbus slave global 
 */
extern modbus_slave_t g_modbus_slave;


int16_t drv_modbus_init(void);

#ifdef __cplusplus
}
#endif

#endif
