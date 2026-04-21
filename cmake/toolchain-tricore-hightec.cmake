# cmake/toolchain-tricore-hightec.cmake
#
# HighTec GCC for TriCore — community (free) tier
# Target device: Infineon TC377 (AURIX TC3xx family, core TC1.6.2)
# Toolchain: HighTec Free Entry Toolchain, tested with v4.9.3.x-tricore and later.
#   Earlier versions (v4.6.x) may not recognise -mcpu=tc37xx — use v4.9.x or newer.
#
# Decision: ADR-002 — HighTec GCC chosen for community edition (open-core).
# Safety note: free-tier builds carry NO ISO 26262 credit.
#   For qualified builds, use cmake/toolchain-tricore-hightec-safety.cmake (Phase 3, ADR-002).
#
# Download free tier: https://free-entry-toolchain.hightec-rt.com/
# See docs/TOOLCHAIN_SETUP.md for installation instructions.
#
# Usage:
#   cmake -B build_tc377 \
#         -DCMAKE_TOOLCHAIN_FILE=cmake/toolchain-tricore-hightec.cmake \
#         -DDISABLE_TARGET_MCAL=OFF \
#         -DiLLD_ROOT=/path/to/iLLD_TC3xx
#
# Override toolchain prefix if not on PATH:
#   -DTRICORE_TOOLCHAIN_PREFIX=/opt/hightec/tricore-elf/bin/tricore-elf-

cmake_minimum_required(VERSION 3.15)

set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR tricore)

# --- Toolchain prefix ----------------------------------------------------------
# Default: tricore-elf-gcc assumed to be on PATH after HighTec installation.
# Override: -DTRICORE_TOOLCHAIN_PREFIX=<absolute-path>/bin/tricore-elf-
if(NOT DEFINED TRICORE_TOOLCHAIN_PREFIX)
    set(TRICORE_TOOLCHAIN_PREFIX "tricore-elf-")
endif()

# Verify the compiler is findable before CMake silently falls back to the host compiler.
find_program(_TRICORE_GCC "${TRICORE_TOOLCHAIN_PREFIX}gcc")
if(NOT _TRICORE_GCC)
    message(FATAL_ERROR
        "HighTec TriCore GCC not found: '${TRICORE_TOOLCHAIN_PREFIX}gcc'\n"
        "Install the free entry toolchain from https://free-entry-toolchain.hightec-rt.com/\n"
        "and add <install>/bin to PATH, or set -DTRICORE_TOOLCHAIN_PREFIX=<absolute-path>/bin/tricore-elf-")
endif()

set(CMAKE_C_COMPILER   "${TRICORE_TOOLCHAIN_PREFIX}gcc${CMAKE_EXECUTABLE_SUFFIX}" CACHE PATH "")
set(CMAKE_CXX_COMPILER "${TRICORE_TOOLCHAIN_PREFIX}g++${CMAKE_EXECUTABLE_SUFFIX}" CACHE PATH "")
set(CMAKE_ASM_COMPILER "${TRICORE_TOOLCHAIN_PREFIX}gcc${CMAKE_EXECUTABLE_SUFFIX}" CACHE PATH "")
set(CMAKE_AR           "${TRICORE_TOOLCHAIN_PREFIX}ar${CMAKE_EXECUTABLE_SUFFIX}"  CACHE PATH "")
set(CMAKE_OBJCOPY      "${TRICORE_TOOLCHAIN_PREFIX}objcopy${CMAKE_EXECUTABLE_SUFFIX}" CACHE PATH "")
set(CMAKE_OBJDUMP      "${TRICORE_TOOLCHAIN_PREFIX}objdump${CMAKE_EXECUTABLE_SUFFIX}" CACHE PATH "")
set(CMAKE_SIZE         "${TRICORE_TOOLCHAIN_PREFIX}size${CMAKE_EXECUTABLE_SUFFIX}"    CACHE PATH "")

# Avoid CMake's compiler checks trying to link a test executable for the host.
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

# --- Target device -------------------------------------------------------------
# TC377 is part of the AURIX TC3xx family, TriCore core TC1.6.2.
# HighTec GCC uses -mcpu=tc37xx for TC377.
set(TRICORE_CPU "tc37xx" CACHE STRING "TriCore CPU variant (tc37xx for TC377)")

# --- Compiler flags -----------------------------------------------------------
# -mcpu=tc37xx        : selects TC377 instruction set and hardware features
# -mhard-float        : use hardware FPU (TC3xx has single-precision FPU on all cores).
#                       Community users without FPU hardware should not need -msoft-float;
#                       TC377 always has a hardware FPU. If linking against a soft-float
#                       newlib, add -msoft-float and remove -mhard-float.
# -ffunction-sections : place each function in its own section (enables --gc-sections)
# -fdata-sections     : place each variable in its own section
# -fno-common         : no common symbols; required for embedded (prevents silent BSS issues)
set(_TC_FLAGS "-mcpu=${TRICORE_CPU} -mhard-float -ffunction-sections -fdata-sections -fno-common")

set(CMAKE_C_FLAGS_INIT   "${_TC_FLAGS}"                                      CACHE STRING "")
set(CMAKE_ASM_FLAGS_INIT "${_TC_FLAGS} -x assembler-with-cpp"               CACHE STRING "")
set(CMAKE_CXX_FLAGS_INIT "${_TC_FLAGS} -fno-exceptions -fno-rtti -fno-use-cxa-atexit" CACHE STRING "")

# -Wpedantic is intentionally omitted: TriCore GCC uses GNU C extensions
# (interrupt attributes, __builtin_tricore_*, etc.) that fail pedantic checks.

# --- Linker flags -------------------------------------------------------------
# --gc-sections : discard unused sections (requires -ffunction/data-sections above)
# -nostartfiles : startup code is provided by target/tc377/startup/hightec/
# -T            : linker script — set via TRICORE_LINKER_SCRIPT (see below)
set(CMAKE_EXE_LINKER_FLAGS_INIT "-Wl,--gc-sections -nostartfiles" CACHE STRING "")

# --- Linker script ------------------------------------------------------------
# Priority:
#   1. User supplies -DTRICORE_LINKER_SCRIPT=<path>  (absolute or relative to source root)
#   2. Project-provided default: target/tc377/tc377.ld
#   3. HighTec toolchain default (not recommended — memory map will be generic)
#
# tc377.ld must define the TC377 memory map (flash PMU0/PMU1, DSPR, PSPR, PFlash,
# DFlash) and the section placement. A template is provided at target/tc377/tc377.ld.
if(NOT DEFINED TRICORE_LINKER_SCRIPT)
    set(TRICORE_LINKER_SCRIPT "${CMAKE_SOURCE_DIR}/target/tc377/tc377.ld")
endif()

# Append linker script to EXE linker flags at configure time.
# -Wl,-T, form is required: bare -T<path> fails when the path contains spaces.
set(CMAKE_EXE_LINKER_FLAGS_INIT
    "${CMAKE_EXE_LINKER_FLAGS_INIT} -Wl,-T,${TRICORE_LINKER_SCRIPT}")

# --- Search path configuration ------------------------------------------------
# Programs (cmake, ninja, etc.) are host tools — never look in sysroot for them.
set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_PACKAGE ONLY)
