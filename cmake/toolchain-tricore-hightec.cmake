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
# The HighTec distribution has shipped under two different binary naming
# conventions over time:
#   - Older community builds (legacy tier)    : tricore-elf-gcc, tricore-elf-ld, ...
#   - Infineon-branded free-entry v4.9.3.x-infineon-*: tricore-gcc, tricore-ld, ...
# Default behaviour: try `tricore-` first (current Infineon-branded install),
# fall back to `tricore-elf-` (legacy). Integrators on non-standard installs
# can still force the prefix with -DTRICORE_TOOLCHAIN_PREFIX=<absolute>/bin/<prefix>.
if(NOT DEFINED TRICORE_TOOLCHAIN_PREFIX)
    find_program(_TRICORE_GCC_NEW NAMES "tricore-gcc" "tricore-gcc.exe")
    if(_TRICORE_GCC_NEW)
        set(TRICORE_TOOLCHAIN_PREFIX "tricore-")
    else()
        find_program(_TRICORE_GCC_LEGACY NAMES "tricore-elf-gcc" "tricore-elf-gcc.exe")
        if(_TRICORE_GCC_LEGACY)
            set(TRICORE_TOOLCHAIN_PREFIX "tricore-elf-")
        else()
            set(TRICORE_TOOLCHAIN_PREFIX "tricore-")  # for the error message below
        endif()
    endif()
    message(STATUS "HighTec prefix auto-detected: ${TRICORE_TOOLCHAIN_PREFIX}")
endif()

# Verify the compiler is findable before CMake silently falls back to the host compiler.
find_program(_TRICORE_GCC "${TRICORE_TOOLCHAIN_PREFIX}gcc")
if(NOT _TRICORE_GCC)
    message(FATAL_ERROR
        "HighTec TriCore GCC not found: '${TRICORE_TOOLCHAIN_PREFIX}gcc'\n"
        "Install the free entry toolchain from https://free-entry-toolchain.hightec-rt.com/\n"
        "and add <install>/bin to PATH, or set -DTRICORE_TOOLCHAIN_PREFIX=<absolute-path>/bin/<prefix>\n"
        "Known prefixes: 'tricore-' (Infineon-branded v4.9.3.x-infineon-*) "
        "or 'tricore-elf-' (legacy community tier).")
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
# -mcpu=tc37xx        : selects TC377 instruction set and hardware features,
#                       including implicit FPU availability. HighTec tricore-gcc
#                       4.9.4 (Infineon-branded v4.9.3.0) does NOT expose
#                       `-mhard-float` / `-msoft-float`: the FPU ABI is driven
#                       entirely by -mcpu=. Adding `-mhard-float` here fails
#                       with "unrecognized command line option".
# -ffunction-sections : place each function in its own section (enables --gc-sections)
# -fdata-sections     : place each variable in its own section
# -fno-common         : no common symbols; required for embedded (prevents silent BSS issues)
set(_TC_FLAGS "-mcpu=${TRICORE_CPU} -ffunction-sections -fdata-sections -fno-common")

set(CMAKE_C_FLAGS_INIT   "${_TC_FLAGS}"                                      CACHE STRING "")
set(CMAKE_ASM_FLAGS_INIT "${_TC_FLAGS} -x assembler-with-cpp"               CACHE STRING "")
set(CMAKE_CXX_FLAGS_INIT "${_TC_FLAGS} -fno-exceptions -fno-rtti -fno-use-cxa-atexit" CACHE STRING "")

# -Wpedantic is intentionally omitted: TriCore GCC uses GNU C extensions
# (interrupt attributes, __builtin_tricore_*, etc.) that fail pedantic checks.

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

# --- Linker flags -------------------------------------------------------------
# --gc-sections : discard unused sections (requires -ffunction/data-sections above)
# -nostartfiles : startup code is provided by target/tc377/startup/hightec/
# -T            : our TC377 linker script, double-quoted so a space in the repo
#                 path ("D:/Autosar VSCODe/...") doesn't split into two args
#                 at the Makefile shell layer.
#
# Built in one `set(CACHE)` call: a second `set(CMAKE_EXE_LINKER_FLAGS_INIT ...)`
# appending `-Wl,-T,"..."` on top of the cache is not idempotent — CMake re-reads
# the toolchain file during its internal try_compile passes and the `-T` would
# be appended twice, producing "redeclaration of memory region" warnings and
# merging both copies of the script in the final link.
set(CMAKE_EXE_LINKER_FLAGS_INIT
    "-Wl,--gc-sections -nostartfiles -Wl,-T,\"${TRICORE_LINKER_SCRIPT}\""
    CACHE STRING "")

# --- Search path configuration ------------------------------------------------
# Programs (cmake, ninja, etc.) are host tools — never look in sysroot for them.
set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_PACKAGE ONLY)
