# TriCore TC3xx toolchain file (HighTec GCC)
# Set HIGHTEC_GCC_ROOT or TRICORE_GCC_ROOT to the compiler bin directory before using this.

set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR tricore)

if(DEFINED ENV{HIGHTEC_GCC_ROOT})
    file(TO_CMAKE_PATH "$ENV{HIGHTEC_GCC_ROOT}" TRICORE_GCC_ROOT)
elseif(DEFINED ENV{TRICORE_GCC_ROOT})
    file(TO_CMAKE_PATH "$ENV{TRICORE_GCC_ROOT}" TRICORE_GCC_ROOT)
else()
    message(FATAL_ERROR "HIGHTEC_GCC_ROOT or TRICORE_GCC_ROOT is not set. Provide your HighTec GCC bin path.")
endif()

set(CMAKE_C_COMPILER "${TRICORE_GCC_ROOT}/tricore-gcc")
set(CMAKE_CXX_COMPILER "${TRICORE_GCC_ROOT}/tricore-g++")
set(CMAKE_ASM_COMPILER "${TRICORE_GCC_ROOT}/tricore-gcc")

# Example flags (update per your toolchain and device)
set(CMAKE_C_FLAGS_INIT "-O2")
set(CMAKE_CXX_FLAGS_INIT "-O2")

# Linker script (HighTec GCC)
set(TC3XX_LINKER_SCRIPT "${CMAKE_SOURCE_DIR}/target/tc377/linker/hightec/tc377.ld")
set(CMAKE_EXE_LINKER_FLAGS_INIT "-nostartfiles -Wl,-T,${TC3XX_LINKER_SCRIPT}")
