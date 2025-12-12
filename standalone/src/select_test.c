#include "ubx_test.h"
#include <stdio.h>
#include <stdbool.h>

// SELECT PATTERN: This file is compiled INSTEAD of the default library implementation
// CMake is configured to use this file via UBX_USER_IMPL variable
// Only ONE implementation is compiled - no linking conflicts

void ubx_test_func1() {
    printf("Hello World: Select: SUCCESS (user selected)\n");
}

int ubx_test_func2() {
    return 2;
}

bool ubx_test_func3(int a, int b) {
    return (a == b);
}
