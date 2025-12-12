#include "ubx_test.h"
#include <stdio.h>
#include <stdbool.h>

// OVERRIDE PATTERN: Strong symbols override weak library symbols
// The library implementation uses UBX_OVERRIDEABLE (weak symbols)
// These strong definitions will be chosen by the linker

void ubx_test_func1() {
    printf("Hello World: Override: SUCCESS (user override)\n");
}

int ubx_test_func2() {
    return 1;
}

bool ubx_test_func3(int a, int b) {
    return (a > b);
}
