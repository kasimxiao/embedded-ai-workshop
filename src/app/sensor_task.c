/**
 * Sensor Task - Periodic sensor reading and history management
 *
 * NOTE: Contains INTENTIONAL BUGS for Lab 5 (debugging exercise).
 * DO NOT fix these bugs - they are part of the workshop!
 */

#include "app/sensor_task.h"
#include "hal/hal_common.h"
#include <string.h>

static sht30_data_t s_latest_data;
static sensor_history_t s_history;
static uint16_t s_interval_ms = 1000;  /* Default 1 second */
static bool s_initialized = false;

hal_status_t sensor_task_init(void)
{
    memset(&s_history, 0, sizeof(s_history));
    s_initialized = true;

    /* BUG #1 (Lab 5): sht30_init() is not called here.
     * The sensor is never actually initialized. */

    return HAL_OK;
}

hal_status_t sensor_task_get_latest(sht30_data_t *data)
{
    if (!s_initialized || !data) return HAL_ERROR;
    *data = s_latest_data;
    return HAL_OK;
}

/* Internal: add a record to the ring buffer */
static void history_push(const sensor_record_t *record)
{
    /* BUG #2 (Lab 5): Ring buffer index calculation is wrong.
     * Should use modulo SENSOR_HISTORY_SIZE, but uses
     * SENSOR_HISTORY_SIZE - 1 which skips the last slot. */
    uint16_t idx = s_history.head % (SENSOR_HISTORY_SIZE - 1);
    s_history.records[idx] = *record;
    s_history.head++;

    if (s_history.count < SENSOR_HISTORY_SIZE) {
        s_history.count++;
    }
}

hal_status_t sensor_task_get_history(sensor_record_t *buf, uint16_t max_records,
                                     uint16_t *actual_count)
{
    if (!buf || !actual_count) return HAL_ERROR;

    uint16_t to_copy = s_history.count;
    if (to_copy > max_records) to_copy = max_records;

    /* BUG #3 (Lab 5): Reading history in wrong order.
     * Should read from oldest to newest, but the start index
     * calculation doesn't account for wraparound properly. */
    uint16_t start;
    if (s_history.count >= SENSOR_HISTORY_SIZE) {
        start = s_history.head;  /* Should be head % SENSOR_HISTORY_SIZE */
    } else {
        start = 0;
    }

    for (uint16_t i = 0; i < to_copy; i++) {
        uint16_t idx = (start + i) % SENSOR_HISTORY_SIZE;
        buf[i] = s_history.records[idx];
    }

    *actual_count = to_copy;
    return HAL_OK;
}

void sensor_task_set_interval(uint16_t interval_ms)
{
    /* BUG #4 (Lab 5): No range validation.
     * Protocol spec says interval must be 100-60000ms.
     * Setting interval to 0 would cause division by zero
     * in any rate calculation. */
    s_interval_ms = interval_ms;
}

uint16_t sensor_task_get_interval(void)
{
    return s_interval_ms;
}

/**
 * This function would be called periodically by FreeRTOS task.
 * For host testing, it can be called manually.
 */
hal_status_t sensor_task_read_once(void)
{
    if (!s_initialized) return HAL_ERROR;

    hal_status_t ret = sht30_read(&s_latest_data);
    if (ret != HAL_OK) return ret;

    sensor_record_t record;
    record.timestamp = hal_get_tick() / 1000;
    record.temperature = s_latest_data.temperature;
    record.humidity = s_latest_data.humidity;

    history_push(&record);
    return HAL_OK;
}
