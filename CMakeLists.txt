cmake_minimum_required(VERSION 3.15)
project(AUTOSAR_CP_R24_11_SLIM C CXX)

# Set C standard
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Compiler flags
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wall -Wextra")
# -Wpedantic is suppressed for TriCore: HighTec GCC uses GNU C extensions
# (interrupt attributes, __builtin_tricore_*) that are rejected by pedantic.
if(NOT CMAKE_SYSTEM_PROCESSOR STREQUAL "tricore")
    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wpedantic")
endif()
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -fdata-sections -ffunction-sections")

# Option to enable coverage instrumentation (Gate 4 evidence)
option(ENABLE_COVERAGE "Enable coverage instrumentation (GCC/Clang only)" OFF)
if(ENABLE_COVERAGE)
    if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
        add_compile_options(-O0 -g --coverage)
        add_link_options(--coverage)
    else()
        message(WARNING "ENABLE_COVERAGE is ON but compiler does not support gcov coverage flags")
    endif()
endif()

# Option to disable target MCAL sources and use host mocks for CI/host testing
option(DISABLE_TARGET_MCAL "Disable target MCAL sources and use host mocks" OFF)

# Legacy pre-R24-11 CAN + MCU skeletons (src/Can/Can_Bsw.{c,h},
# mcal/TC3xx/Can/Can.{c,h}, src/Mcu/Mcu.{c,h}, unit_mcal_can, unit_mcu).
# Kept in the tree for historical reference but EXCLUDED from the default
# build: the legacy Mcu_ConfigType / Can_HwType flat layouts conflict with
# the R24-11 *_Arch.h types used by the iLLD adapters + CanIf after Phase 3.
# Enable only if you know why you need it (historical test resurrection).
option(ENABLE_LEGACY_CAN_SKELETON
       "Compile legacy pre-R24-11 CAN + MCU skeletons (incompatible with R24-11 *_Arch.h)"
       OFF)

# Include directories (generated configs first)
include_directories(
    ${CMAKE_SOURCE_DIR}/generated
    ${CMAKE_SOURCE_DIR}/generated/Det
    ${CMAKE_SOURCE_DIR}/generated/WdgIf
    ${CMAKE_SOURCE_DIR}/generated/WdgM
    ${CMAKE_SOURCE_DIR}/generated/EcuM
    ${CMAKE_SOURCE_DIR}/generated/BswM
    ${CMAKE_SOURCE_DIR}/generated/Com
    ${CMAKE_SOURCE_DIR}/generated/PduR
    ${CMAKE_SOURCE_DIR}/generated/CanSM
    ${CMAKE_SOURCE_DIR}/generated/CanIf
    ${CMAKE_SOURCE_DIR}/generated/ComM
    ${CMAKE_SOURCE_DIR}/generated/CanTrcv
    ${CMAKE_SOURCE_DIR}/generated/Nm
    ${CMAKE_SOURCE_DIR}/generated/CanNm
    ${CMAKE_SOURCE_DIR}/generated/CanTp
    ${CMAKE_SOURCE_DIR}/generated/Os
    ${CMAKE_SOURCE_DIR}/generated/Can
    ${CMAKE_SOURCE_DIR}/generated/Port
    ${CMAKE_SOURCE_DIR}/generated/Mcu
    ${CMAKE_SOURCE_DIR}/generated/Adc
    ${CMAKE_SOURCE_DIR}/generated/Pwm
    ${CMAKE_SOURCE_DIR}/generated/Dma
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/src/Std_Types
    ${CMAKE_SOURCE_DIR}/src/Det
    ${CMAKE_SOURCE_DIR}/src/EcuM
    ${CMAKE_SOURCE_DIR}/src/BswM
    ${CMAKE_SOURCE_DIR}/src/Com
    ${CMAKE_SOURCE_DIR}/src/PduR
    ${CMAKE_SOURCE_DIR}/src/CanSM
    ${CMAKE_SOURCE_DIR}/src/CanIf
    ${CMAKE_SOURCE_DIR}/src/ComM
    ${CMAKE_SOURCE_DIR}/src/CanTrcv
    ${CMAKE_SOURCE_DIR}/src/Board
    ${CMAKE_SOURCE_DIR}/src/Dio
    ${CMAKE_SOURCE_DIR}/src/Adc
    ${CMAKE_SOURCE_DIR}/src/Pwm
    ${CMAKE_SOURCE_DIR}/src/Dma
    ${CMAKE_SOURCE_DIR}/src/SchM
    ${CMAKE_SOURCE_DIR}/src/Dem
    ${CMAKE_SOURCE_DIR}/src/WdgIf
    ${CMAKE_SOURCE_DIR}/src/WdgM
    ${CMAKE_SOURCE_DIR}/src/Os
    ${CMAKE_SOURCE_DIR}/src/Rte
    ${CMAKE_SOURCE_DIR}/src/Nm
    ${CMAKE_SOURCE_DIR}/src/CanNm
    ${CMAKE_SOURCE_DIR}/src/CanTp
    ${CMAKE_SOURCE_DIR}/src/CryIf
    ${CMAKE_SOURCE_DIR}/src/Csm
    ${CMAKE_SOURCE_DIR}/src/Crypto
    ${CMAKE_SOURCE_DIR}/src/KeyM
    ${CMAKE_SOURCE_DIR}/src/SecOC
    ${CMAKE_SOURCE_DIR}/src/StbM
    ${CMAKE_SOURCE_DIR}/src/Xcp
    ${CMAKE_SOURCE_DIR}/src/App
    ${CMAKE_SOURCE_DIR}/mcal
    ${CMAKE_SOURCE_DIR}/mcal/include
    ${CMAKE_SOURCE_DIR}/mcal/TC3xx/Can
    ${CMAKE_SOURCE_DIR}/mcal/TC3xx/Port
    ${CMAKE_SOURCE_DIR}/mcal/TC3xx/Mcu
    ${CMAKE_SOURCE_DIR}/mcal/TC3xx/Dio
    ${CMAKE_SOURCE_DIR}/mcal/TC3xx/Adc
    ${CMAKE_SOURCE_DIR}/mcal/TC3xx/Pwm
    ${CMAKE_SOURCE_DIR}/mcal/TC3xx/Dma
)

