cmake_minimum_required(VERSION 3.5)
project(autosar_vs C)

add_library(autosar_vs_static
    src/com_pack.c
    src/Com/Com.c
    src/ComM/ComM.c
    src/PduR/PduR.c
    src/PduR/PduR.c
    src/PduR/PduR.c
    src/Can/Can.c
    src/EcuM/EcuM.c
    src/CanIf/CanIf.c
    src/CanSM/CanSM.c
    src/CanSM/CanSM_Cfg.c
    src/PduR/PduR_Routing.c
    src/SchM.c
    src/Rte.c
    src/Det.c
    src/BswM/BswM.c
    ${CMAKE_CURRENT_SOURCE_DIR}/../generated/PduR/PduR_Cfg.c
)

target_include_directories(autosar_vs_static PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}/src/Com
    ${CMAKE_CURRENT_SOURCE_DIR}/src/PduR
    ${CMAKE_CURRENT_SOURCE_DIR}/src/Can
    ${CMAKE_CURRENT_SOURCE_DIR}/src/CanIf
)

add_executable(unit_com
    tests/unit/unit_com.c
)

target_link_libraries(unit_com PRIVATE autosar_vs_static)

add_executable(unit_pdur
    tests/unit/unit_pdur.c
)

target_link_libraries(unit_pdur PRIVATE autosar_vs_static)

add_executable(unit_rte
    tests/unit/unit_rte.c
)

target_link_libraries(unit_rte PRIVATE autosar_vs_static)

add_executable(unit_canif
    tests/unit/unit_canif.c
)

target_link_libraries(unit_canif PRIVATE autosar_vs_static)

add_executable(unit_ecum
    tests/unit/unit_ecum.c
)

target_link_libraries(unit_ecum PRIVATE autosar_vs_static)

add_executable(unit_schm
    tests/unit/unit_schm.c
)

target_link_libraries(unit_schm PRIVATE autosar_vs_static)

add_executable(unit_det
    tests/unit/unit_det.c
)

target_link_libraries(unit_det PRIVATE autosar_vs_static)

add_executable(unit_bswm
    tests/unit/unit_bswm.c
)

target_link_libraries(unit_bswm PRIVATE autosar_vs_static)

add_executable(unit_cansm
    tests/unit/unit_cansm.c
)

target_link_libraries(unit_cansm PRIVATE autosar_vs_static)

add_test(NAME unit_cansm COMMAND unit_cansm)

add_executable(unit_comm
    tests/unit/unit_comm.c
)

target_link_libraries(unit_comm PRIVATE autosar_vs_static)

add_test(NAME unit_comm COMMAND unit_comm)

enable_testing()
add_test(NAME unit_com COMMAND unit_com)
add_test(NAME unit_pdur COMMAND unit_pdur)
add_test(NAME unit_rte COMMAND unit_rte)
add_test(NAME unit_canif COMMAND unit_canif)
add_test(NAME unit_ecum COMMAND unit_ecum)
add_test(NAME unit_schm COMMAND unit_schm)
add_test(NAME unit_det COMMAND unit_det)
add_test(NAME unit_bswm COMMAND unit_bswm)
