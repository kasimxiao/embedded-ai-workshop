#!/bin/bash
# Quick test runner - no CMake needed, just gcc
# Usage: ./scripts/run_tests.sh

set -e

PROJECT_DIR="$(cd "$(dirname "$0")/.." && pwd)"
cd "$PROJECT_DIR"

CC="${CC:-gcc}"
CFLAGS="-Wall -Wextra -g -O0 -DBUILD_HOST_TESTS -Iinclude"
PASS=0
FAIL=0

echo "============================================"
echo "  Embedded AI Workshop - Host Tests"
echo "============================================"
echo ""

# Test 1: Protocol tests
echo "[BUILD] test_protocol..."
$CC $CFLAGS -o /tmp/test_protocol \
    tests/test_protocol.c \
    src/protocol/can_protocol.c \
    src/app/sensor_task.c \
    src/drivers/sht30.c \
    src/hal/hal_stub.c 2>&1

echo "[RUN  ] test_protocol"
if /tmp/test_protocol; then
    PASS=$((PASS + 1))
else
    FAIL=$((FAIL + 1))
fi
echo ""

# Test 2: SHT30 driver tests (only if sht30.c exists)
if [ -f "src/drivers/sht30.c" ]; then
    echo "[BUILD] test_sht30..."
    $CC $CFLAGS -o /tmp/test_sht30 \
        tests/test_sht30.c \
        src/drivers/sht30.c \
        src/hal/hal_stub.c 2>&1

    echo "[RUN  ] test_sht30"
    if /tmp/test_sht30; then
        PASS=$((PASS + 1))
    else
        FAIL=$((FAIL + 1))
    fi
    echo ""
else
    echo "[SKIP ] test_sht30 - src/drivers/sht30.c not found (create it in Lab 2)"
    echo ""
fi

# Test 3: Sensor task tests (only if sht30.c exists)
if [ -f "src/drivers/sht30.c" ]; then
    echo "[BUILD] test_sensor_task..."
    $CC $CFLAGS -o /tmp/test_sensor_task \
        tests/test_sensor_task.c \
        src/app/sensor_task.c \
        src/drivers/sht30.c \
        src/hal/hal_stub.c 2>&1

    echo "[RUN  ] test_sensor_task"
    if /tmp/test_sensor_task; then
        PASS=$((PASS + 1))
    else
        FAIL=$((FAIL + 1))
    fi
    echo ""
else
    echo "[SKIP ] test_sensor_task - needs sht30.c (Lab 2)"
    echo ""
fi

# Summary
echo "============================================"
echo "  Results: $PASS suites passed, $FAIL failed"
echo "============================================"

# Cleanup
rm -f /tmp/test_protocol /tmp/test_sht30 /tmp/test_sensor_task

exit $FAIL
