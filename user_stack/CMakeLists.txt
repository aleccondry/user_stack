cmake_minimum_required(VERSION 3.16)
project(user_stack LANGUAGES C)

set(SOURCE_FILES src/main.c)

if (CURR_TEST STREQUAL "override")
    message(STATUS "Building with OVERRIDE pattern: Weak symbol override")
    # Override pattern: User code has strong symbols, library has weak symbols
    list(APPEND SOURCE_FILES src/override_test.c)
    
elseif (CURR_TEST STREQUAL "select")
    message(STATUS "Building with SELECT pattern: Conditional compilation")
    # Select pattern: Tell the library to use our implementation instead of default
    set(UBX_USER_IMPL ${CMAKE_CURRENT_SOURCE_DIR}/src/select_test.c)
    # Don't add to SOURCE_FILES - it will be compiled as part of the library
    
elseif (CURR_TEST STREQUAL "callbacks")
    message(STATUS "Building with CALLBACKS pattern: Runtime callback registration")
    # Callbacks pattern: User registers callbacks at runtime
    list(APPEND SOURCE_FILES src/callbacks_test.c)
    add_compile_definitions(USE_CALLBACKS)
    
else()
    message(FATAL_ERROR "CURR_TEST variable not set or invalid. Please set to 'override', 'select', or 'callbacks'.")
endif()

# Build bindings
add_subdirectory(../bindings/${CURR_TEST} ${CMAKE_CURRENT_BINARY_DIR}/bindings)

# Build your executable
add_executable(user_stack ${SOURCE_FILES})

# Add the Rust lib as a dependency and link files.
add_dependencies(user_stack rust_src_lib)
target_include_directories(user_stack PRIVATE ${RUST_LIB_INCLUDE_DIR})
target_link_libraries(user_stack PRIVATE ${RUST_LIB_OUTPUT})

# Place final binary into ./build.
set_target_properties(user_stack PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/build)
