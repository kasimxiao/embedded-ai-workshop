/**
 * HAL Stub Implementation
 *
 * This file provides stub/mock implementations of the HAL layer
 * for host-side compilation and testing. On real hardware, these
 * would be replaced with actual STM32 HAL calls.
 */

#include "hal/hal_common.h"
#include "hal/hal_i2c.h"
#include "hal/hal_spi.h"
#include "hal/hal_can.h"
#include "hal/hal_uart.h"
#include "hal/hal_gpio.h"
#include <stdio.h>
#include <string.h>
#include <stdarg.h>

/* ---------- Common ---------- */

static uint32_t s_tick_ms = 0;

void hal_delay_ms(uint32_t ms)
{
    s_tick_ms += ms;
}

uint32_t hal_get_tick(void)
{
    return s_tick_ms;
}

/* For testing: advance the tick counter */
void hal_stub_set_tick(uint32_t tick)
{
    s_tick_ms = tick;
}

/* ---------- I2C Stub ---------- */

/* Mock I2C response buffer: tests can pre-load expected read data */
#define I2C_MOCK_BUF_SIZE 256
static uint8_t s_i2c_rx_buf[I2C_MOCK_BUF_SIZE];
static uint16_t s_i2c_rx_len = 0;
static uint16_t s_i2c_rx_pos = 0;

static uint8_t s_i2c_tx_buf[I2C_MOCK_BUF_SIZE];
static uint16_t s_i2c_tx_len = 0;

/* Test helpers */
void hal_stub_i2c_set_rx_data(const uint8_t *data, uint16_t len)
{
    if (len > I2C_MOCK_BUF_SIZE) len = I2C_MOCK_BUF_SIZE;
    memcpy(s_i2c_rx_buf, data, len);
    s_i2c_rx_len = len;
    s_i2c_rx_pos = 0;
}

const uint8_t *hal_stub_i2c_get_tx_data(uint16_t *len)
{
    *len = s_i2c_tx_len;
    return s_i2c_tx_buf;
}

void hal_stub_i2c_reset(void)
{
    s_i2c_rx_len = 0;
    s_i2c_rx_pos = 0;
    s_i2c_tx_len = 0;
}

hal_status_t hal_i2c_init(i2c_instance_t instance, uint32_t clock_hz)
{
    (void)instance;
    (void)clock_hz;
    return HAL_OK;
}

hal_status_t hal_i2c_write(i2c_instance_t instance, uint8_t dev_addr,
                           const uint8_t *data, uint16_t len,
                           uint32_t timeout_ms)
{
    (void)instance;
    (void)dev_addr;
    (void)timeout_ms;
    if (s_i2c_tx_len + len <= I2C_MOCK_BUF_SIZE) {
        memcpy(s_i2c_tx_buf + s_i2c_tx_len, data, len);
        s_i2c_tx_len += len;
    }
    return HAL_OK;
}

hal_status_t hal_i2c_read(i2c_instance_t instance, uint8_t dev_addr,
                          uint8_t *data, uint16_t len,
                          uint32_t timeout_ms)
{
    (void)instance;
    (void)dev_addr;
    (void)timeout_ms;
    if (s_i2c_rx_pos + len <= s_i2c_rx_len) {
        memcpy(data, s_i2c_rx_buf + s_i2c_rx_pos, len);
        s_i2c_rx_pos += len;
        return HAL_OK;
    }
    return HAL_ERROR;
}

hal_status_t hal_i2c_write_read(i2c_instance_t instance, uint8_t dev_addr,
                                const uint8_t *tx_data, uint16_t tx_len,
                                uint8_t *rx_data, uint16_t rx_len,
                                uint32_t timeout_ms)
{
    hal_status_t status;
    status = hal_i2c_write(instance, dev_addr, tx_data, tx_len, timeout_ms);
    if (status != HAL_OK) return status;
    return hal_i2c_read(instance, dev_addr, rx_data, rx_len, timeout_ms);
}

/* ---------- SPI Stub ---------- */

hal_status_t hal_spi_init(spi_instance_t instance, uint32_t clock_hz)
{
    (void)instance;
    (void)clock_hz;
    return HAL_OK;
}

