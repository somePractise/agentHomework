# AUTOSAR Classic Platform R24-11 - Slim Profile MVP 

## Overview

This project implements a slim AUTOSAR Classic Platform stack for the
HITEX KIT_A2G_TC377_5V_TRB_S (Infineon TC377). The focus is a demo
profile with CAN communication, wake/sleep, and basic I/O use cases.

Target: AUTOSAR CP R24-11
MCU: Infineon TC377
MCAL: In-house AUTOSAR MCAL (TC3xx)
Toolchain: GCC + CMake (HighTec/Tasking supported)

## Project Structure

```
.
|-- docs/                      # Documentation
|   |-- 01_feasibility_assessment.md
|   |-- 02_slim_profile_definition.md
|   |-- 03_module_responsibilities_interfaces.md
|   |-- 04_configuration_model.md
|   |-- 05_implementation_plan.md
|   |-- 06_test_plan.md
|-- config/                    # ARXML inputs (minimal subset)
|   |-- modules/
|-- generated/                 # Generated configuration files
|-- mcal/                      # MCAL implementation
|   |-- TC3xx/
|-- src/                       # BSW and demo sources
|-- target/                    # Startup, linker, board support
|-- tests/                     # Unit/integration tests
|-- tools/                     # Generators and scripts
|-- CMakeLists.txt
|-- README.md
```

## Quick Start

### Generate Configuration

```
python tools/validate_config.py --input-dir config/modules
python tools/generate_config.py --input-dir config/modules --output generated
```

### Build — host (CI, unit tests)

```bash
cmake -B build -DDISABLE_TARGET_MCAL=ON
cmake --build build
ctest --test-dir build --output-on-failure
```

### Build — TC377 target (HighTec GCC)

Requires: HighTec free entry toolchain on PATH + iLLD TC3xx extracted.
See [docs/TOOLCHAIN_SETUP.md](docs/TOOLCHAIN_SETUP.md) for installation.

```bash
cmake -B build_tc377 \
      -DCMAKE_TOOLCHAIN_FILE=cmake/toolchain-tricore-hightec.cmake \
      -DDISABLE_TARGET_MCAL=OFF \
      -DiLLD_ROOT=/path/to/iLLD_TC3xx
cmake --build build_tc377
```

Flash and hardware verification: [docs/TARGET_VERIFICATION_CHECKLIST.md](docs/TARGET_VERIFICATION_CHECKLIST.md)

## Included Modules (MVP)

System services:
- Det, EcuM, BswM, SchM (stubs), Dem (stubs), WdgIf/WdgM (stubs)
- OS/RTE (MVP multicore scheduler + RTE signal wrappers)

Communication:
- Com, PduR, CanSM, CanIf, ComM, Can (MCAL, CAN FD capable)
- Nm/CanNm (stubs), CanTp (stubs)

I/O and MCAL:
- Port/Dio, Adc, Pwm, Dma, Mcu

## MVP Scenarios

1) CAN signal transmission: App -> Com -> PduR -> CanIf -> Can
2) CAN signal reception: Can -> CanIf -> PduR -> Com -> App
3) Wake-up sequence: CAN wake-up -> EcuM -> RUN
4) Shutdown sequence: EcuM -> BswM -> CanSM -> Sleep
5) ADC/PWM/DMA/DIO demos on TC377 board

## Demo Application

The demo app targets the TriBoard TC377 and exercises:
- CAN send/receive (IDs 0x100/0x101)
- Wake/sleep via button (P33.11)
- ADC sampling (temp/voltage demo) and DMA copy
- PWM LED brightness control and DIO heartbeat

A generic communication matrix is provided in `tools/demo.dbc`.

## Configuration

Configuration is generator-driven from `config/modules/*.arxml`.
See `docs/04_configuration_model.md` for the ARXML subset and rules.

## Documentation

Key docs under `docs/`:
1) Feasibility assessment
2) Slim profile definition
3) Module responsibilities and interfaces
4) Configuration model
5) Implementation plan
6) Test plan
7) SWS compliance matrix and backlog
8) MCAL requirements
9) Multicore task mapping
10) ASPICE work products
11) Board bring-up checklist
12) Target build setup

## Not Supported (MVP)

- LIN, Ethernet, DoIP
- Full Dem, CanTp, Nm/CanNm, Crypto/Csm/SecOC stacks
- Full OS class, memory protection, timing protection

## License

[Specify license]
