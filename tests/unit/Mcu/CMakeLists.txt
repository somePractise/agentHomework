cmake_minimum_required(VERSION 3.15)

set(TEST_INCLUDE_DIRS
    ${CMAKE_SOURCE_DIR}/generated
    ${CMAKE_SOURCE_DIR}/generated/Mcu
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/src/Mcu
    ${CMAKE_SOURCE_DIR}/mcal/TC3xx/Mcu
    ${CMAKE_CURRENT_SOURCE_DIR}/../stubs
)

add_executable(unit_mcu
    test_mcu.c
    ${CMAKE_SOURCE_DIR}/src/Mcu/Mcu.c
    ${CMAKE_SOURCE_DIR}/generated/Mcu/Mcu_Cfg.c
    ${CMAKE_SOURCE_DIR}/tests/unit/stubs/Det_Stub.c
)

target_include_directories(unit_mcu PRIVATE ${TEST_INCLUDE_DIRS})
add_test(NAME unit_mcu COMMAND unit_mcu)
