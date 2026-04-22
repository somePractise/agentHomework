# AUTOSAR MCAL for TC3xx Family

## Overview

This directory contains AUTOSAR MCAL SWS-compliant driver implementations for the Infineon TC3xx microcontroller family (TC397, TC387, TC377, etc.).

## Modules

### Can Driver
- **Location**: `Can/`
- **Files**: `Can_iLLD_Adapter.h`, `Can_iLLD_Adapter.c`
- **Approach**: AUTOSAR R24-11 Can API mapped onto the Infineon iLLD M_CAN driver. The R24-11 types (`Can_ConfigType`, `Can_PduType`, …) live in `mcal/include/Can_Arch.h`; per-ECU configuration comes from `generated/Can/Can_Cfg.h`.
- **Features**:
  - CAN controller initialization
  - Frame transmission/reception (CAN 2.0 + CAN FD)
  - Controller mode management
  - Bus-off detection
  - Wake-up support
  - Interrupt handling

### Port Driver
- **Location**: `Port/`
- **Files**: `Port.h`, `Port.c`, `Port_Reg.h`, `Port_Cfg.h`
- **Features**:
  - Pin configuration
  - Pin mode selection (CAN, GPIO, ALT modes)
  - Pin direction control
  - Pull-up/pull-down configuration

### Mcu Driver
- **Location**: `Mcu/`
- **Files**: `Mcu_iLLD_Adapter.c`
- **Approach**: AUTOSAR R24-11 Mcu API mapped onto the Infineon iLLD SCU / CCU / backup-clock drivers. The R24-11 types (`Mcu_ConfigType`, `Mcu_ClockType`, …) live in `mcal/include/Mcu_Arch.h`; per-ECU configuration comes from `generated/Mcu/Mcu_Cfg.h`.
- **Features**:
  - Clock configuration (PLL + distribution)
  - Reset handling
  - Power mode management (Normal, Sleep, Stop)
  - Reset reason detection
  - PLL-lock Dem hook (`DEM_EVENT_MCU_PLL_NOT_LOCKED`)

## Hardware Abstraction

### Register Definitions

All register definitions are based on the TC3xx family register map:
- **CAN**: MultiCAN+ controller registers
- **Port**: Port I/O control registers
- **SCU**: System Control Unit registers

### Base Addresses

The iLLD-backed drivers (`Can_iLLD_Adapter.c`, `Mcu_iLLD_Adapter.c`) pick up TC377 base addresses directly from the iLLD SFR headers (`IfxCan_reg.h`, `IfxScu_reg.h`, …). Only the remaining host-test register shims (`Port_Reg.h`, `Adc_Reg.h`, `Pwm_Reg.h`) still carry explicit base-address constants, and those are rebound to host-side backing storage via `MCAL_HOST_TEST`.

## Integration

### With BSW Layer

The MCAL drivers are integrated with the BSW layer through standard AUTOSAR MCAL SWS interfaces:

```
BSW Layer (src/)
    │
    ├─> Can_Init()          [MCAL Can Driver]
    ├─> Can_SetControllerMode()
    ├─> Can_Write()
    │
    ├─> Port_Init()         [MCAL Port Driver]
    │
    └─> Mcu_Init()          [MCAL Mcu Driver]
```

### Callback Registration

MCAL drivers support callback registration for asynchronous events:

```c
Can_RegisterCallbacks(
    CanIf_RxIndication,           /* Receive callback */
    CanIf_TxConfirmation,          /* Transmit callback */
    CanIf_ControllerBusOff,        /* Bus-off callback */
    CanIf_ControllerModeIndication /* Mode indication callback */
);
```

## Configuration

### ARXML Configuration

MCAL configuration is part of the ECU configuration (EcuC.arxml):

```xml
<ECU-CONFIG>
  <ECU-MODULE-CONFIGURATION>
    <SHORT-NAME>Can</SHORT-NAME>
    <CAN-CONFIG>
      <CAN-CONTROLLER>
        <SHORT-NAME>CAN_Controller_0</SHORT-NAME>
        <CAN-CONTROLLER-ID>0</CAN-CONTROLLER-ID>
        <CAN-BAUDRATE>500000</CAN-BAUDRATE>
      </CAN-CONTROLLER>
    </CAN-CONFIG>
  </ECU-MODULE-CONFIGURATION>
</ECU-CONFIG>
```

### Generated Configuration

Configuration generator produces:
- `Can_Cfg.h` - CAN driver configuration
- `Port_Cfg.h` - Port driver configuration
- `Mcu_Cfg.h` - MCU driver configuration

## Implementation Notes

### TC3xx Specifics

1. **CAN Controller**: MultiCAN+ with multiple nodes and message objects
2. **Port I/O**: Flexible pin multiplexing with multiple ALT functions
3. **Clock System**: Complex clock tree with PLL, backup clock, etc.

### Profile Constraints (Demo)

- Single RX/TX message object per controller
- Hardware filters not modeled
- Pad driver/pull configuration not modeled
- Power modes use SCU PMCSR bits only

## Testing

### Unit Tests

MCAL drivers should be tested independently:
- Controller initialization
- Mode transitions
- Frame transmission/reception
- Error handling (bus-off, etc.)

### Hardware Tests

- CAN loopback test
- Pin configuration verification
- Clock frequency measurement
- Reset reason detection

## References

- **AUTOSAR MCAL SWS**: AUTOSAR Microcontroller Abstraction Layer Software Specification
- **TC3xx User Manual**: Infineon TC3xx Family User Manual
- **TC397 Datasheet**: Infineon TC397 Microcontroller Datasheet

## License

[Specify license]


