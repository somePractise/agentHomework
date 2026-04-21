cmake_minimum_required(VERSION 3.15)
project(AUTOSAR_CP_R24_11_SLIM C CXX)

# Set C standard
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Compiler flags
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wall -Wextra -Wpedantic")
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
    ${CMAKE_SOURCE_DIR}/mcal/TC3xx/Can
    ${CMAKE_SOURCE_DIR}/mcal/TC3xx/Port
    ${CMAKE_SOURCE_DIR}/mcal/TC3xx/Mcu
    ${CMAKE_SOURCE_DIR}/mcal/TC3xx/Dio
    ${CMAKE_SOURCE_DIR}/mcal/TC3xx/Adc
    ${CMAKE_SOURCE_DIR}/mcal/TC3xx/Pwm
    ${CMAKE_SOURCE_DIR}/mcal/TC3xx/Dma
)

# Source files
file(GLOB_RECURSE BSW_SOURCES
    "src/*.c"
)

# Host builds (DISABLE_TARGET_MCAL=ON) are intended for unit testing and CI.
# Exclude application sources which may rely on target-specific MCAL/DIO symbols.
if(DISABLE_TARGET_MCAL)
    list(FILTER BSW_SOURCES EXCLUDE REGEX ".*/src/App/.*\\.c$")
endif()

file(GLOB_RECURSE GENERATED_SOURCES
    "generated/*/*.c"
)

list(FILTER BSW_SOURCES EXCLUDE REGEX ".*/[^/]*_Cfg\\.c$")

# MCAL source files
if(NOT DISABLE_TARGET_MCAL)
    file(GLOB_RECURSE MCAL_SOURCES
        "mcal/TC3xx/*.c"
        "mcal/TC3xx/Can/*.c"
        "mcal/TC3xx/Port/*.c"
        "mcal/TC3xx/Mcu/*.c"
        "mcal/TC3xx/Dio/*.c"
        "mcal/TC3xx/Adc/*.c"
        "mcal/TC3xx/Pwm/*.c"
        "mcal/TC3xx/Dma/*.c"
    )
    list(FILTER MCAL_SOURCES EXCLUDE REGEX ".*/[^/]*_Cfg\\.c$")
else()
    file(GLOB_RECURSE MCAL_SOURCES
        "mcal/host_mock/*.c"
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
        elseif(CMAKE_C_COMPILER MATCHES "tricore-gcc(\\.exe)?$")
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

