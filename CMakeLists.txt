cmake_minimum_required(VERSION 3.15)
project(AUTOSAR_CP_R24_11_SLIM C CXX ASM)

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
    # iLLD V1.21.0 (github.com/Infineon/illd_release_tc3x @ a6ec6bb) layout.
    # _PinMap is flat at Tricore/_PinMap (not per-module). SFR + Platform live
    # under src/BaseSw/Infra, NOT under iLLD/TC3xx/Infra. Targeting TC37xED
    # (HITEX KIT_A2G_TC377_5V_TRB_S TriBoard uses the ED variant).
    # mcal/TC3xx/iLLD_config hosts our project-side Ifx_Cfg.h — iLLD's
    # *_cfg.h headers include it unconditionally and the drop does not
    # supply a default.
    include_directories(
        ${CMAKE_SOURCE_DIR}/mcal/TC3xx/iLLD_config
    )
    include_directories(SYSTEM
        ${iLLD_ROOT}/src/BaseSw/iLLD/TC3xx/Tricore
        ${iLLD_ROOT}/src/BaseSw/iLLD/TC3xx/Tricore/Can/Can
        ${iLLD_ROOT}/src/BaseSw/iLLD/TC3xx/Tricore/Can/Std
        ${iLLD_ROOT}/src/BaseSw/iLLD/TC3xx/Tricore/Port/Std
        ${iLLD_ROOT}/src/BaseSw/iLLD/TC3xx/Tricore/Scu/Std
        ${iLLD_ROOT}/src/BaseSw/iLLD/TC3xx/Tricore/Src/Std
        ${iLLD_ROOT}/src/BaseSw/iLLD/TC3xx/Tricore/Cpu/Std
        ${iLLD_ROOT}/src/BaseSw/iLLD/TC3xx/Tricore/_PinMap
        ${iLLD_ROOT}/src/BaseSw/iLLD/TC3xx/Tricore/_PinMap/TC37xED
        ${iLLD_ROOT}/src/BaseSw/iLLD/TC3xx/Tricore/_Lib
        ${iLLD_ROOT}/src/BaseSw/Infra/Sfr/TC37xED
        ${iLLD_ROOT}/src/BaseSw/Infra/Platform
        ${iLLD_ROOT}/src/BaseSw/Infra/Ssw
        ${iLLD_ROOT}/src/BaseSw/Service/CpuGeneric
    )
    message(STATUS "iLLD_ROOT set to ${iLLD_ROOT} — iLLD headers included (V1.21.0 layout)")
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
    )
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
    # iLLD V1.21.0 driver sources — minimum set called by our adapters.
    # Kept as an explicit list (not GLOB) so we can audit exactly which iLLD
    # translation units enter the ASIL-B build. Safety-qualification scope
    # expands this list per ADR-001 (iLLD is adapter-wrapped, not
    # directly qualified — each .c added here needs a supplier assessment).
    if(DEFINED iLLD_ROOT AND NOT iLLD_ROOT STREQUAL "")
        list(APPEND MCAL_SOURCES
            ${iLLD_ROOT}/src/BaseSw/iLLD/TC3xx/Tricore/Can/Can/IfxCan_Can.c
            ${iLLD_ROOT}/src/BaseSw/iLLD/TC3xx/Tricore/Can/Std/IfxCan.c
            ${iLLD_ROOT}/src/BaseSw/iLLD/TC3xx/Tricore/Scu/Std/IfxScuCcu.c
            ${iLLD_ROOT}/src/BaseSw/iLLD/TC3xx/Tricore/Scu/Std/IfxScuWdt.c
            ${iLLD_ROOT}/src/BaseSw/iLLD/TC3xx/Tricore/Port/Std/IfxPort.c
            ${iLLD_ROOT}/src/BaseSw/iLLD/TC3xx/Tricore/Port/Io/IfxPort_Io.c
            ${iLLD_ROOT}/src/BaseSw/iLLD/TC3xx/Tricore/Src/Std/IfxSrc.c
            ${iLLD_ROOT}/src/BaseSw/iLLD/TC3xx/Tricore/Cpu/Std/IfxCpu.c
            ${iLLD_ROOT}/src/BaseSw/iLLD/TC3xx/Tricore/Cpu/Irq/IfxCpu_Irq.c
            ${iLLD_ROOT}/src/BaseSw/iLLD/TC3xx/Tricore/_PinMap/TC37xED/IfxCan_PinMap_TC37xED_LFBGA292.c
            ${iLLD_ROOT}/src/BaseSw/iLLD/TC3xx/Tricore/_PinMap/TC37xED/IfxPort_PinMap_TC37xED_LFBGA292.c
            # Integrator config tables (IfxCan_cfg_indexMap, IfxCpu_cfg_indexMap, …).
            # Port uses a device-specific variant; Can and Cpu share the generic file.
            ${iLLD_ROOT}/src/BaseSw/iLLD/TC3xx/Tricore/_Impl/IfxCan_cfg.c
            ${iLLD_ROOT}/src/BaseSw/iLLD/TC3xx/Tricore/_Impl/IfxCpu_cfg.c
            ${iLLD_ROOT}/src/BaseSw/iLLD/TC3xx/Tricore/_Impl/IfxPort_cfg_TC37xED.c
        )
    endif()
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
        elseif(CMAKE_C_COMPILER MATCHES "tricore-(elf-)?gcc(\\.exe)?$")
            # Matches both HighTec prefixes: `tricore-gcc` (Infineon-branded
            # v4.9.3.x-infineon-*) and `tricore-elf-gcc` (legacy community tier).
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

