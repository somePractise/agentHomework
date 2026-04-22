cmake_minimum_required(VERSION 3.15)

set(TEST_INCLUDE_DIRS
    ${CMAKE_SOURCE_DIR}/generated
    ${CMAKE_SOURCE_DIR}/generated/Com
    ${CMAKE_SOURCE_DIR}/generated/PduR
    ${CMAKE_SOURCE_DIR}/generated/CanIf
    ${CMAKE_SOURCE_DIR}/generated/CanSM
    ${CMAKE_SOURCE_DIR}/generated/ComM
    ${CMAKE_SOURCE_DIR}/generated/CanTrcv
    ${CMAKE_SOURCE_DIR}/generated/Can
    ${CMAKE_SOURCE_DIR}/generated/Port
    ${CMAKE_SOURCE_DIR}/generated/Adc
    ${CMAKE_SOURCE_DIR}/generated/Pwm
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/src/Std_Types
    ${CMAKE_SOURCE_DIR}/src/Board
    ${CMAKE_SOURCE_DIR}/src/Com
    ${CMAKE_SOURCE_DIR}/src/PduR
    ${CMAKE_SOURCE_DIR}/src/Can
    ${CMAKE_SOURCE_DIR}/src/CanIf
    ${CMAKE_SOURCE_DIR}/src/CanSM
    ${CMAKE_SOURCE_DIR}/src/CanNm
    ${CMAKE_SOURCE_DIR}/mcal/TC3xx/Can
    ${CMAKE_SOURCE_DIR}/mcal/TC3xx/Port
    ${CMAKE_SOURCE_DIR}/mcal/TC3xx/Mcu
    ${CMAKE_SOURCE_DIR}/mcal/TC3xx/Dio
    ${CMAKE_SOURCE_DIR}/mcal/TC3xx/Adc
    ${CMAKE_SOURCE_DIR}/mcal/TC3xx/Pwm
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/stubs
)

add_executable(unit_com_pdur
    test_framework.c
    test_com_pdur.c
    stubs/Det_Stub.c
    stubs/CanIf_Stub.c
    stubs/CanTp_Stub.c
    stubs/CanNm_Stub.c
    ${CMAKE_SOURCE_DIR}/src/Com/Com.c
    ${CMAKE_SOURCE_DIR}/generated/Com/Com_Cfg.c
    ${CMAKE_SOURCE_DIR}/src/PduR/PduR.c
    ${CMAKE_SOURCE_DIR}/src/PduR/PduR_Routing.c
    ${CMAKE_SOURCE_DIR}/generated/PduR/PduR_Cfg.c
)

target_include_directories(unit_com_pdur PRIVATE ${TEST_INCLUDE_DIRS})

add_executable(unit_canif
    test_framework.c
    test_canif.c
    stubs/Det_Stub.c
    stubs/Can_Stub.c
    stubs/CanTrcv_Stub.c
    stubs/PduR_Stub.c
    stubs/CanSM_Stub.c
    ${CMAKE_SOURCE_DIR}/src/CanIf/CanIf.c
    ${CMAKE_SOURCE_DIR}/generated/CanIf/CanIf_Cfg.c
    ${CMAKE_SOURCE_DIR}/generated/CanTrcv/CanTrcv_Cfg.c
)

target_include_directories(unit_canif PRIVATE ${TEST_INCLUDE_DIRS})

# unit_can tests the legacy Can_Bsw skeleton (pre-R24-11 Can.h types).
# After Phase 3, Can_Bsw.c is gated behind ENABLE_LEGACY_CAN_SKELETON because its
# legacy types conflict with R24-11 Can_Arch.h in the same translation unit.
# This test is only built when the skeleton is enabled.
if(ENABLE_LEGACY_CAN_SKELETON)
    add_executable(unit_can
        test_framework.c
        test_can.c
        stubs/Det_Stub.c
        stubs/Can_Stub.c
        ${CMAKE_SOURCE_DIR}/src/Can/Can_Bsw.c
        ${CMAKE_SOURCE_DIR}/generated/Can/Can_Cfg.c
    )
    target_include_directories(unit_can PRIVATE ${TEST_INCLUDE_DIRS})
endif()

add_executable(unit_comm
    test_framework.c
    test_comm.c
    stubs/Det_Stub.c
    stubs/CanSM_Stub.c
    stubs/CanNm_Stub.c
    ${CMAKE_SOURCE_DIR}/src/ComM/ComM.c
    ${CMAKE_SOURCE_DIR}/generated/ComM/ComM_Cfg.c
    ${CMAKE_SOURCE_DIR}/src/Nm/Nm.c
    ${CMAKE_SOURCE_DIR}/generated/Nm/Nm_Cfg.c
)

