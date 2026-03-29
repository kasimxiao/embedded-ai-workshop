cmake_minimum_required(VERSION 3.20)
project(sensor_hub C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

option(BUILD_HOST_TESTS "Build host-side unit tests (no cross-compiler needed)" OFF)

# Common include paths
include_directories(${CMAKE_SOURCE_DIR}/include)

if(BUILD_HOST_TESTS)
    # ============================================================
    # Host-side build: native compiler, for unit testing
    # ============================================================
    message(STATUS "Building HOST-SIDE unit tests (no ARM toolchain needed)")

    add_compile_definitions(BUILD_HOST_TESTS)
    add_compile_options(-Wall -Wextra -Werror -g -O0)

    # HAL stub library (mock hardware)
    add_library(hal_stub
        src/hal/hal_stub.c
    )

    # Protocol library (testable logic)
    add_library(protocol
        src/protocol/can_protocol.c
    )
    target_link_libraries(protocol hal_stub)

    # Test executables
    enable_testing()

    # Test: CAN Protocol
    add_executable(test_protocol tests/test_protocol.c)
    target_link_libraries(test_protocol protocol hal_stub)
    add_test(NAME test_protocol COMMAND test_protocol)

    # Test: SHT30 driver (once implemented in Lab 2)
    if(EXISTS "${CMAKE_SOURCE_DIR}/src/drivers/sht30.c")
        add_executable(test_sht30 tests/test_sht30.c src/drivers/sht30.c)
        target_link_libraries(test_sht30 hal_stub)
        add_test(NAME test_sht30 COMMAND test_sht30)
    endif()

    # Test: Sensor task
    if(EXISTS "${CMAKE_SOURCE_DIR}/src/drivers/sht30.c")
        add_executable(test_sensor_task tests/test_sensor_task.c
            src/app/sensor_task.c src/drivers/sht30.c)
        target_link_libraries(test_sensor_task hal_stub)
        add_test(NAME test_sensor_task COMMAND test_sensor_task)
    endif()

else()
    # ============================================================
    # Target build: ARM cross-compiler for STM32F407
    # ============================================================
    message(STATUS "Building for STM32F407 target")

    add_compile_options(
        -mcpu=cortex-m4
        -mthumb
        -mfloat-abi=hard
        -mfpu=fpv4-sp-d16
        -ffunction-sections
        -fdata-sections
        -Wall -Wextra
        -Os
    )

    add_link_options(
        -mcpu=cortex-m4
        -mthumb
        -mfloat-abi=hard
        -mfpu=fpv4-sp-d16
        -Wl,--gc-sections
        -Wl,-Map=${CMAKE_BINARY_DIR}/firmware.map
        -specs=nosys.specs
        -specs=nano.specs
    )

    # Firmware sources
    set(FIRMWARE_SOURCES
        src/app/main.c
        src/app/sensor_task.c
        src/drivers/w25q128.c
        src/protocol/can_protocol.c
    )

    # Add sht30.c if it exists (created during Lab 2)
    if(EXISTS "${CMAKE_SOURCE_DIR}/src/drivers/sht30.c")
        list(APPEND FIRMWARE_SOURCES src/drivers/sht30.c)
    endif()

    add_executable(firmware.elf ${FIRMWARE_SOURCES})

    # Generate binary and hex files
    add_custom_command(TARGET firmware.elf POST_BUILD
        COMMAND ${CMAKE_OBJCOPY} -O binary firmware.elf firmware.bin
        COMMAND ${CMAKE_OBJCOPY} -O ihex firmware.elf firmware.hex
        COMMAND ${CMAKE_SIZE} firmware.elf
        COMMENT "Generating firmware.bin and firmware.hex"
    )
endif()
