#ifndef HAL_SPI_H
#define HAL_SPI_H

#include "hal/hal_common.h"

typedef enum {
    SPI_INSTANCE_1 = 0,
    SPI_INSTANCE_2,
    SPI_INSTANCE_COUNT
} spi_instance_t;

hal_status_t hal_spi_init(spi_instance_t instance, uint32_t clock_hz);

hal_status_t hal_spi_transmit(spi_instance_t instance,
                              const uint8_t *tx_data, uint16_t len,
                              uint32_t timeout_ms);

hal_status_t hal_spi_receive(spi_instance_t instance,
                             uint8_t *rx_data, uint16_t len,
                             uint32_t timeout_ms);

hal_status_t hal_spi_transmit_receive(spi_instance_t instance,
                                      const uint8_t *tx_data,
                                      uint8_t *rx_data, uint16_t len,
                                      uint32_t timeout_ms);

/* Chip select control */
void hal_spi_cs_low(spi_instance_t instance);
void hal_spi_cs_high(spi_instance_t instance);

#endif /* HAL_SPI_H */