target_include_directories(unit_comm PRIVATE ${TEST_INCLUDE_DIRS})

add_executable(unit_rte
    test_framework.c
    test_rte.c
    stubs/Det_Stub.c
    stubs/PduR_Stub.c
    ${CMAKE_SOURCE_DIR}/src/Com/Com.c
    ${CMAKE_SOURCE_DIR}/generated/Com/Com_Cfg.c
    ${CMAKE_SOURCE_DIR}/src/Rte/Rte.c
    ${CMAKE_SOURCE_DIR}/src/Os/Os_Spinlock.c
)

target_include_directories(unit_rte PRIVATE ${TEST_INCLUDE_DIRS})

add_executable(unit_mcal_port
    test_framework.c
    test_mcal_port.c
    hal/mcal_hal.c
    ${CMAKE_SOURCE_DIR}/mcal/TC3xx/Port/Port.c
    ${CMAKE_SOURCE_DIR}/generated/Port/Port_Cfg.c
)

target_include_directories(unit_mcal_port PRIVATE ${TEST_INCLUDE_DIRS})
target_compile_definitions(unit_mcal_port PRIVATE MCAL_HOST_TEST)

add_executable(unit_mcal_pwm
    test_framework.c
    test_mcal_pwm.c
    hal/mcal_hal.c
    ${CMAKE_SOURCE_DIR}/mcal/TC3xx/Pwm/Pwm.c
    ${CMAKE_SOURCE_DIR}/generated/Pwm/Pwm_Cfg.c
    ${CMAKE_SOURCE_DIR}/mcal/TC3xx/Dio/Dio.c
)

target_include_directories(unit_mcal_pwm PRIVATE ${TEST_INCLUDE_DIRS})
target_compile_definitions(unit_mcal_pwm PRIVATE MCAL_HOST_TEST PWM_HW_ENABLE=0)

# unit_mcal_can tests the legacy Can.c + Can_Sim.c skeleton (pre-R24-11).
# unit_mcal_can.c includes Can.h + Can_Cfg.h; after Phase 3, Can_Cfg.h now
# transitively pulls Can_Arch.h, which conflicts with Can.h inside this TU.
# Gated behind ENABLE_LEGACY_CAN_SKELETON — re-enable only if you first port
# the test off Can.h onto Can_Arch.h + direct-linkage CanIf stubs.
if(ENABLE_LEGACY_CAN_SKELETON)
    add_executable(unit_mcal_can
        test_framework.c
        unit_mcal_can.c
        hal/mcal_hal.c
        ${CMAKE_SOURCE_DIR}/mcal/TC3xx/Can/Can.c
        ${CMAKE_SOURCE_DIR}/mcal/TC3xx/Can/Can_Utils.c
        ${CMAKE_SOURCE_DIR}/mcal/TC3xx/Can/Can_Sim.c
        ${CMAKE_SOURCE_DIR}/generated/Can/Can_Cfg.c
    )
    target_include_directories(unit_mcal_can PRIVATE ${TEST_INCLUDE_DIRS})
    target_compile_definitions(unit_mcal_can PRIVATE MCAL_HOST_TEST)
endif()


add_subdirectory(Com)
add_subdirectory(Adc)
add_subdirectory(CanNm)
add_subdirectory(CanSM)
add_subdirectory(CanTp)
add_subdirectory(CanTrcv)
# ComM is fully covered by unit_comm defined above
add_subdirectory(CryIf)
add_subdirectory(Crypto)
add_subdirectory(Csm)
add_subdirectory(Dio)
add_subdirectory(Dma)
add_subdirectory(KeyM)
add_subdirectory(Mcu)
add_subdirectory(PduR)
add_subdirectory(StbM)
add_subdirectory(Std_Types)
add_subdirectory(WdgM)
add_subdirectory(Xcp)

add_test(NAME unit_com_pdur COMMAND unit_com_pdur)
add_test(NAME unit_canif COMMAND unit_canif)
add_test(NAME unit_comm COMMAND unit_comm)
add_test(NAME unit_rte COMMAND unit_rte)
add_test(NAME unit_mcal_port COMMAND unit_mcal_port)
add_test(NAME unit_mcal_pwm COMMAND unit_mcal_pwm)
if(ENABLE_LEGACY_CAN_SKELETON)
    add_test(NAME unit_mcal_can COMMAND unit_mcal_can)
endif()
