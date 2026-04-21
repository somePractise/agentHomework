cmake_minimum_required(VERSION 3.15)

set(TEST_INCLUDE_DIRS
    ${CMAKE_SOURCE_DIR}/generated
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/src/Dio
)

add_executable(unit_dio
    test_dio.c
    ${CMAKE_SOURCE_DIR}/src/Dio/Dio.c
)

target_include_directories(unit_dio PRIVATE ${TEST_INCLUDE_DIRS})
add_test(NAME unit_dio COMMAND unit_dio)
