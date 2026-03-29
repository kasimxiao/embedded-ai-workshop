#ifndef HAL_COMMON_H
#define HAL_COMMON_H

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

/* Status codes for HAL functions */
typedef enum {
    HAL_OK       = 0,
    HAL_ERROR    = 1,
    HAL_BUSY     = 2,
    HAL_TIMEOUT  = 3
} hal_status_t;

/* Delay function (implemented per platform) */
void hal_delay_ms(uint32_t ms);

/* System tick (milliseconds since boot) */
uint32_t hal_get_tick(void);

#endif /* HAL_COMMON_H */
