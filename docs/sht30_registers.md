# SHT30 Temperature & Humidity Sensor - Register Reference

> Excerpted from Sensirion SHT30-DIS Datasheet for AI-assisted driver development

## Basic Information
- Interface: I2C
- Default Address: 0x44 (ADDR pin LOW), 0x45 (ADDR pin HIGH)
- Supply Voltage: 2.15V - 5.5V
- Max I2C Clock: 1MHz

## I2C Commands

All commands are 16-bit (MSB first).

### Single Shot Measurement

| Repeatability | Clock Stretching Enabled | Clock Stretching Disabled |
|--------------|-------------------------|--------------------------|
| High         | 0x2C06                  | 0x2400                   |
| Medium       | 0x2C0D                  | 0x240B                   |
| Low          | 0x2C10                  | 0x2416                   |

### Periodic Measurement (start)

| Repeatability | 0.5 mps | 1 mps  | 2 mps  | 4 mps  | 10 mps |
|--------------|---------|--------|--------|--------|--------|
| High         | 0x2032  | 0x2130 | 0x2236 | 0x2334 | 0x2737 |
| Medium       | 0x2024  | 0x2126 | 0x2220 | 0x2322 | 0x2721 |
| Low          | 0x202F  | 0x212D | 0x222B | 0x2329 | 0x272A |

### Other Commands

| Command           | Code   | Description                              |
|-------------------|--------|------------------------------------------|
| Fetch Data        | 0xE000 | Read measurement data (periodic mode)    |
| Break             | 0x3093 | Stop periodic measurement                |
| Soft Reset        | 0x30A2 | Software reset                           |
| Heater Enable     | 0x306D | Turn on internal heater                  |
| Heater Disable    | 0x3066 | Turn off internal heater                 |
| Read Status       | 0xF32D | Read 16-bit status register              |
| Clear Status      | 0x3041 | Clear status register                    |

## Measurement Data Format

After a single shot or fetch command, the sensor returns **6 bytes**:

```
Byte 0: Temperature MSB
Byte 1: Temperature LSB
Byte 2: Temperature CRC
Byte 3: Humidity MSB
Byte 4: Humidity LSB
Byte 5: Humidity CRC
```

### Temperature Conversion
```
T [degC] = -45 + 175 * (raw_temp / 65535.0)
```
Where `raw_temp = (Byte0 << 8) | Byte1`

### Humidity Conversion
```
RH [%] = 100 * (raw_hum / 65535.0)
```
Where `raw_hum = (Byte3 << 8) | Byte4`

## CRC-8 Checksum

Each 2-byte data word is followed by a CRC-8 checksum byte.

- Polynomial: 0x31 (x^8 + x^5 + x^4 + 1)
- Initialization: 0xFF
- Final XOR: 0x00
- Input/Output reflection: None

### CRC Calculation Example (C pseudocode)
```
uint8_t crc = 0xFF;
for each byte in data[2]:
    crc ^= byte;
    for bit = 0 to 7:
        if (crc & 0x80):
            crc = (crc << 1) ^ 0x31;
        else:
            crc = crc << 1;
return crc;
```

### CRC Verification Examples
| Data (hex) | CRC (hex) |
|------------|-----------|
| 0xBEEF     | 0x92      |
| 0x0000     | 0x81      |
| 0xFFFF     | 0xAC      |

## Status Register (16-bit, read with 0xF32D)

| Bit   | Description              | Value                    |
|-------|--------------------------|--------------------------|
| 15    | Alert pending            | 0: no alert, 1: alert    |
| 14    | Reserved                 | -                        |
| 13    | Heater status            | 0: off, 1: on            |
| 12    | Reserved                 | -                        |
| 11    | RH tracking alert        | 0: no alert, 1: alert    |
| 10    | T tracking alert         | 0: no alert, 1: alert    |
| 9:5   | Reserved                 | -                        |
| 4     | System reset detected    | 0: no reset, 1: reset    |
| 3:2   | Reserved                 | -                        |
| 1     | Command status           | 0: success, 1: failed    |
| 0     | Write data checksum      | 0: correct, 1: failed    |

## Timing

| Operation              | Duration (max) |
|------------------------|----------------|
| Power-up time          | 1 ms           |
| Soft reset time        | 1.5 ms         |
| Measurement (high rep) | 15.5 ms        |
| Measurement (med rep)  | 6.5 ms         |
| Measurement (low rep)  | 4.5 ms         |
