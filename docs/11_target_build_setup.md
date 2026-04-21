# Target Build and Flash Setup (TC377)

This project currently builds on the host for tests. To run on the TC377 board, you must provide a TriCore toolchain, startup code, and a linker script.

## 1) Toolchain
Choose one:
- HighTec TriCore GCC
- Tasking VX-toolset for TriCore

Set environment variables (example):
- HIGHTEC_GCC_ROOT or TRICORE_GCC_ROOT: path to HighTec GCC bin directory
- TASKING_ROOT: path to Tasking bin directory

## 2) CMake Toolchain File
Use the toolchain file that matches your compiler:

```powershell
# HighTec GCC
cmake -S . -B build_tc377_hightec -DCMAKE_TOOLCHAIN_FILE=tools/toolchain-tc3xx-hightec.cmake

# Tasking
cmake -S . -B build_tc377_tasking -DCMAKE_TOOLCHAIN_FILE=tools/toolchain-tc3xx-tasking.cmake

cmake --build build_tc377_hightec
# or
cmake --build build_tc377_tasking
```

## 3) Startup and Linker
- Provide a TC377 linker script with correct memory layout
- Provide startup code that initializes stack, C runtime, and vector tables
- Integrate OS tick interrupt source (STM recommended)

## 4) Flash/Debug
Use a supported debugger:
- UDE (Infineon)
- Lauterbach Trace32
- Any DAP/JTAG compatible tool

## 5) Board Wiring
Confirm CAN transceiver power and routing per the TriBoard manual:
- CAN0 default: P20.7/P20.8
- CAN1 default: P23.0/P23.1

## 6) Validation
- Verify CAN-FD timings on analyzer
- Verify ADC channels and PWM output on pins

This document is a template; update with your actual toolchain paths and flashing steps.
