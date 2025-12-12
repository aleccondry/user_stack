#include <stdio.h>
#include <stdbool.h>
#include "ubx_test.h"
#include "ubx_callbacks.h"

// CALLBACKS PATTERN: Default implementations that can be overridden at runtime

// Default implementations
static void default_test_func1(void) {
    printf("Hello World: Callbacks (default)\n");
}

static int default_test_func2(void) {
    return 123;
}

static bool default_test_func3(int a, int b) {
    return a == b;
}

// Default callback structure
static const ubx_test_callbacks_t default_callbacks = {
    .test_func1 = default_test_func1,
    .test_func2 = default_test_func2,
    .test_func3 = default_test_func3,
};

// Current active callbacks (starts as default)
static const ubx_test_callbacks_t* active_callbacks = &default_callbacks;

// Public API to set callbacks
void ubx_test_set_callbacks(const ubx_test_callbacks_t* callbacks) {
    if (callbacks == NULL) {
        active_callbacks = &default_callbacks;
    } else {
        active_callbacks = callbacks;
    }
}

// Public API to get callbacks
const ubx_test_callbacks_t* ubx_test_get_callbacks(void) {
    return active_callbacks;
}

// Public interface functions that dispatch to callbacks
void ubx_test_func1(void) {
    if (active_callbacks && active_callbacks->test_func1) {
        active_callbacks->test_func1();
    }
}

int ubx_test_func2(void) {
    if (active_callbacks && active_callbacks->test_func2) {
        return active_callbacks->test_func2();
    }
    return 0;
}

bool ubx_test_func3(int a, int b) {
    if (active_callbacks && active_callbacks->test_func3) {
        return active_callbacks->test_func3(a, b);
    }
    return false;
}