# iLLD integration: only when -DiLLD_ROOT=<path> is provided (target builds).
# SYSTEM suppresses all compiler warnings from iLLD vendor headers (TriCore
# GCC extensions, anonymous structs, etc.) that are not our code to fix.
#
# Guard: DEFINED alone is not enough — an empty `-DiLLD_ROOT=` or stale cache
# entry passes DEFINED but leaves the path empty, which would configure OK and
# blow up at compile. Require a non-empty value.
if(DEFINED iLLD_ROOT AND NOT iLLD_ROOT STREQUAL "")
    include_directories(SYSTEM
        ${iLLD_ROOT}/src/BaseSw/iLLD/TC3xx/Tricore
        ${iLLD_ROOT}/src/BaseSw/iLLD/TC3xx/Tricore/Can/Can
        ${iLLD_ROOT}/src/BaseSw/iLLD/TC3xx/Tricore/Can/Std
        ${iLLD_ROOT}/src/BaseSw/iLLD/TC3xx/Tricore/Can/_PinMap
        ${iLLD_ROOT}/src/BaseSw/iLLD/TC3xx/Tricore/Port/Std
        ${iLLD_ROOT}/src/BaseSw/iLLD/TC3xx/Tricore/Scu/Std
        ${iLLD_ROOT}/src/BaseSw/iLLD/TC3xx/Tricore/Src/Std
        ${iLLD_ROOT}/src/BaseSw/iLLD/TC3xx/Tricore/Cpu/Std
        ${iLLD_ROOT}/src/BaseSw/iLLD/TC3xx/Infra/Sfr/TC37AED/_Reg
        ${iLLD_ROOT}/src/BaseSw/iLLD/TC3xx/Infra/Sfr/TC37AED/_PinMap
        ${iLLD_ROOT}/src/BaseSw/Platform
        ${iLLD_ROOT}/src/BaseSw/Infra
        ${iLLD_ROOT}/src/BaseSw/Service/CpuGeneric
    )
    message(STATUS "iLLD_ROOT set to ${iLLD_ROOT} — iLLD headers included")
else()
    if(NOT DISABLE_TARGET_MCAL)
        # Fail early: without iLLD_ROOT the target MCAL sources reference
        # Ifx*.h that are not on the include path, so the build will explode
        # deep in Can_iLLD_Adapter.c with unhelpful errors. Better to bail
        # at configure time with a clear message.
        message(FATAL_ERROR
            "DISABLE_TARGET_MCAL=OFF but iLLD_ROOT is not set. "
            "Either pass -DiLLD_ROOT=<path-to-iLLD-V1.21.0> to build the "
            "iLLD adapter, or pass -DDISABLE_TARGET_MCAL=ON for the "
            "host-mock CI build.")
    endif()
endif()

