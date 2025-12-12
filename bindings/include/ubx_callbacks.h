#pragma once

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Callback structure for ubx_test functions
 * 
 * CALLBACKS PATTERN: Users can override behavior by setting callbacks
 * at runtime instead of compile-time linking.
 */
typedef struct {
    void (*test_func1)(void);
    int (*test_func2)(void);
    bool (*test_func3)(int a, int b);
} ubx_test_callbacks_t;

/**
 * @brief Set custom callbacks for ubx_test functions
 * 
 * @param callbacks Pointer to callback structure. Pass NULL to restore defaults.
 */
void ubx_test_set_callbacks(const ubx_test_callbacks_t* callbacks);

/**
 * @brief Get current callbacks (for inspection or chaining)
 * 
 * @return Pointer to current callback structure
 */
const ubx_test_callbacks_t* ubx_test_get_callbacks(void);

#ifdef __cplusplus
}
#endif
