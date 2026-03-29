# W25Q128 SPI Flash - Command Reference

> Excerpted from Winbond W25Q128JV Datasheet

## Basic Information
- Interface: SPI (Mode 0 and Mode 3)
- Capacity: 128Mbit (16MB)
- Page Size: 256 bytes
- Sector Size: 4KB (smallest erasable unit)
- Block Size: 64KB
- Max SPI Clock: 133MHz
- Address: 24-bit (3 bytes)

## Pin Configuration
| Pin  | Function           |
|------|--------------------|
| CS#  | Chip Select (active low) |
| CLK  | SPI Clock          |
| DI   | Data In (MOSI)     |
| DO   | Data Out (MISO)    |

## Command Table

### Read Commands
| Command         | Opcode | Address | Dummy | Data    |
|-----------------|--------|---------|-------|---------|
| Read Data       | 0x03   | 3 bytes | 0     | 1+ bytes|
| Fast Read       | 0x0B   | 3 bytes | 1 byte| 1+ bytes|

### Write Commands
| Command         | Opcode | Address | Data     | Notes              |
|-----------------|--------|---------|----------|--------------------|
| Page Program    | 0x02   | 3 bytes | 1-256 B  | Must erase first   |
| Write Enable    | 0x06   | -       | -        | Required before write/erase |
| Write Disable   | 0x04   | -       | -        |                    |

### Erase Commands
| Command         | Opcode | Address | Time (typ) | Time (max) |
|-----------------|--------|---------|------------|------------|
| Sector Erase 4K | 0x20  | 3 bytes | 45ms       | 400ms      |
| Block Erase 32K | 0x52  | 3 bytes | 120ms      | 1600ms     |
| Block Erase 64K | 0xD8  | 3 bytes | 150ms      | 2000ms     |
| Chip Erase      | 0xC7  | -       | 40s        | 200s       |

### Status/ID Commands
| Command            | Opcode | Response   |
|--------------------|--------|------------|
| Read Status Reg 1  | 0x05   | 1 byte     |
| Read Status Reg 2  | 0x35   | 1 byte     |
| Write Status Reg   | 0x01   | -          |
| Read JEDEC ID      | 0x9F   | 3 bytes    |
| Read Unique ID     | 0x4B   | 8 bytes    |

## Status Register 1 (read with 0x05)

| Bit | Name  | Description                         |
|-----|-------|-------------------------------------|
| 7   | SRP0  | Status Register Protect 0           |
| 6   | SEC   | Sector/Block Protect                |
| 5   | TB    | Top/Bottom Protect                  |
| 4   | BP2   | Block Protect Bit 2                 |
| 3   | BP1   | Block Protect Bit 1                 |
| 2   | BP0   | Block Protect Bit 0                 |
| 1   | WEL   | Write Enable Latch (read-only)      |
| 0   | BUSY  | Erase/Write In Progress (read-only) |

## JEDEC ID
- Manufacturer ID: 0xEF (Winbond)
- Device ID: 0x4018 (W25Q128)

## Programming Sequence
```
1. Send Write Enable (0x06)
2. Send Page Program (0x02) + Address + Data (max 256 bytes)
3. Poll Status Register (0x05) until BUSY bit = 0
```

## Erase Sequence
```
1. Send Write Enable (0x06)
2. Send Sector Erase (0x20) + Address
3. Poll Status Register (0x05) until BUSY bit = 0 (up to 400ms)
```

## Important Notes
- Pages must be erased before programming (erase sets bits to 1, program clears to 0)
- Page program cannot cross 256-byte page boundaries
- Write Enable must be sent before every program/erase operation
- BUSY bit must be checked before any new operation
