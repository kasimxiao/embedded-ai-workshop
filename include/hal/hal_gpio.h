#ifndef HAL_GPIO_H
#define HAL_GPIO_H

#include "hal/hal_common.h"

typedef enum {
    GPIO_PORT_A = 0,
    GPIO_PORT_B,
    GPIO_PORT_C,
    GPIO_PORT_D,
    GPIO_PORT_COUNT
} gpio_port_t;

typedef enum {
    GPIO_MODE_INPUT = 0,
    GPIO_MODE_OUTPUT,
    GPIO_MODE_AF,       /* Alternate function */
    GPIO_MODE_ANALOG
} gpio_mode_t;

typedef enum {
    GPIO_PULL_NONE = 0,
    GPIO_PULL_UP,
    GPIO_PULL_DOWN
} gpio_pull_t;

hal_status_t hal_gpio_init(gpio_port_t port, uint8_t pin,
                           gpio_mode_t mode, gpio_pull_t pull);

void hal_gpio_write(gpio_port_t port, uint8_t pin, bool state);
bool hal_gpio_read(gpio_port_t port, uint8_t pin);
void hal_gpio_toggle(gpio_port_t port, uint8_t pin);

#endif /* HAL_GPIO_H */
