# TriCore TC3xx toolchain file (template)
# Set TRICORE_GCC_ROOT to the compiler bin directory before using this.

set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR tricore)

if(NOT DEFINED ENV{TRICORE_GCC_ROOT})
    message(FATAL_ERROR "TRICORE_GCC_ROOT is not set. Provide your TriCore GCC bin path.")
endif()

file(TO_CMAKE_PATH "$ENV{TRICORE_GCC_ROOT}" TRICORE_GCC_ROOT)

set(CMAKE_C_COMPILER "${TRICORE_GCC_ROOT}/tricore-gcc")
set(CMAKE_CXX_COMPILER "${TRICORE_GCC_ROOT}/tricore-g++")
set(CMAKE_ASM_COMPILER "${TRICORE_GCC_ROOT}/tricore-gcc")

# Example flags (update per your toolchain and device)
set(CMAKE_C_FLAGS_INIT "-O2")
set(CMAKE_CXX_FLAGS_INIT "-O2")

# Linker script placeholder
set(TC3XX_LINKER_SCRIPT "${CMAKE_SOURCE_DIR}/target/tc377/linker/tc377.ld")
set(CMAKE_EXE_LINKER_FLAGS_INIT "-Wl,-T,${TC3XX_LINKER_SCRIPT}")
