#include "driver_uart.h"

void uart_init(void);



void uart_init(void)
{
    //uart
    R_SCI_UART_Open(&g_uart0_ctrl, &g_uart0_cfg);
  
  
}
