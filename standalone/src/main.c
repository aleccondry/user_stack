#include <stdio.h>
#include <stdbool.h>

#include "ota/lib.h"
#include "ubx_test.h"

// Forward declaration for callbacks pattern init
#ifdef USE_CALLBACKS
extern void callbacks_test_init(void);
#endif

int main() {
#ifdef USE_CALLBACKS
    // Initialize callbacks for CALLBACKS pattern
    callbacks_test_init();
#endif

    ubx_test_func1();
    int val = ubx_test_func2();
    printf("ubx_test_func2 returned: %d\n", val);
    int a = 10;
    int b = 20;
    bool res = ubx_test_func3(a, b);
    printf("ubx_test_func3(%d, %d) returned: %s\n", a, b, res ? "true" : "false");

    printf("\n");
    ubx_out_test();
    return 0;
}
