#include "ubx_test.h"
#include "ubx_callbacks.h"
#include <stdio.h>
#include <stdbool.h>

// CALLBACKS PATTERN: Override behavior at runtime using callback registration
// The library provides default implementations and a callback structure
// Users register their callbacks before calling the functions

// User's custom implementations
static void custom_test_func1(void) {
    printf("Hello World: Callbacks: SUCCESS (user callback)\n");
}

static int custom_test_func2(void) {
    return 3;
}

static bool custom_test_func3(int a, int b) {
    return (a <= b);
}

// Custom callback structure
static const ubx_test_callbacks_t custom_callbacks = {
    .test_func1 = custom_test_func1,
    .test_func2 = custom_test_func2,
    .test_func3 = custom_test_func3,
};

// This function registers our callbacks
void callbacks_test_init(void) {
    ubx_test_set_callbacks(&custom_callbacks);
}
