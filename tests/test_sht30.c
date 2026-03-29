/**
 * Unit tests for SHT30 Driver
 *
 * These tests verify the SHT30 driver using the I2C mock layer.
 * Tests will only compile after Lab 2 creates src/drivers/sht30.c
 */

#include "test_main.h"
#include "drivers/sht30.h"
#include "hal/hal_stub.h"

/* ---- Test CRC Calculation ---- */

static void test_sht30_crc_known_values(void)
{
    TEST_BEGIN("sht30_calc_crc: datasheet test vectors");

    /* From SHT30 datasheet */
    uint8_t data1[] = {0xBE, 0xEF};
    ASSERT_EQ(0x92, sht30_calc_crc(data1, 2));

    uint8_t data2[] = {0x00, 0x00};
    ASSERT_EQ(0x81, sht30_calc_crc(data2, 2));

    uint8_t data3[] = {0xFF, 0xFF};
    ASSERT_EQ(0xAC, sht30_calc_crc(data3, 2));

    TEST_END();
}

/* ---- Test Measurement Read ---- */

static void test_sht30_read_success(void)
{
    TEST_BEGIN("sht30_read: successful measurement");

    hal_stub_i2c_reset();

    /* Simulate SHT30 response: 6 bytes = temp_msb, temp_lsb, temp_crc, hum_msb, hum_lsb, hum_crc */
    /* Temperature raw = 0x6332 => T = -45 + 175 * (25394/65535) = ~22.72C => 2272 in 0.01C */
    /* Humidity raw = 0x9F1E => RH = 100 * (40734/65535) = ~62.14% => 6214 in 0.01% */
    uint8_t temp_msb = 0x63;
    uint8_t temp_lsb = 0x32;
    uint8_t temp_data[] = {temp_msb, temp_lsb};
    uint8_t temp_crc = sht30_calc_crc(temp_data, 2);

    uint8_t hum_msb = 0x9F;
    uint8_t hum_lsb = 0x1E;
    uint8_t hum_data[] = {hum_msb, hum_lsb};
    uint8_t hum_crc = sht30_calc_crc(hum_data, 2);

    uint8_t mock_response[] = {temp_msb, temp_lsb, temp_crc,
                                hum_msb, hum_lsb, hum_crc};
    hal_stub_i2c_set_rx_data(mock_response, 6);

    sht30_data_t data;
    hal_status_t ret = sht30_read(&data);

    ASSERT_EQ(HAL_OK, ret);

    /* Verify temperature is in reasonable range (22-23C) */
    ASSERT_TRUE(data.temperature > 2200 && data.temperature < 2300);

    /* Verify humidity is in reasonable range (61-63%) */
    ASSERT_TRUE(data.humidity > 6100 && data.humidity < 6300);

    TEST_END();
}

static void test_sht30_read_crc_error(void)
{
    TEST_BEGIN("sht30_read: CRC error detection");

    hal_stub_i2c_reset();

    /* Corrupt the CRC byte */
    uint8_t mock_response[] = {0x63, 0x32, 0xFF,   /* bad temp CRC */
                                0x9F, 0x1E, 0x00};  /* bad hum CRC */
    hal_stub_i2c_set_rx_data(mock_response, 6);

    sht30_data_t data;
    hal_status_t ret = sht30_read(&data);

    ASSERT_EQ(HAL_ERROR, ret);

    TEST_END();
}

/* ---- Test Init ---- */

static void test_sht30_init(void)
{
    TEST_BEGIN("sht30_init: initialization");

    hal_stub_i2c_reset();

    hal_status_t ret = sht30_init();
    ASSERT_EQ(HAL_OK, ret);

    /* Verify that a command was sent (soft reset) */
    uint16_t tx_len;
    const uint8_t *tx_data = hal_stub_i2c_get_tx_data(&tx_len);
    ASSERT_TRUE(tx_len >= 2);  /* At least one 16-bit command */
    (void)tx_data;

    TEST_END();
}

/* ---- Main ---- */

int main(void)
{
    TEST_SUITE_BEGIN("SHT30 Driver Tests");

    test_sht30_crc_known_values();
    test_sht30_read_success();
    test_sht30_read_crc_error();
    test_sht30_init();

    TEST_SUITE_END();
}
