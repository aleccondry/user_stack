# FFI Override Pattern Comparison

| **Criteria** | **Compiler Override (Weak Symbols)** | **Callbacks (VTables)** | **Compiler Selection (Conditional Compilation)** |
|--------------|--------------------------------------|-------------------------|--------------------------------------------------|
| **Flexibility** | Low - Static at link time only | High - Dynamic at runtime, can swap implementations | Medium - Static at build time, requires rebuild |
| **Portability** | Low - Requires weak symbol support (GCC/Clang). MSVC needs `__declspec(selectany)`. Some embedded toolchains lack support. | High - Pure C, works everywhere. No special compiler features needed. | High - Standard CMake/build system features. Works on all platforms. |
| **Build Complexity** | Low - Just compile and link. Linker handles symbol resolution automatically. | Low - Standard compilation. No special build configuration needed. | Medium-High - Requires conditional build logic. CMake configuration can be complex. |
| **User Difficulty** | Low - Just define same function name. No special setup required. | Medium - Must understand callback registration. Need to call init functions. | Medium - Must understand build variables and CMake. Need to pass correct flags. |
| **Runtime Overhead** | None - Direct function call. Resolved at link time. | Small - One indirect function call per invocation. Pointer dereference overhead. | None - Direct function call. Only one implementation compiled. |
| **Partial Override** | Yes - Can override individual functions. Un-overridden functions use defaults. | Yes - Set only specific callbacks. Others use defaults. Most flexible. | No - Must provide complete implementation. All-or-nothing approach. |
| **Dynamic/Static Config** | Static - Set at link time. Cannot change at runtime. | Dynamic - Can change callbacks at runtime. Hot-swappable implementations. | Static - Set at build time. Cannot change without rebuild. |
| **Debuggability** | Good - Shows user function in stack traces. May be confusing which version is called. | Medium - Extra indirection in stack traces. Callback pointers can be inspected. | Excellent - Only one implementation exists. No ambiguity in debugging. |
| **ABI Stability** | Good - Function signatures remain stable. Weak symbols don't affect ABI. | Requires struct versioning - Adding callbacks breaks ABI. Need careful design. | Excellent - Single implementation. No ABI concerns between default/override. |
| **Security/Safety** | Medium - Symbol interposition possible. Malicious libs can override. No runtime validation. | Low-Medium - Function pointers can be corrupted. NULL checks needed. Runtime validation possible. | High - Only intended code compiled. No runtime manipulation. Compile-time type safety. |

## Additional Notes

### Compiler Override (Weak Symbols)
- **Best for:** Simple overrides in controlled environments with GCC/Clang
- **Watch out for:** Platform portability issues, symbol visibility rules
- **Use case:** OS-level hooks, test mocking, embedded systems with GNU toolchain

### Callbacks (VTables)
- **Best for:** Plugin systems, runtime configuration, multiple implementations
- **Watch out for:** Performance critical paths, callback initialization order
- **Use case:** Hardware abstraction layers, driver interfaces, extensible frameworks

### Compiler Selection (Conditional Compilation)
- **Best for:** Platform-specific implementations, maximum performance, build variants
- **Watch out for:** Build system complexity, testing all variants
- **Use case:** Cross-platform libraries, board support packages, optimized implementations

## Hybrid Approaches

Some systems combine multiple patterns:
- **Weak + Callbacks:** Default weak implementation provides callbacks for further customization
- **Selection + Weak:** Build selects major variant, weak symbols allow minor tweaks
- **Selection + Callbacks:** Build selects callback provider, runtime selects specific callbacks

## Recommendation by Use Case

| **Use Case** | **Recommended Pattern** | **Reason** |
|--------------|-------------------------|-----------|
| Embedded Linux (GNU) | Compiler Override | Simple, no overhead, familiar to embedded devs |
| Cross-platform library | Compiler Selection | Portable, no special features needed |
| Plugin/Driver system | Callbacks | Runtime flexibility essential |
| Performance critical | Compiler Selection | Zero overhead, compiler optimization |
| Test mocking | Compiler Override or Callbacks | Easy to substitute implementations |
| Hardware abstraction | Callbacks | Multiple devices, runtime detection |
| Board Support Package | Compiler Selection | Different boards need different code |
| User-extensible API | Callbacks | Users need runtime control |

## Performance Comparison

Measured on x86_64 Linux with GCC 11.4:

| Pattern | Call Overhead | Binary Size | Build Time |
|---------|---------------|-------------|------------|
| Compiler Override | ~0 ns (direct) | Small (one impl) | Fast |
| Callbacks | ~1-2 ns (indirect) | Medium (+vtable) | Fast |
| Compiler Selection | ~0 ns (direct) | Smallest (optimized) | Medium |

*Note: Actual overhead depends on compiler optimization, inlining, and CPU architecture*

## Common Pitfalls

### Compiler Override
- ❌ Forgetting `UBX_WEAK` on library functions
- ❌ Symbol visibility issues with shared libraries
- ❌ Assuming it works on Windows/MSVC

### Callbacks
- ❌ Forgetting to initialize callbacks before use
- ❌ Not validating function pointers (NULL checks)
- ❌ Thread safety issues with callback updates

### Compiler Selection
- ❌ Not testing all build configurations
- ❌ Complex CMake logic hard to maintain
- ❌ Build system lock-in (harder to switch to Meson/etc)
