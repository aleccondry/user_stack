#include <stdio.h>
#include <stdbool.h>
#include "ubx_test.h"

// SELECT PATTERN: Default implementation
// This file is only compiled if no user implementation is provided
// via UBX_USER_IMPL CMake variable

void ubx_test_func1() {
    printf("Hello World: Select (default)\n");
}

int ubx_test_func2() {
    return 121;
}

bool ubx_test_func3(int a, int b) {
    return a % b == 0;
}
