cmake_minimum_required(VERSION 3.15)

set(TEST_INCLUDE_DIRS
    ${CMAKE_SOURCE_DIR}/generated
    ${CMAKE_SOURCE_DIR}/generated/PduR
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/src/PduR
    ${CMAKE_SOURCE_DIR}/src/CanIf
    ${CMAKE_CURRENT_SOURCE_DIR}/..
    ${CMAKE_CURRENT_SOURCE_DIR}/../stubs
)

add_executable(unit_pdur_routing
    ${CMAKE_SOURCE_DIR}/tests/unit/test_framework.c
    test_PduR_Routing.c
    ${CMAKE_SOURCE_DIR}/tests/unit/stubs/Det_Stub.c
    ${CMAKE_SOURCE_DIR}/tests/unit/stubs/CanIf_Stub.c
    ${CMAKE_SOURCE_DIR}/tests/unit/stubs/CanNm_Stub.c
    ${CMAKE_SOURCE_DIR}/tests/unit/stubs/CanTp_Stub.c
    ${CMAKE_SOURCE_DIR}/src/PduR/PduR_Routing.c
    ${CMAKE_SOURCE_DIR}/generated/PduR/PduR_Cfg.c
)

target_include_directories(unit_pdur_routing PRIVATE ${TEST_INCLUDE_DIRS})
add_test(NAME unit_pdur_routing COMMAND unit_pdur_routing)
