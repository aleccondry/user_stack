# FFI Override Patterns

This project demonstrates three different ways to override C FFI bindings used in Rust.

## Pattern 1: Override (Weak Symbols)

**Location:** `system/override/`

**How it works:**
- Library functions are marked with `UBX_OVERRIDEABLE` (weak symbols)
- User provides strong symbol definitions
- Linker chooses strong symbols over weak ones at link time

**Pros:**
- Simple and clean
- Compile-time resolution
- No runtime overhead

**Cons:**
- Requires compiler support for weak symbols
- Not portable to all platforms (e.g., MSVC needs different syntax)
- Override happens at link time only

**Example:**
```c
// Library (system/override/ubx_test.c)
void UBX_OVERRIDEABLE ubx_test_func1() {
    printf("Default implementation\n");
}

// User code (standalone/src/override_test.c)
void ubx_test_func1() {
    printf("User override\n");  // This wins!
}
```

## Pattern 2: Select (Conditional Compilation)

**Location:** `system/select/`

**How it works:**
- CMake conditionally compiles either default or user implementation
- Only ONE version is ever compiled into the binary
- No symbol conflicts possible

**Pros:**
- 100% portable across all compilers
- No runtime overhead
- No symbol conflicts - only one implementation exists
- Most efficient (dead code elimination)

**Cons:**
- Requires build system support
- Must decide at build time
- More complex CMake logic

**Example:**
```cmake
# In system/select/CMakeLists.txt
if(DEFINED UBX_USER_IMPL AND EXISTS ${UBX_USER_IMPL})
    set(bindings_src ${UBX_USER_IMPL})  # Use user's file
else()
    set(bindings_src ${CMAKE_CURRENT_SOURCE_DIR}/ubx_test.c)  # Use default
endif()
```

## Pattern 3: Callbacks (Runtime Registration)

**Location:** `system/callbacks/`

**How it works:**
- Library provides default implementations
- Public functions dispatch through callback pointers
- User registers custom callbacks at runtime

**Pros:**
- 100% portable
- Can change behavior at runtime
- Can switch between implementations dynamically
- Most flexible

**Cons:**
- Small runtime overhead (indirect function call)
- Requires callback registration code
- More complex API

**Example:**
```c
// Library provides callback structure
typedef struct {
    void (*test_func1)(void);
    int (*test_func2)(void);
    bool (*test_func3)(int a, int b);
} ubx_test_callbacks_t;

void ubx_test_set_callbacks(const ubx_test_callbacks_t* callbacks);

// User registers callbacks
ubx_test_callbacks_t my_callbacks = {
    .test_func1 = my_custom_func1,
    .test_func2 = my_custom_func2,
    .test_func3 = my_custom_func3,
};
ubx_test_set_callbacks(&my_callbacks);
```

## When to Use Each Pattern

### Use **Override** when:
- You control the build environment
- GCC/Clang compilation
- Want simplest code
- Don't need runtime flexibility

### Use **Select** when:
- Need maximum portability
- Want best performance
- Have complex build configurations
- Different implementations for different targets

### Use **Callbacks** when:
- Need runtime flexibility
- Want to switch implementations dynamically
- Building plugin systems
- Performance overhead is acceptable
- Supporting multiple platforms without conditional compilation

## Running the Examples

```bash
# Test all three patterns
make all

# Test individual patterns
make CURR_TEST=override
make CURR_TEST=select
make CURR_TEST=callbacks
```

## Architecture Notes

- **Override:** Relies on linker behavior with weak symbols
- **Select:** Pure conditional compilation, no special features needed
- **Callbacks:** Uses function pointers, works everywhere

All three patterns achieve the same goal (overriding FFI functions) through different mechanisms, each with its own tradeoffs.
