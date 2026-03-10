cmake_minimum_required(VERSION 4.2)

project(
    get_time
    VERSION 0.1.0
    DESCRIPTION "Display current time in selected city timezones"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Ensure out-of-source builds
if(CMAKE_SOURCE_DIR STREQUAL CMAKE_BINARY_DIR)
    message(FATAL_ERROR "In-source builds are not allowed. Use a build directory.")
endif()

find_package(Catch2 3 REQUIRED)

enable_testing()

add_subdirectory(lib)
add_subdirectory(src)
add_subdirectory(tests)
