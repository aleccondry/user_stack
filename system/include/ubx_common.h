#pragma once

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Attribute for functions that can be overridden by user implementations
 *
 * Usage:
 *   // In your .c file (implementation):
 *   UBX_WEAK int32_t ubx_connect(uint32_t timeout) {
 *       // Default implementation
 *   }
 *
 *   // In user's .c file (override):
 *   int32_t ubx_connect(uint32_t timeout) {
 *       // Custom implementation - no UBX_WEAK needed
 *   }
 *
 * Note: The weak attribute must be in the definition (.c file), not declaration (.h file)
 */
#ifndef UBX_WEAK
    #if defined(__GNUC__) || defined(__clang__)
        #define UBX_WEAK __attribute__((weak))
    #elif defined(__ICCARM__)
        #define UBX_WEAK __weak
    #elif defined(__CC_ARM) || defined(__ARMCC_VERSION)
        #define UBX_WEAK __attribute__((weak))
    #else
        #warning "Weak symbol support not available on this compiler"
        #define UBX_WEAK
    #endif
#endif

/**
 * @brief Prevent function inlining
 *
 * Useful for weak functions to ensure a symbol is generated.
 */
#ifndef UBX_NOINLINE
    #if defined(__GNUC__) || defined(__clang__)
        #define UBX_NOINLINE __attribute__((noinline))
    #else
        #define UBX_NOINLINE
    #endif
#endif

/**
 * @brief Mark function as potentially unused (suppress warnings)
 */
#ifndef UBX_UNUSED
    #if defined(__GNUC__) || defined(__clang__)
        #define UBX_UNUSED __attribute__((unused))
    #else
        #define UBX_UNUSED
    #endif
#endif

/**
 * @brief Combine weak and noinline for overrideable functions.
 */
#define UBX_OVERRIDEABLE UBX_WEAK UBX_NOINLINE

#ifdef __cplusplus
}
#endif
