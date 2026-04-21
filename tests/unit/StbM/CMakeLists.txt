cmake_minimum_required(VERSION 3.15)

set(TEST_INCLUDE_DIRS
    ${CMAKE_SOURCE_DIR}/generated
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/src/StbM
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/../stubs
)

add_executable(unit_stbm
    ${CMAKE_SOURCE_DIR}/tests/unit/test_framework.c
    test_StbM.c
    ${CMAKE_SOURCE_DIR}/tests/unit/stubs/Det_Stub.c
    ${CMAKE_SOURCE_DIR}/src/StbM/StbM.c
)

target_include_directories(unit_stbm PRIVATE ${TEST_INCLUDE_DIRS})

add_test(NAME unit_stbm COMMAND unit_stbm)
add_executable(unit_stbm test_stbm.c)
target_link_libraries(unit_stbm autosar_bsw)
add_test(NAME unit_stbm COMMAND unit_stbm)