# BSW source files — explicit list (no GLOB_RECURSE to avoid stale-cache bugs).
# _Cfg.c files are excluded: generated by the config toolchain at build time.
# App sources are handled separately below (excluded from host/CI builds).
set(BSW_SOURCES
    src/BswM/BswM.c
    src/CanIf/CanIf.c
    src/CanNm/CanNm.c
    src/CanSM/CanSM.c
    src/CanTp/CanTp.c
    src/CanTrcv/CanTrcv.c
    src/Com/Com.c
    src/ComM/ComM.c
    src/ComM/ComM_skeleton.c
    src/CryIf/CryIf.c
    src/Crypto/Crypto.c
    src/Csm/Csm.c
    src/Dem/Dem.c
    src/Det/Det.c
    src/Dio/Dio.c
    src/Dma/Dma.c
    src/EcuM/EcuM.c
    src/KeyM/KeyM.c
    src/Nm/Nm.c
    src/Os/Os.c
    src/Os/Os_Isr.c
    src/Os/Os_Spinlock.c
    src/Os/Os_Tasks.c
    src/PduR/PduR.c
    src/PduR/PduR_Routing.c
    src/Pwm/Pwm.c
    src/Rte/Rte.c
    src/SecOC/SecOC.c
    src/StbM/StbM.c
    src/WdgIf/WdgIf.c
    src/WdgM/WdgM.c
    src/Xcp/Xcp.c
)

# App sources: only included in target (non-host) builds.
if(NOT DISABLE_TARGET_MCAL)
    list(APPEND BSW_SOURCES
        src/App/App.c
        src/App/TpUpper.c
        src/Board/Board.c
        src/Adc/Adc.c
    )
endif()

# Legacy skeletons (opt-in only — see ENABLE_LEGACY_CAN_SKELETON option).
# These .c files use pre-R24-11 Can.h / Mcu.h flat types that conflict with
# the Arch.h types used by the iLLD adapters in a single TU.
if(ENABLE_LEGACY_CAN_SKELETON)
    list(APPEND BSW_SOURCES
        src/Can/Can_Bsw.c
        src/Mcu/Mcu.c
    )
    message(STATUS "ENABLE_LEGACY_CAN_SKELETON=ON — building legacy Can_Bsw.c + Mcu.c "
                   "(uses pre-R24-11 Can.h/Mcu.h types)")
endif()

# Generated config sources — GLOB is intentional here: these files are produced
# by tools/generate_config.py at configure time and are never tracked in git.
file(GLOB_RECURSE GENERATED_SOURCES
    "generated/*/*.c"
)

# MCAL source files — explicit list.
# _Cfg.c and _Sim.c are excluded from the target build library; they are
# linked only into the test executables that need them.
if(NOT DISABLE_TARGET_MCAL)
    set(MCAL_SOURCES
        mcal/TC3xx/Can/Can_iLLD_Adapter.c
        mcal/TC3xx/Adc/Adc.c
        mcal/TC3xx/Dio/Dio.c
        mcal/TC3xx/Dma/Dma.c
        mcal/TC3xx/Mcu/Mcu_iLLD_Adapter.c
        mcal/TC3xx/Port/Port_iLLD_Adapter.c
        mcal/TC3xx/Pwm/Pwm.c
    )
else()
    set(MCAL_SOURCES
        mcal/host_mock/Can_mock.c
        mcal/host_mock/Mcu_mock.c
        mcal/host_mock/Port_mock.c
    )
endif()

# Combine all sources
set(SOURCES ${BSW_SOURCES} ${GENERATED_SOURCES} ${MCAL_SOURCES})

# Create the full BSW library only for non-host builds.
# Host/CI builds (DISABLE_TARGET_MCAL=ON) compile only the test executables.
if(NOT DISABLE_TARGET_MCAL)
    add_library(autosar_bsw STATIC ${SOURCES})
endif()

# Application executable
if(NOT DISABLE_TARGET_MCAL)
    add_executable(app src/App/main.c)
    target_link_libraries(app autosar_bsw)
endif()

if(TARGET app)
    if(CMAKE_SYSTEM_PROCESSOR STREQUAL "tricore")
        if(CMAKE_C_COMPILER MATCHES "ctc(\\.exe)?$")
            target_sources(app PRIVATE
                ${CMAKE_SOURCE_DIR}/target/tc377/startup/tasking/cstart.c
                ${CMAKE_SOURCE_DIR}/target/tc377/startup/tasking/cstart_tc1.c
                ${CMAKE_SOURCE_DIR}/target/tc377/startup/tasking/cstart_tc2.c
            )
            target_include_directories(app PRIVATE ${CMAKE_SOURCE_DIR}/target/tc377/startup/tasking)
        elseif(CMAKE_C_COMPILER MATCHES "tricore-elf-gcc(\\.exe)?$")
            target_sources(app PRIVATE
                ${CMAKE_SOURCE_DIR}/target/tc377/startup/hightec/startup_tc377.S
                ${CMAKE_SOURCE_DIR}/target/tc377/startup/hightec/vectors_tc377.S
                ${CMAKE_SOURCE_DIR}/target/tc377/startup/hightec/startup_tc377.c
            )
        else()
            message(WARNING "TriCore build detected but compiler is unknown; startup code not added.")
        endif()
    endif()
endif()

# Tests
enable_testing()
add_subdirectory(tests)

