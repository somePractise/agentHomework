cmake_minimum_required(VERSION 3.15)

# unit_mcu tests the legacy pre-R24-11 Mcu.c skeleton with the flat
# Mcu_ClockConfigType layout. After Phase 3, generated/Mcu/Mcu_Cfg.{h,c}
# was migrated to the R24-11 nested Mcu_ClockSettingConfigType layout, which
# the legacy test_mcu.c does not understand. Gated behind the same
# ENABLE_LEGACY_CAN_SKELETON option so the full legacy skeleton family
# (Can + Mcu) toggles together.
if(ENABLE_LEGACY_CAN_SKELETON)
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
endif()
