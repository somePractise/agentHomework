cmake_minimum_required(VERSION 3.15)

set(TEST_INCLUDE_DIRS
    ${CMAKE_SOURCE_DIR}/generated
    ${CMAKE_SOURCE_DIR}/generated/CanTrcv
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/src/CanTrcv
    ${CMAKE_CURRENT_SOURCE_DIR}/..
    ${CMAKE_CURRENT_SOURCE_DIR}/../stubs
)

add_executable(unit_cantrcv
    ${CMAKE_SOURCE_DIR}/tests/unit/test_framework.c
    test_cantrcv.c
    ${CMAKE_SOURCE_DIR}/tests/unit/stubs/Det_Stub.c
    ${CMAKE_SOURCE_DIR}/tests/unit/stubs/CanSM_Stub.c
    ${CMAKE_SOURCE_DIR}/tests/unit/stubs/Can_Stub.c
    ${CMAKE_SOURCE_DIR}/tests/unit/stubs/EcuM_Stub.c
    ${CMAKE_SOURCE_DIR}/src/CanTrcv/CanTrcv.c
    ${CMAKE_SOURCE_DIR}/generated/CanTrcv/CanTrcv_Cfg.c
)

target_include_directories(unit_cantrcv PRIVATE ${TEST_INCLUDE_DIRS})
add_test(NAME unit_cantrcv COMMAND unit_cantrcv)
