#include <stdio.h>
#include <stdbool.h>
#include "ubx_common.h"
#include "ubx_test.h"

// OVERRIDE PATTERN: Default implementations marked as weak (overrideable)
// User can provide strong symbol definitions that will override these

void UBX_OVERRIDEABLE ubx_test_func1() {
    printf("Hello World: Override (default - should not be called)\n");
}

int UBX_OVERRIDEABLE ubx_test_func2() {
    return 122;
}

bool UBX_OVERRIDEABLE ubx_test_func3(int a, int b) {
    return a != b;
}
