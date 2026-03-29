#ifndef HAL_I2C_H
#define HAL_I2C_H

#include "hal/hal_common.h"

/* I2C instance identifiers */
typedef enum {
    I2C_INSTANCE_1 = 0,
    I2C_INSTANCE_2,
    I2C_INSTANCE_COUNT
} i2c_instance_t;

/**
 * Initialize I2C peripheral
 * @param instance  I2C instance (I2C1, I2C2)
 * @param clock_hz  Clock frequency in Hz (e.g., 100000 for 100kHz)
 * @return HAL_OK on success
 */
hal_status_t hal_i2c_init(i2c_instance_t instance, uint32_t clock_hz);

/**
 * Write data to I2C device
 * @param instance    I2C instance
 * @param dev_addr    7-bit device address (not shifted)
 * @param data        Pointer to data buffer
 * @param len         Number of bytes to write
 * @param timeout_ms  Timeout in milliseconds
 * @return HAL_OK on success
 */
hal_status_t hal_i2c_write(i2c_instance_t instance, uint8_t dev_addr,
                           const uint8_t *data, uint16_t len,
                           uint32_t timeout_ms);

/**
 * Read data from I2C device
 * @param instance    I2C instance
 * @param dev_addr    7-bit device address (not shifted)
 * @param data        Pointer to receive buffer
 * @param len         Number of bytes to read
 * @param timeout_ms  Timeout in milliseconds
 * @return HAL_OK on success
 */
hal_status_t hal_i2c_read(i2c_instance_t instance, uint8_t dev_addr,
                          uint8_t *data, uint16_t len,
                          uint32_t timeout_ms);

/**
 * Write then read (combined transaction, useful for register reads)
 * @param instance    I2C instance
 * @param dev_addr    7-bit device address
 * @param tx_data     Pointer to transmit buffer (e.g., register address)
 * @param tx_len      Number of bytes to write
 * @param rx_data     Pointer to receive buffer
 * @param rx_len      Number of bytes to read
 * @param timeout_ms  Timeout in milliseconds
 * @return HAL_OK on success
 */
hal_status_t hal_i2c_write_read(i2c_instance_t instance, uint8_t dev_addr,
                                const uint8_t *tx_data, uint16_t tx_len,
                                uint8_t *rx_data, uint16_t rx_len,
                                uint32_t timeout_ms);

#endif /* HAL_I2C_H */
