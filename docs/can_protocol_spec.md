# CAN Communication Protocol Specification

> Custom protocol for Sensor Hub <-> Host PC communication

## Overview
- CAN Bus: 500 kbps, Standard Frame (11-bit ID)
- Node ID: Sensor Hub = 0x10, Host PC = 0x01
- Message format: CAN ID encodes source/dest/type, data in payload

## CAN ID Format (11-bit)

```
Bit 10..8: Message Type (3 bits)
Bit  7..4: Source Node ID (4 bits)
Bit  3..0: Destination Node ID (4 bits)
```

### Message Types
| Type | Code | Direction    | Description               |
|------|------|-------------|---------------------------|
| CMD  | 0x1  | Host -> Hub | Command request           |
| RSP  | 0x2  | Hub -> Host | Command response          |
| DATA | 0x3  | Hub -> Host | Periodic sensor data      |
| EVT  | 0x4  | Hub -> Host | Event/alarm notification  |
| ACK  | 0x5  | Both        | Acknowledgment            |
| ERR  | 0x6  | Both        | Error notification        |

### CAN ID Examples
```
Host sends CMD to Hub:  Type=0x1, Src=0x01, Dst=0x10 => ID = 0x110
Hub responds to Host:   Type=0x2, Src=0x10, Dst=0x01 => ID = 0x301
Hub sends DATA to Host: Type=0x3, Src=0x10, Dst=0x01 => ID = 0x501
```

## Command Definitions (CMD: Host -> Hub)

### Read Sensor Data (CMD_ID = 0x01)
Request:
```
Byte 0: CMD_ID = 0x01
Byte 1: Sensor Type (0x01=Temperature, 0x02=Humidity, 0x03=Both)
Byte 2-7: Reserved (0x00)
```

Response (RSP):
```
Byte 0: CMD_ID = 0x01
Byte 1: Status (0x00=OK, 0x01=Error)
Byte 2-3: Temperature (int16_t, unit: 0.01 degC, e.g., 2550 = 25.50C)
Byte 4-5: Humidity (uint16_t, unit: 0.01 %RH, e.g., 6530 = 65.30%)
Byte 6-7: Reserved
```

### Set Sampling Interval (CMD_ID = 0x02)
Request:
```
Byte 0: CMD_ID = 0x02
Byte 1-2: Interval in milliseconds (uint16_t, big-endian, 100-60000)
Byte 3-7: Reserved (0x00)
```

Response (RSP):
```
Byte 0: CMD_ID = 0x02
Byte 1: Status (0x00=OK, 0x01=Invalid interval)
Byte 2-7: Reserved
```

### Read Device Info (CMD_ID = 0x03)
Request:
```
Byte 0: CMD_ID = 0x03
Byte 1-7: Reserved
```

Response (RSP):
```
Byte 0: CMD_ID = 0x03
Byte 1: Hardware Version (major.minor packed: 0x12 = v1.2)
Byte 2: Firmware Version (major.minor packed: 0x10 = v1.0)
Byte 3-4: Serial Number (uint16_t, big-endian)
Byte 5: Sensor Count
Byte 6-7: Reserved
```

### Start/Stop Data Logging (CMD_ID = 0x04)
Request:
```
Byte 0: CMD_ID = 0x04
Byte 1: Action (0x01=Start, 0x00=Stop)
Byte 2-7: Reserved
```

Response (RSP):
```
Byte 0: CMD_ID = 0x04
Byte 1: Status (0x00=OK, 0x01=Flash full, 0x02=Flash error)
Byte 2-5: Records stored (uint32_t, big-endian)
Byte 6-7: Reserved
```

## Periodic Data Message (DATA: Hub -> Host)

Sent at configured interval when data reporting is enabled.

```
Byte 0: Sequence number (uint8_t, 0-255, wraps around)
Byte 1-2: Temperature (int16_t, unit: 0.01 degC)
Byte 3-4: Humidity (uint16_t, unit: 0.01 %RH)
Byte 5: Battery level (uint8_t, 0-100 %)
Byte 6: Status flags:
         Bit 0: Sensor OK
         Bit 1: Flash OK
         Bit 2: Low battery warning
         Bit 3: Temperature alarm (out of range)
         Bit 4-7: Reserved
Byte 7: CRC-8 (over Byte 0-6, same polynomial as SHT30: 0x31)
```

## Event Message (EVT: Hub -> Host)

```
Byte 0: Event Type:
        0x01 = Temperature out of range
        0x02 = Humidity out of range
        0x03 = Sensor communication failure
        0x04 = Flash storage full (>90%)
        0x05 = System watchdog reset occurred
Byte 1-2: Event data (context-dependent, int16_t)
Byte 3-6: Timestamp (uint32_t, seconds since boot, big-endian)
Byte 7: CRC-8
```

## Error Codes
| Code | Description                  |
|------|------------------------------|
| 0x00 | No error                     |
| 0x01 | Unknown command              |
| 0x02 | Invalid parameter            |
| 0x03 | Sensor communication failure |
| 0x04 | Flash read/write error       |
| 0x05 | Buffer overflow              |
| 0x06 | CRC mismatch                 |
| 0x07 | Timeout                      |

## Multi-frame Protocol

For data larger than 8 bytes (e.g., reading flash log), use segmented transfer:

First frame:
```
Byte 0: 0xF0 | segment_count (upper nibble = 0xF, lower = total segments)
Byte 1-7: First 7 bytes of data
```

Subsequent frames:
```
Byte 0: segment_index (1, 2, 3, ...)
Byte 1-7: Next 7 bytes of data
```

Last frame:
```
Byte 0: 0xE0 | data_length_in_this_frame (upper nibble = 0xE)
Byte 1-N: Remaining data bytes
Byte N+1: CRC-8 over all payload bytes
```
