cmake_minimum_required(VERSION 3.15)

set(TEST_INCLUDE_DIRS
    ${CMAKE_SOURCE_DIR}/generated
    ${CMAKE_SOURCE_DIR}/generated/Com
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/src/Com
    ${CMAKE_SOURCE_DIR}/tests/unit
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/../stubs
)

add_executable(unit_com
    ${CMAKE_SOURCE_DIR}/tests/unit/test_framework.c
    test_Com.c
    ${CMAKE_SOURCE_DIR}/tests/unit/stubs/Det_Stub.c
    ${CMAKE_SOURCE_DIR}/tests/unit/stubs/PduR_Stub.c
    ${CMAKE_SOURCE_DIR}/src/Com/Com.c
    ${CMAKE_SOURCE_DIR}/generated/Com/Com_Cfg.c
)

target_include_directories(unit_com PRIVATE ${TEST_INCLUDE_DIRS})

add_test(NAME unit_com COMMAND unit_com)
