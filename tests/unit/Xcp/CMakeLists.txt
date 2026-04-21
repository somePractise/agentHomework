cmake_minimum_required(VERSION 3.15)

set(TEST_INCLUDE_DIRS
    ${CMAKE_SOURCE_DIR}/generated
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/src/Xcp
    ${CMAKE_CURRENT_SOURCE_DIR}/../stubs
)

add_executable(unit_xcp
    test_xcp.c
    ${CMAKE_SOURCE_DIR}/src/Xcp/Xcp.c
    ${CMAKE_SOURCE_DIR}/tests/unit/stubs/Det_Stub.c
)

target_include_directories(unit_xcp PRIVATE ${TEST_INCLUDE_DIRS})
add_test(NAME unit_xcp COMMAND unit_xcp)
