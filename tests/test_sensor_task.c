/**
 * Unit tests for Sensor Task
 *
 * Tests the ring buffer, history management, and interval logic.
 * Will be used in Lab 5 to verify bug fixes.
 */

#include "test_main.h"
#include "app/sensor_task.h"
#include "hal/hal_stub.h"

static void setup_mock_sensor_data(int16_t temp, uint16_t hum)
{
    /* Prepare I2C mock to return valid SHT30 data */
    uint16_t raw_temp = (uint16_t)((float)(temp + 4500) / 17500.0f * 65535.0f);
    uint16_t raw_hum = (uint16_t)((float)hum / 10000.0f * 65535.0f);

    uint8_t temp_data[] = {(uint8_t)(raw_temp >> 8), (uint8_t)(raw_temp & 0xFF)};
    uint8_t hum_data[] = {(uint8_t)(raw_hum >> 8), (uint8_t)(raw_hum & 0xFF)};

    /* Use sht30_calc_crc - but we need to link it */
    extern uint8_t sht30_calc_crc(const uint8_t *data, uint8_t len);
    uint8_t temp_crc = sht30_calc_crc(temp_data, 2);
    uint8_t hum_crc = sht30_calc_crc(hum_data, 2);

    uint8_t mock[] = {temp_data[0], temp_data[1], temp_crc,
                      hum_data[0], hum_data[1], hum_crc};
    hal_stub_i2c_set_rx_data(mock, 6);
}

static void test_sensor_task_init(void)
{
    TEST_BEGIN("sensor_task_init: basic initialization");

    hal_status_t ret = sensor_task_init();
    ASSERT_EQ(HAL_OK, ret);

    TEST_END();
}

static void test_sensor_interval(void)
{
    TEST_BEGIN("sensor_task: interval get/set");

    /* Default should be 1000ms */
    ASSERT_EQ(1000, sensor_task_get_interval());

    sensor_task_set_interval(500);
    ASSERT_EQ(500, sensor_task_get_interval());

    /* Reset */
    sensor_task_set_interval(1000);

    TEST_END();
}

static void test_sensor_history_basic(void)
{
    TEST_BEGIN("sensor_task: history stores records");

    sensor_task_init();
    hal_stub_set_tick(0);

    /* Simulate a few readings */
    for (int i = 0; i < 5; i++) {
        hal_stub_set_tick(i * 1000);
        setup_mock_sensor_data(2500, 6500);
        sensor_task_read_once();
    }

    sensor_record_t records[10];
    uint16_t count;
    hal_status_t ret = sensor_task_get_history(records, 10, &count);

    ASSERT_EQ(HAL_OK, ret);
    ASSERT_EQ(5, count);

    TEST_END();
}

static void test_sensor_history_overflow(void)
{
    TEST_BEGIN("sensor_task: history ring buffer overflow");

    sensor_task_init();

    /* Fill beyond SENSOR_HISTORY_SIZE */
    for (int i = 0; i < SENSOR_HISTORY_SIZE + 10; i++) {
        hal_stub_set_tick(i * 1000);
        setup_mock_sensor_data(2500, 6500);
        sensor_task_read_once();
    }

    sensor_record_t records[SENSOR_HISTORY_SIZE];
    uint16_t count;
    hal_status_t ret = sensor_task_get_history(records, SENSOR_HISTORY_SIZE, &count);

    ASSERT_EQ(HAL_OK, ret);
    /* Should never exceed SENSOR_HISTORY_SIZE */
    ASSERT_EQ(SENSOR_HISTORY_SIZE, count);

    /* BUG CHECK (Lab 5): Verify no duplicate/missing records.
     * With the ring buffer bug, some records might be duplicated
     * or timestamps might not be monotonically increasing. */

    TEST_END();
}

/* ---- Main ---- */

int main(void)
{
    TEST_SUITE_BEGIN("Sensor Task Tests");

    test_sensor_task_init();
    test_sensor_interval();
    test_sensor_history_basic();
    test_sensor_history_overflow();

    TEST_SUITE_END();
}
