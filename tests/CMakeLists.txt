cmake_minimum_required(VERSION 3.10)
project(banking_tests)

enable_testing()

# Подключаем GTest
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/../third-party/gtest 
                 ${CMAKE_CURRENT_BINARY_DIR}/gtest)

add_executable(banking_test test_banking.cpp)
target_link_libraries(banking_test 
    banking 
    gtest_main 
    gmock_main
)

target_include_directories(banking_test PRIVATE 
    ${CMAKE_CURRENT_SOURCE_DIR}/../banking/include
)

add_test(NAME banking_test COMMAND banking_test)
