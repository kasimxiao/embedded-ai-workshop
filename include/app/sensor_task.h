#ifndef SENSOR_TASK_H
#define SENSOR_TASK_H

#include "hal/hal_common.h"
#include "drivers/sht30.h"

/* Sensor data record for storage */
typedef struct {
    uint32_t    timestamp;      /* Seconds since boot */
    int16_t     temperature;    /* 0.01 degC */
    uint16_t    humidity;       /* 0.01 %RH */
} sensor_record_t;

/* Ring buffer for recent readings */
#define SENSOR_HISTORY_SIZE  64

typedef struct {
    sensor_record_t records[SENSOR_HISTORY_SIZE];
    uint16_t head;
    uint16_t count;
} sensor_history_t;

hal_status_t sensor_task_init(void);
hal_status_t sensor_task_get_latest(sht30_data_t *data);
hal_status_t sensor_task_get_history(sensor_record_t *buf, uint16_t max_records,
                                     uint16_t *actual_count);

void sensor_task_set_interval(uint16_t interval_ms);
uint16_t sensor_task_get_interval(void);

/**
 * Perform a single sensor reading and push to history.
 * Called periodically by FreeRTOS task, or manually in host tests.
 */
hal_status_t sensor_task_read_once(void);

#endif /* SENSOR_TASK_H */
