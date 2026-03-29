#ifndef HAL_STUB_H
#define HAL_STUB_H

/**
 * Test helper functions for the HAL stub layer.
 * Only available in host-side test builds.
 */

#include "hal/hal_common.h"
#include "hal/hal_can.h"

/* Tick control */
void hal_stub_set_tick(uint32_t tick);

/* I2C mock: pre-load data that hal_i2c_read will return */
void hal_stub_i2c_set_rx_data(const uint8_t *data, uint16_t len);
const uint8_t *hal_stub_i2c_get_tx_data(uint16_t *len);
void hal_stub_i2c_reset(void);

/* CAN mock: inject a received frame / read sent frames */
void hal_stub_can_inject_rx(const can_frame_t *frame);
const can_frame_t *hal_stub_can_get_tx(uint8_t *count);
void hal_stub_can_reset(void);

#endif /* HAL_STUB_H */
