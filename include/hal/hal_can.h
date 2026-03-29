#ifndef HAL_CAN_H
#define HAL_CAN_H

#include "hal/hal_common.h"

typedef enum {
    CAN_INSTANCE_1 = 0,
    CAN_INSTANCE_COUNT
} can_instance_t;

/* CAN frame structure */
typedef struct {
    uint32_t id;          /* 11-bit standard ID */
    uint8_t  dlc;         /* Data length code (0-8) */
    uint8_t  data[8];     /* Payload */
} can_frame_t;

/* Callback for received CAN frames */
typedef void (*can_rx_callback_t)(const can_frame_t *frame);

hal_status_t hal_can_init(can_instance_t instance, uint32_t bitrate);

hal_status_t hal_can_send(can_instance_t instance, const can_frame_t *frame,
                          uint32_t timeout_ms);

hal_status_t hal_can_register_rx_callback(can_instance_t instance,
                                          can_rx_callback_t callback);

/* Set acceptance filter (0 = accept all) */
hal_status_t hal_can_set_filter(can_instance_t instance,
                                uint32_t id, uint32_t mask);

#endif /* HAL_CAN_H */