hal_status_t hal_spi_transmit(spi_instance_t instance,
                              const uint8_t *tx_data, uint16_t len,
                              uint32_t timeout_ms)
{
    (void)instance;
    (void)tx_data;
    (void)len;
    (void)timeout_ms;
    return HAL_OK;
}

hal_status_t hal_spi_receive(spi_instance_t instance,
                             uint8_t *rx_data, uint16_t len,
                             uint32_t timeout_ms)
{
    (void)instance;
    (void)rx_data;
    (void)len;
    (void)timeout_ms;
    return HAL_OK;
}

hal_status_t hal_spi_transmit_receive(spi_instance_t instance,
                                      const uint8_t *tx_data,
                                      uint8_t *rx_data, uint16_t len,
                                      uint32_t timeout_ms)
{
    (void)instance;
    (void)tx_data;
    (void)rx_data;
    (void)len;
    (void)timeout_ms;
    return HAL_OK;
}

void hal_spi_cs_low(spi_instance_t instance) { (void)instance; }
void hal_spi_cs_high(spi_instance_t instance) { (void)instance; }

/* ---------- CAN Stub ---------- */

#define CAN_MOCK_TX_QUEUE_SIZE 16
static can_frame_t s_can_tx_queue[CAN_MOCK_TX_QUEUE_SIZE];
static uint8_t s_can_tx_count = 0;
static can_rx_callback_t s_can_rx_callback = NULL;

hal_status_t hal_can_init(can_instance_t instance, uint32_t bitrate)
{
    (void)instance;
    (void)bitrate;
    s_can_tx_count = 0;
    return HAL_OK;
}

hal_status_t hal_can_send(can_instance_t instance, const can_frame_t *frame,
                          uint32_t timeout_ms)
{
    (void)instance;
    (void)timeout_ms;
    if (s_can_tx_count < CAN_MOCK_TX_QUEUE_SIZE) {
        s_can_tx_queue[s_can_tx_count++] = *frame;
        return HAL_OK;
    }
    return HAL_ERROR;
}

hal_status_t hal_can_register_rx_callback(can_instance_t instance,
                                          can_rx_callback_t callback)
{
    (void)instance;
    s_can_rx_callback = callback;
    return HAL_OK;
}

hal_status_t hal_can_set_filter(can_instance_t instance,
                                uint32_t id, uint32_t mask)
{
    (void)instance;
    (void)id;
    (void)mask;
    return HAL_OK;
}

/* Test helpers */
void hal_stub_can_inject_rx(const can_frame_t *frame)
{
    if (s_can_rx_callback) {
        s_can_rx_callback(frame);
    }
}

const can_frame_t *hal_stub_can_get_tx(uint8_t *count)
{
    *count = s_can_tx_count;
    return s_can_tx_queue;
}

void hal_stub_can_reset(void)
{
    s_can_tx_count = 0;
}

/* ---------- UART Stub ---------- */

hal_status_t hal_uart_init(uart_instance_t instance, uint32_t baudrate)
{
    (void)instance;
    (void)baudrate;
    return HAL_OK;
}

hal_status_t hal_uart_transmit(uart_instance_t instance,
                               const uint8_t *data, uint16_t len,
                               uint32_t timeout_ms)
{
    (void)instance;
    (void)timeout_ms;
    /* Print to stdout for debugging */
    fwrite(data, 1, len, stdout);
    return HAL_OK;
}

hal_status_t hal_uart_receive(uart_instance_t instance,
                              uint8_t *data, uint16_t len,
                              uint32_t timeout_ms)
{
    (void)instance;
    (void)data;
    (void)len;
    (void)timeout_ms;
    return HAL_TIMEOUT;
}

void debug_printf(const char *fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    vprintf(fmt, args);
    va_end(args);
}

/* ---------- GPIO Stub ---------- */

hal_status_t hal_gpio_init(gpio_port_t port, uint8_t pin,
                           gpio_mode_t mode, gpio_pull_t pull)
{
    (void)port; (void)pin; (void)mode; (void)pull;
    return HAL_OK;
}

void hal_gpio_write(gpio_port_t port, uint8_t pin, bool state)
{
    (void)port; (void)pin; (void)state;
}

bool hal_gpio_read(gpio_port_t port, uint8_t pin)
{
    (void)port; (void)pin;
    return false;
}

void hal_gpio_toggle(gpio_port_t port, uint8_t pin)
{
    (void)port; (void)pin;
}
