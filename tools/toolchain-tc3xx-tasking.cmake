# TriCore TC3xx toolchain file (Tasking VX-toolset)
# Set TASKING_ROOT to the compiler bin directory before using this.

set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR tricore)

if(NOT DEFINED ENV{TASKING_ROOT})
    message(FATAL_ERROR "TASKING_ROOT is not set. Provide your Tasking bin path.")
endif()

file(TO_CMAKE_PATH "$ENV{TASKING_ROOT}" TASKING_ROOT)

set(CMAKE_C_COMPILER "${TASKING_ROOT}/ctc")
set(CMAKE_CXX_COMPILER "${TASKING_ROOT}/ctc++")
set(CMAKE_ASM_COMPILER "${TASKING_ROOT}/ctc")

# Example flags (update per your toolchain and device)
set(CMAKE_C_FLAGS_INIT "-O2")
set(CMAKE_CXX_FLAGS_INIT "-O2")

# Tasking linker script (LSL)
set(TC3XX_LINKER_SCRIPT "${CMAKE_SOURCE_DIR}/target/tc377/linker/tasking/tc377.lsl")
# Pass LSL to ltc via the driver.
set(CMAKE_EXE_LINKER_FLAGS_INIT "-Wl,-d,${TC3XX_LINKER_SCRIPT}")
