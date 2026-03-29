#ifndef SHT30_H
#define SHT30_H

#include "hal/hal_common.h"

/* Default I2C address (ADDR pin LOW) */
#define SHT30_I2C_ADDR  0x44

/* Measurement result */
typedef struct {
    int16_t  temperature;   /* Unit: 0.01 degC (e.g., 2550 = 25.50C) */
    uint16_t humidity;      /* Unit: 0.01 %RH (e.g., 6530 = 65.30%) */
} sht30_data_t;

/**
 * Initialize SHT30 sensor
 * @return HAL_OK on success
 */
hal_status_t sht30_init(void);

/**
 * Perform single-shot measurement (high repeatability)
 * @param data  Pointer to result structure
 * @return HAL_OK on success, HAL_ERROR on CRC failure
 */
hal_status_t sht30_read(sht30_data_t *data);

/**
 * Read status register
 * @param status  Pointer to 16-bit status value
 * @return HAL_OK on success
 */
hal_status_t sht30_read_status(uint16_t *status);

/**
 * Start periodic measurement (1Hz, high repeatability)
 * @return HAL_OK on success
 */
hal_status_t sht30_start_periodic(void);

/**
 * Fetch data from periodic measurement
 * @param data  Pointer to result structure
 * @return HAL_OK on success, HAL_ERROR on CRC failure
 */
hal_status_t sht30_fetch(sht30_data_t *data);

/**
 * Soft reset the sensor (also stops periodic measurement)
 * @return HAL_OK on success
 */
hal_status_t sht30_reset(void);

/**
 * Calculate CRC-8 for SHT30 data verification
 * Polynomial: 0x31, Init: 0xFF
 * @param data  Pointer to data bytes
 * @param len   Number of bytes
 * @return CRC-8 value
 */
uint8_t sht30_calc_crc(const uint8_t *data, uint8_t len);

#endif /* SHT30_H */
