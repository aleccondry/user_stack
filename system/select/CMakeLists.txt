cmake_minimum_required(VERSION 3.16)

# Generate compile_commands.json
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# SELECT PATTERN: Conditionally compile either default or user-provided implementation
# If UBX_USER_IMPL is defined and the file exists, use it instead of the default
if(DEFINED UBX_USER_IMPL AND EXISTS ${UBX_USER_IMPL})
    message(STATUS "SELECT: Using user-provided implementation: ${UBX_USER_IMPL}")
    set(bindings_src ${UBX_USER_IMPL})
else()
    message(STATUS "SELECT: Using default implementation")
    set(bindings_src ${CMAKE_CURRENT_SOURCE_DIR}/ubx_test.c)
endif()

# Create Linux static library
add_library(ubx_linux STATIC ${bindings_src})

# Include the shared header directory
target_include_directories(ubx_linux PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/../include)

# Where to place the compiled C lib.
set_target_properties(ubx_linux PROPERTIES
    ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib
    LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib
)

# Initialize variables for Rust library build
set(staticlib_name libtest_crate.a)
set(rust_lib_src_dir ${CMAKE_BINARY_DIR}/updatebox/lib)
set(rust_lib_src_include_dir ${CMAKE_BINARY_DIR}/updatebox/include)
set(rust_lib_output ${rust_lib_src_dir}/${staticlib_name})

add_custom_command(
    OUTPUT ${rust_lib_output}
    COMMAND UBX_BUILD_DIR=${CMAKE_BINARY_DIR}
            UBX_BINDINGS_DIR=${CMAKE_CURRENT_SOURCE_DIR}
            make
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/../../test_crate
    COMMENT "Building Rust library"
)

# Tie the custom command to a target.
add_custom_target(rust_src_lib ALL DEPENDS ${rust_lib_output})
add_dependencies(rust_src_lib ubx_linux)

# Pass static lib and include dir location to parent.
set(RUST_LIB_OUTPUT "${rust_lib_output};ubx_linux" PARENT_SCOPE)
set(RUST_LIB_INCLUDE_DIR ${rust_lib_src_include_dir} PARENT_SCOPE)
