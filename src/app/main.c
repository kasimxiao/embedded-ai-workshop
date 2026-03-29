/**
 * Main entry point for the Sensor Hub firmware
 *
 * On real hardware, this initializes all peripherals and starts FreeRTOS.
 * For host builds, this is a simple test runner.
 */

#include "hal/hal_common.h"
#include "hal/hal_uart.h"
#include "hal/hal_i2c.h"
#include "hal/hal_can.h"
#include "drivers/w25q128.h"
#include "drivers/sht30.h"
#include "protocol/can_protocol.h"
#include "app/sensor_task.h"
#include <stdio.h>

/* Hardware version 1.2, Firmware version 1.0 */
#define HW_VERSION  0x12
#define FW_VERSION  0x10
#define SERIAL_NUM  0x0042

/* BUG #5 (Lab 5): This lookup table is read-only but missing 'const'.
 * Without const, it occupies 512 bytes in RAM (.data) instead of Flash (.rodata). */
static uint16_t temperature_lookup[256] = {
    0, 100, 200, 300, 400, 500, 600, 700,
    800, 900, 1000, 1100, 1200, 1300, 1400, 1500,
    1600, 1700, 1800, 1900, 2000, 2100, 2200, 2300,
    2400, 2500, 2600, 2700, 2800, 2900, 3000, 3100,
    3200, 3300, 3400, 3500, 3600, 3700, 3800, 3900,
    4000, 4100, 4200, 4300, 4400, 4500, 4600, 4700,
    4800, 4900, 5000, 5100, 5200, 5300, 5400, 5500,
    5600, 5700, 5800, 5900, 6000, 6100, 6200, 6300,
    /* ... remaining entries follow the same pattern ... */
    6400, 6500, 6600, 6700, 6800, 6900, 7000, 7100,
    7200, 7300, 7400, 7500, 7600, 7700, 7800, 7900,
    8000, 8100, 8200, 8300, 8400, 8500, 8600, 8700,
    8800, 8900, 9000, 9100, 9200, 9300, 9400, 9500,
    9600, 9700, 9800, 9900, 10000, 10100, 10200, 10300,
    10400, 10500, 10600, 10700, 10800, 10900, 11000, 11100,
    11200, 11300, 11400, 11500, 11600, 11700, 11800, 11900,
    12000, 12100, 12200, 12300, 12400, 12500, 12600, 12700,
    12800, 12900, 13000, 13100, 13200, 13300, 13400, 13500,
    13600, 13700, 13800, 13900, 14000, 14100, 14200, 14300,
    14400, 14500, 14600, 14700, 14800, 14900, 15000, 15100,
    15200, 15300, 15400, 15500, 15600, 15700, 15800, 15900,
    16000, 16100, 16200, 16300, 16400, 16500, 16600, 16700,
    16800, 16900, 17000, 17100, 17200, 17300, 17400, 17500,
    17600, 17700, 17800, 17900, 18000, 18100, 18200, 18300,
    18400, 18500, 18600, 18700, 18800, 18900, 19000, 19100,
    19200, 19300, 19400, 19500, 19600, 19700, 19800, 19900,
    20000, 20100, 20200, 20300, 20400, 20500, 20600, 20700,
    20800, 20900, 21000, 21100, 21200, 21300, 21400, 21500,
    21600, 21700, 21800, 21900, 22000, 22100, 22200, 22300,
    22400, 22500, 22600, 22700, 22800, 22900, 23000, 23100,
    23200, 23300, 23400, 23500, 23600, 23700, 23800, 23900,
    24000, 24100, 24200, 24300, 24400, 24500, 24600, 24700,
    24800, 24900, 25000, 25100, 25200, 25300, 25400, 25500,
};

static void system_init(void)
{
    hal_uart_init(UART_INSTANCE_1, 115200);
    hal_i2c_init(I2C_INSTANCE_1, 400000);
    hal_can_init(CAN_INSTANCE_1, 500000);

    debug_printf("Sensor Hub v%d.%d (SN: %04X)\r\n",
                 (FW_VERSION >> 4) & 0x0F, FW_VERSION & 0x0F, SERIAL_NUM);
}

#ifndef BUILD_HOST_TESTS
int main(void)
{
    system_init();

    /* Initialize subsystems */
    w25q128_init();
    sensor_task_init();
    proto_init();

    debug_printf("All systems initialized. Starting main loop.\r\n");

    /* In real firmware, FreeRTOS scheduler would start here.
     * For demo, we simulate a simple superloop. */
    uint32_t last_sensor_read = 0;
    uint8_t seq = 0;

    while (1) {
        uint32_t now = hal_get_tick();

        /* Read sensor at configured interval */
        if ((now - last_sensor_read) >= sensor_task_get_interval()) {
            sensor_task_read_once();
            last_sensor_read = now;

            /* Send sensor data via CAN */
            sht30_data_t data;
            if (sensor_task_get_latest(&data) == HAL_OK) {
                can_frame_t frame;
                uint8_t status_flags = 0x03;  /* Sensor OK + Flash OK */
                proto_build_sensor_data(seq++, data.temperature,
                                       data.humidity, 85,
                                       status_flags, &frame);
                hal_can_send(CAN_INSTANCE_1, &frame, 100);
            }
        }

        hal_delay_ms(10);
    }

    return 0;
}
#endif /* BUILD_HOST_TESTS */
