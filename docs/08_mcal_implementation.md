# MCAL Implementation - TC3xx Family

## Overview

A complete AUTOSAR MCAL SWS-compliant implementation for the Infineon TC3xx microcontroller family is provided in the `mcal/TC3xx/` directory.

## Implementation Status

### ✅ Completed Modules

1. **Can Driver** (`mcal/TC3xx/Can/`)
   - Controller initialization
   - Frame transmission/reception
   - Controller mode management
   - Bus-off detection
   - Wake-up support
   - Interrupt handling
   - Register definitions for TC3xx MultiCAN+

2. **Port Driver** (`mcal/TC3xx/Port/`)
   - Pin configuration
   - Pin mode selection (CAN, GPIO, ALT modes)
   - Pin direction control
   - Register definitions for TC3xx Port I/O

3. **Mcu Driver** (`mcal/TC3xx/Mcu/`)
   - Clock configuration
   - Reset handling
   - Power mode management
   - Reset reason detection
   - Register definitions for TC3xx SCU

## Architecture

### Directory Structure

```
mcal/TC3xx/
├── Can/
│   ├── Can_iLLD_Adapter.h  # AUTOSAR R24-11 → iLLD M_CAN binding
│   └── Can_iLLD_Adapter.c
├── Port/
│   ├── Port.h              # Public API
│   ├── Port.c              # Implementation
│   └── Port_Reg.h          # Host-test register shim
├── Adc/
│   ├── Adc.c
│   └── Adc_Reg.h           # Host-test register shim
├── Pwm/
│   ├── Pwm.c
│   └── Pwm_Reg.h           # Host-test register shim
├── Dio/
│   ├── Dio.c
│   └── Dio.h
└── Mcu/
    └── Mcu_iLLD_Adapter.c  # AUTOSAR R24-11 → iLLD SCU/CCU binding

Generated per-ECU configuration (Can_Cfg.h, Mcu_Cfg.h, …) is
emitted into `generated/<Module>/` by `tools/generate_config.py`.
Canonical R24-11 type definitions live in `mcal/include/*_Arch.h`.
```

## Integration with BSW Layer

The MCAL drivers are integrated with the BSW layer through standard AUTOSAR MCAL SWS interfaces:

### Can Driver Integration

```c
// In CanIf_Init() or similar
Can_RegisterCallbacks(
    CanIf_RxIndication,              // Receive callback
    CanIf_TxConfirmation,            // Transmit callback
    CanIf_ControllerBusOff,          // Bus-off callback
    CanIf_ControllerModeIndication   // Mode indication callback
);
```

### Port Driver Integration

```c
// In EcuM_StartupOne()
Port_Init(&Port_Config);
```

### Mcu Driver Integration

```c
// In EcuM_StartupOne()
Mcu_Init(&Mcu_Config);
```

## Hardware Abstraction

### Register Definitions

All register definitions are based on the TC3xx family register map:

- **CAN**: MultiCAN+ controller (nodes, message objects)
- **Port**: Port I/O control registers (IOCR, OMR, IN)
- **SCU**: System Control Unit (RSTSTAT, SWRSTCON, OSCCON, PLLCON, PMCSR)

### Base Addresses

Can/Mcu base addresses come from the iLLD SFR headers at build time, not from repo-local constants. The remaining host-test register shims carry base addresses only to be rebound onto host-side backing storage in `MCAL_HOST_TEST` mode:
- `Port_Reg.h`: `PORT0_BASE_ADDRESS`, `PORT_PORT_SIZE`
- `Adc_Reg.h`: `VADC_BASE_ADDRESS`
- `Pwm_Reg.h`: `GTM_BASE_ADDRESS`

## Configuration

### Example Configuration

```c
// Can Controller Configuration
const Can_ControllerConfigType Can_ControllerConfig[1] = {
    {
        .ControllerId = 0u,
        .BaudRate = 500000u,      // 500 kbps
        .SamplePoint = 875u,      // 87.5%
        .SyncJumpWidth = 1u,
        .PropSeg = 2u,
        .PhaseSeg1 = 3u,
        .PhaseSeg2 = 2u,
        .Prescaler = 1u,
        .CanFdEnabled = 1u,
        .CanFdBitRateSwitch = 1u,
        .DataBaudRate = 2000000u, // 2 Mbps
        .DataSamplePoint = 800u,  // 80.0%
        .DataSyncJumpWidth = 1u,
        .DataPropSeg = 1u,
        .DataPhaseSeg1 = 4u,
        .DataPhaseSeg2 = 3u,
        .DataPrescaler = 0u
    }
};

const Can_ConfigType Can_Config = {
    .ControllerConfig = Can_ControllerConfig,
    .ControllerConfigSize = 1u
};
```

## Features

### Can Driver Features

- ✅ MultiCAN+ controller support
- ✅ Standard and extended CAN IDs
- ✅ Bit timing configuration
- ✅ Message object handling
- ✅ Interrupt-driven operation
- ✅ Bus-off detection
- ✅ Wake-up support
- ⚠️ Simplified message object handling (single TX/RX per controller)
- ⚠️ Basic bit timing calculation (may need refinement)

- CAN FD DLC/length mapping (0-64)
- CAN FD data phase timing support

### Port Driver Features

- ✅ Pin mode configuration
- ✅ Pin direction control
- ✅ Initial level setting
- ⚠️ Pull-up/pull-down configuration (not modeled in this build)

### Mcu Driver Features

- ✅ Clock configuration
- ✅ Reset reason detection
- ✅ Software reset
- ⚠️ Power mode implementation (Sleep/Stop modes need hardware-specific code)

## Profile Constraints (Demo)

### Can Driver

- Single RX/TX message object per controller (demo profile)
- Hardware filters not modeled (accept-all RX)
- Error frame handling not modeled

### Port Driver

- Pad driver and pull configuration not modeled
- Pin interrupt support not modeled
- Pin level read/write functions via Dio only

### Mcu Driver

- Clock tree/PLL fine tuning not modeled beyond config values
- Power modes use SCU PMCSR bits only

## Testing

### Unit Tests

MCAL drivers should be tested independently:
- Controller initialization
- Mode transitions
- Frame transmission/reception
- Error handling (bus-off, etc.)
- Pin configuration
- Clock configuration

### Hardware Tests

- CAN loopback test
- Pin configuration verification
- Clock frequency measurement
- Reset reason detection
- Wake-up detection

## Build Integration

The MCAL is integrated into the build system via CMakeLists.txt:

```cmake
# MCAL source files
file(GLOB_RECURSE MCAL_SOURCES
    "mcal/TC3xx/*.c"
)

# Combine all sources
set(SOURCES ${BSW_SOURCES} ${MCAL_SOURCES})
```

## References

- **AUTOSAR MCAL SWS**: AUTOSAR Microcontroller Abstraction Layer Software Specification
- **TC3xx User Manual**: Infineon TC3xx Family User Manual
- **TC397 Datasheet**: Infineon TC397 Microcontroller Datasheet
- **MultiCAN+ Manual**: Infineon MultiCAN+ User Manual

## Notes

- Register definitions are based on TC397. For other TC3xx variants, verify register addresses.
- Some features are simplified for MVP (e.g., single message object per controller).
- Power mode implementation requires hardware-specific code that may vary by board design.


