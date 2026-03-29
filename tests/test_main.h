#ifndef TEST_MAIN_H
#define TEST_MAIN_H

/**
 * Minimal test framework for host-side testing.
 * No external dependencies - just assert + colored output.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int _test_pass = 0;
static int _test_fail = 0;
static const char *_test_current = "";

#define TEST_BEGIN(name) \
    do { \
        _test_current = name; \
        printf("  [RUN ] %s\n", name); \
    } while(0)

#define TEST_END() \
    do { \
        printf("  [PASS] %s\n", _test_current); \
        _test_pass++; \
    } while(0)

#define ASSERT_EQ(expected, actual) \
    do { \
        long long _e = (long long)(expected); \
        long long _a = (long long)(actual); \
        if (_e != _a) { \
            printf("  [FAIL] %s:%d: expected %lld, got %lld\n", \
                   __FILE__, __LINE__, _e, _a); \
            _test_fail++; \
            return; \
        } \
    } while(0)

#define ASSERT_NEQ(expected, actual) \
    do { \
        long long _e = (long long)(expected); \
        long long _a = (long long)(actual); \
        if (_e == _a) { \
            printf("  [FAIL] %s:%d: expected != %lld, got %lld\n", \
                   __FILE__, __LINE__, _e, _a); \
            _test_fail++; \
            return; \
        } \
    } while(0)

#define ASSERT_TRUE(expr) \
    do { \
        if (!(expr)) { \
            printf("  [FAIL] %s:%d: expected true, got false\n", \
                   __FILE__, __LINE__); \
            _test_fail++; \
            return; \
        } \
    } while(0)

#define ASSERT_MEM_EQ(expected, actual, len) \
    do { \
        if (memcmp((expected), (actual), (len)) != 0) { \
            printf("  [FAIL] %s:%d: memory mismatch (%d bytes)\n", \
                   __FILE__, __LINE__, (int)(len)); \
            _test_fail++; \
            return; \
        } \
    } while(0)

#define TEST_SUITE_BEGIN(name) \
    printf("\n=== %s ===\n", name)

#define TEST_SUITE_END() \
    do { \
        printf("\n--- Results: %d passed, %d failed ---\n", \
               _test_pass, _test_fail); \
        return _test_fail > 0 ? 1 : 0; \
    } while(0)

#endif /* TEST_MAIN_H */
