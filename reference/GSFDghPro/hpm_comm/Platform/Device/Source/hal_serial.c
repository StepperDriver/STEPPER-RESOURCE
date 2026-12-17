#include "hal_serial.h"
#include "misc_assert.h"


MISC_DEFINE_THIS_MODULE("HAL_UART")

int16_t hal_uart_register(hal_uart_t * const me, const char *name,
                          const hal_uart_ops_t *ops, void *driver_data)
{
    MISC_ASSERT(me != NULL);
    MISC_ASSERT(name != NULL);
    MISC_ASSERT(ops != NULL);

    int16_t rtn;

    hal_device_attr_t attr =
    {
        .name = (char *)name,
        .type = HAL_DEVICE_UART, 
    };

    // register to base object
    rtn = hal_device_register(&me->base, &attr, driver_data);

    me->ops = ops;

    return rtn;
}

/**
 * @brief This function receives data from uart
 *
 * @param m_device UART device abstraction pointer
 * @param data the data buffer pointer
 * @param max_len the maximum length to receive
 * @return data length / -1 if no data
 */
int32_t hal_uart_receive_data(hal_device_t *m_device, uint8_t *data, uint32_t max_len)
{
    MISC_ASSERT(m_device != NULL);
    MISC_ASSERT(data != NULL);

    hal_uart_t *m_uart = (hal_uart_t *)m_device;

    if (m_uart->ops->receive_data != NULL)
    {
        return m_uart->ops->receive_data(m_uart, data, max_len);
    }

    return -1;
}

/**
 * @brief This function sends data through uart
 *
 * @param m_device UART device abstraction pointer
 * @param data the write buffer pointer
 * @param len the buffer length
 * @return SERVO_OK / SERVO_NG
 */
int16_t hal_uart_send_data(hal_device_t *m_device, uint8_t *data, uint32_t len)
{
    MISC_ASSERT(m_device != NULL);
    MISC_ASSERT(data != NULL);

    hal_uart_t *m_uart = (hal_uart_t *)m_device;

    if (m_uart->ops->send_data != NULL)
    {
        return m_uart->ops->send_data(m_uart, data, len);
    }

    return SERVO_NG;
}

/**
 * @brief This function waits for uart transmission to complete
 *
 * @param m_device UART device abstraction pointer
 * @return SERVO_OK / SERVO_NG
 */
int16_t hal_uart_wait_tx_done(hal_device_t *m_device)
{
    MISC_ASSERT(m_device != NULL);

    hal_uart_t *m_uart = (hal_uart_t *)m_device;

    if (m_uart->ops->wait_tx_done != NULL)
    {
        return m_uart->ops->wait_tx_done(m_uart);
    }

    return SERVO_NG;
}



/**
 * @brief This function fix bandrate
 *
 * @param m_device UART device abstraction pointer
 * @return SERVO_OK / SERVO_NG
 */
int16_t hal_uart_set_baudrate(hal_device_t *m_device, uint32_t baudrate)
{
    MISC_ASSERT(m_device != NULL);
    hal_uart_t *m_uart = (hal_uart_t *)m_device;

    if (m_uart->ops->set_baudrate != NULL)
    {
        return m_uart->ops->set_baudrate(m_uart, baudrate);
    }
    return SERVO_NG;
}
