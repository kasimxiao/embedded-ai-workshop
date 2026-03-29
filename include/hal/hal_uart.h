#ifndef HAL_UART_H
#define HAL_UART_H

#include "hal/hal_common.h"

typedef enum {
    UART_INSTANCE_1 = 0,
    UART_INSTANCE_2,
    UART_INSTANCE_COUNT
} uart_instance_t;

hal_status_t hal_uart_init(uart_instance_t instance, uint32_t baudrate);

hal_status_t hal_uart_transmit(uart_instance_t instance,
                               const uint8_t *data, uint16_t len,
                               uint32_t timeout_ms);

hal_status_t hal_uart_receive(uart_instance_t instance,
                              uint8_t *data, uint16_t len,
                              uint32_t timeout_ms);

/* Printf-style debug output via UART1 */
void debug_printf(const char *fmt, ...);

#endif /* HAL_UART_H */
