cmake_minimum_required(VERSION 3.15)

set(TEST_INCLUDE_DIRS
    ${CMAKE_SOURCE_DIR}/generated
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/src/KeyM
)

add_executable(unit_keym
    test_keym.c
    ${CMAKE_SOURCE_DIR}/src/KeyM/KeyM.c
)

target_include_directories(unit_keym PRIVATE ${TEST_INCLUDE_DIRS})
add_test(NAME unit_keym COMMAND unit_keym)
