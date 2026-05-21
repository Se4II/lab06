cmake_minimum_required(VERSION 3.10)
project(banking_lab)
set(PRINT_VERSION_MAJOR 0)
set(PRINT_VERSION_MINOR 1)
set(PRINT_VERSION_PATCH 0)
set(PRINT_VERSION_TWEAK 0)
set(PRINT_VERSION ${PRINT_VERSION_MAJOR}.${PRINT_VERSION_MINOR}.${PRINT_VERSION_PATCH}.${PRINT_VERSION_TWEAK})
set(PRINT_VERSION_STRING "v${PRINT_VERSION}")

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(BUILD_TESTS "Build tests with GTest" OFF)
option(CODE_COVERAGE "Enable code coverage" OFF)

add_subdirectory(banking)

if(BUILD_TESTS)
    add_subdirectory(tests)
    
    if(CODE_COVERAGE AND CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(banking PRIVATE --coverage -O0 -g)
        target_link_options(banking PRIVATE --coverage)
    endif()
endif()

include(CPackConfig.cmake)
