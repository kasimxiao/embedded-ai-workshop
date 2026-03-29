# Embedded AI Workshop - STM32 Smart Sensor Hub

## Project Overview
A smart sensor hub based on STM32F407VGT6 that collects temperature/humidity (SHT30),
stores data to external Flash (W25Q128), and communicates with host via CAN bus using
a custom protocol.

This project is designed for learning how to use AI coding assistants like Kiro
in embedded development workflows.

## Hardware Platform
- MCU: STM32F407VGT6 (ARM Cortex-M4F, 168MHz, 1MB Flash, 192KB RAM)
- RTOS: FreeRTOS v10.5.1
- Sensors: SHT30 (I2C1, address 0x44)
- External Flash: W25Q128 (SPI1, 16MB)
- Communication: CAN1 (500kbps, with host PC)
- Debug: UART1 (115200 8N1)

## Toolchain
- Compiler: arm-none-eabi-gcc 12.3
- Build system: CMake 3.20+ with Ninja
- Debugger: OpenOCD + GDB

## Build Commands
```bash
# Configure (cross-compile for STM32)
cmake -B build -G Ninja -DCMAKE_TOOLCHAIN_FILE=cmake/arm-toolchain.cmake

# Build firmware
ninja -C build

# Build host-side unit tests (runs on PC, no hardware needed)
cmake -B build-host -G Ninja -DBUILD_HOST_TESTS=ON
ninja -C build-host
ctest --test-dir build-host --output-on-failure
```

## Code Conventions
- Language: C11
- Naming: module_action_object (e.g., sht30_read_temperature, can_send_frame)
- All peripheral access through HAL layer, never direct register writes in app code
- No dynamic memory allocation (malloc/free forbidden), all buffers statically allocated
- Max function length: 50 lines
- All public functions must have declarations in corresponding header files
- Use stdint.h types (uint8_t, uint32_t, etc.), never use plain int for hardware interfaces

## Memory Budget
- Flash usage target: < 256KB (of 1MB available)
- RAM usage target: < 64KB (of 192KB available)
- Each FreeRTOS task stack: 512 bytes default

## Directory Structure
- src/hal/       - Hardware Abstraction Layer (GPIO, UART, SPI, I2C, CAN, Timer)
- src/drivers/   - Device drivers (SHT30, W25Q128)
- src/app/       - Application logic (sensor task, storage task, comm task)
- src/protocol/  - Communication protocol (CAN message framing, command handling)
- include/       - Header files (mirrors src/ structure)
- tests/         - Host-side unit tests (compile with native gcc, no hardware needed)
- docs/          - Hardware datasheets excerpts, register maps
- labs/          - Workshop exercises
