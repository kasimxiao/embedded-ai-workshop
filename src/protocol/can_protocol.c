/**
 * CAN Protocol Implementation
 *
 * NOTE: This file is INTENTIONALLY left partially implemented.
 * Lab 3 asks participants to use Claude Code to complete it.
 *
 * Implemented: CAN ID build/parse, CRC-8
 * TODO (Lab 3): sensor data build/parse, command handling
 */

#include "protocol/can_protocol.h"
#include "app/sensor_task.h"
#include <string.h>

/* Device info constants */
#define DEVICE_HW_VERSION   0x12  /* v1.2 */
#define DEVICE_FW_VERSION   0x10  /* v1.0 */
#define DEVICE_SERIAL       0x0001
#define DEVICE_SENSOR_COUNT 1

uint32_t proto_build_can_id(msg_type_t type, uint8_t src, uint8_t dst)
{
    return ((uint32_t)(type & 0x07) << 8) |
           ((uint32_t)(src & 0x0F) << 4) |
           ((uint32_t)(dst & 0x0F));
}

hal_status_t proto_parse_can_id(uint32_t can_id, msg_type_t *type,
                                uint8_t *src, uint8_t *dst)
{
    if (can_id > 0x7FF) return HAL_ERROR;  /* 11-bit max */

    *type = (msg_type_t)((can_id >> 8) & 0x07);
    *src  = (can_id >> 4) & 0x0F;
    *dst  = can_id & 0x0F;
    return HAL_OK;
}

hal_status_t proto_parse_frame(const can_frame_t *frame, proto_msg_t *msg)
{
    if (!frame || !msg) return HAL_ERROR;

    hal_status_t ret = proto_parse_can_id(frame->id, &msg->type,
                                          &msg->src_node, &msg->dst_node);
    if (ret != HAL_OK) return ret;

    msg->dlc = frame->dlc;
    memcpy(msg->payload, frame->data, frame->dlc);
    return HAL_OK;
}

hal_status_t proto_build_frame(const proto_msg_t *msg, can_frame_t *frame)
{
    if (!msg || !frame) return HAL_ERROR;
    if (msg->dlc > 8) return HAL_ERROR;

    frame->id = proto_build_can_id(msg->type, msg->src_node, msg->dst_node);
    frame->dlc = msg->dlc;
    memcpy(frame->data, msg->payload, msg->dlc);
    return HAL_OK;
}

uint8_t proto_calc_crc8(const uint8_t *data, uint8_t len)
{
    uint8_t crc = 0xFF;
    for (uint8_t i = 0; i < len; i++) {
        crc ^= data[i];
        for (uint8_t bit = 0; bit < 8; bit++) {
            if (crc & 0x80) {
                crc = (crc << 1) ^ 0x31;
            } else {
                crc = crc << 1;
            }
        }
    }
    return crc;
}

/* ============================================================
 * TODO: The following functions are stubs for Lab 3.
 * Participants will ask Claude Code to implement them
 * based on the protocol spec in docs/can_protocol_spec.md
 * ============================================================ */

hal_status_t proto_build_sensor_data(uint8_t seq, int16_t temp,
                                     uint16_t humidity, uint8_t battery,
                                     uint8_t status_flags,
                                     can_frame_t *frame)
{
    /* TODO: Implement in Lab 3
     * Build a periodic sensor data CAN frame per docs/can_protocol_spec.md
     * Byte layout: [seq, temp_hi, temp_lo, hum_hi, hum_lo, battery, status, crc8]
     */
    (void)seq; (void)temp; (void)humidity;
    (void)battery; (void)status_flags; (void)frame;
    return HAL_ERROR;
}

hal_status_t proto_parse_sensor_data(const can_frame_t *frame,
                                     sensor_data_msg_t *data)
{
    /* TODO: Implement in Lab 3
     * Parse a periodic sensor data CAN frame per docs/can_protocol_spec.md
     * Verify CRC-8 over bytes 0-6, reject if mismatch
     */
    (void)frame; (void)data;
    return HAL_ERROR;
}

hal_status_t proto_init(void)
{
    /* TODO: Implement in Lab 3 (bonus) */
    return HAL_ERROR;
}

hal_status_t proto_process_frame(const can_frame_t *frame)
{
    /* TODO: Implement in Lab 3 (bonus)
     * Handle CMD_READ_SENSOR, CMD_SET_INTERVAL, CMD_READ_INFO
     */
    (void)frame;
    return HAL_ERROR;
}
