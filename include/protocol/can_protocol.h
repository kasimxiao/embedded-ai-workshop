#ifndef CAN_PROTOCOL_H
#define CAN_PROTOCOL_H

#include "hal/hal_common.h"
#include "hal/hal_can.h"

/* Node IDs */
#define PROTO_NODE_HUB    0x10
#define PROTO_NODE_HOST   0x01

/* Message types */
typedef enum {
    MSG_TYPE_CMD  = 0x1,
    MSG_TYPE_RSP  = 0x2,
    MSG_TYPE_DATA = 0x3,
    MSG_TYPE_EVT  = 0x4,
    MSG_TYPE_ACK  = 0x5,
    MSG_TYPE_ERR  = 0x6
} msg_type_t;

/* Command IDs */
typedef enum {
    CMD_READ_SENSOR    = 0x01,
    CMD_SET_INTERVAL   = 0x02,
    CMD_READ_INFO      = 0x03,
    CMD_DATA_LOGGING   = 0x04
} cmd_id_t;

/* Sensor type for CMD_READ_SENSOR */
typedef enum {
    SENSOR_TEMPERATURE = 0x01,
    SENSOR_HUMIDITY    = 0x02,
    SENSOR_BOTH        = 0x03
} sensor_type_t;

/* Event types */
typedef enum {
    EVT_TEMP_OUT_OF_RANGE   = 0x01,
    EVT_HUM_OUT_OF_RANGE    = 0x02,
    EVT_SENSOR_FAILURE      = 0x03,
    EVT_FLASH_FULL          = 0x04,
    EVT_WATCHDOG_RESET      = 0x05
} event_type_t;

/* Error codes */
typedef enum {
    ERR_NONE              = 0x00,
    ERR_UNKNOWN_CMD       = 0x01,
    ERR_INVALID_PARAM     = 0x02,
    ERR_SENSOR_FAILURE    = 0x03,
    ERR_FLASH_ERROR       = 0x04,
    ERR_BUFFER_OVERFLOW   = 0x05,
    ERR_CRC_MISMATCH      = 0x06,
    ERR_TIMEOUT           = 0x07
} error_code_t;

/* Parsed message structure */
typedef struct {
    msg_type_t type;
    uint8_t    src_node;
    uint8_t    dst_node;
    uint8_t    payload[8];
    uint8_t    dlc;
} proto_msg_t;

/**
 * Build CAN ID from message type, source, and destination
 */
uint32_t proto_build_can_id(msg_type_t type, uint8_t src, uint8_t dst);

/**
 * Parse CAN ID into message type, source, and destination
 */
hal_status_t proto_parse_can_id(uint32_t can_id, msg_type_t *type,
                                uint8_t *src, uint8_t *dst);

/**
 * Parse a raw CAN frame into a protocol message
 */
hal_status_t proto_parse_frame(const can_frame_t *frame, proto_msg_t *msg);

/**
 * Build a CAN frame from a protocol message
 */
hal_status_t proto_build_frame(const proto_msg_t *msg, can_frame_t *frame);

/**
 * Build periodic sensor data message
 * @param seq         Sequence number (0-255)
 * @param temp        Temperature in 0.01 degC
 * @param humidity    Humidity in 0.01 %RH
 * @param battery     Battery level 0-100
 * @param status_flags  Status bit flags
 * @param frame       Output CAN frame
 */
hal_status_t proto_build_sensor_data(uint8_t seq, int16_t temp,
                                     uint16_t humidity, uint8_t battery,
                                     uint8_t status_flags,
                                     can_frame_t *frame);

/**
 * Parse periodic sensor data message
 */
typedef struct {
    uint8_t  seq;
    int16_t  temperature;
    uint16_t humidity;
    uint8_t  battery;
    uint8_t  status_flags;
} sensor_data_msg_t;

hal_status_t proto_parse_sensor_data(const can_frame_t *frame,
                                     sensor_data_msg_t *data);

/**
 * CRC-8 for protocol messages (polynomial 0x31, init 0xFF)
 */
uint8_t proto_calc_crc8(const uint8_t *data, uint8_t len);

/**
 * Initialize protocol handler
 */
hal_status_t proto_init(void);

/**
 * Process incoming CAN frame (call from CAN RX callback)
 */
hal_status_t proto_process_frame(const can_frame_t *frame);

#endif /* CAN_PROTOCOL_H */
