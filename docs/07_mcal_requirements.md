# MCAL Requirements - AUTOSAR MCAL SWS Compliance

## Overview

This project requires **AUTOSAR MCAL SWS-compliant** driver implementations for the TC377 (TC3xx family) microcontroller. The MCAL drivers must follow the AUTOSAR MCAL Software Specification.

---

## Required MCAL Modules

### 1. Can Driver (AUTOSAR MCAL SWS)

**Required APIs**:
- `Can_Init(const Can_ConfigType* ConfigPtr)`
- `Can_SetControllerMode(uint8 Controller, Can_ControllerStateType Transition)`
- `Can_GetControllerState(uint8 Controller)`
- `Can_Write(Can_HwHandleType Hth, const Can_PduType* PduPtr)`

**Required Callbacks** (implemented by upper layer):
- `CanIf_RxIndication(Can_HwHandleType Hrh, const Can_HwType* Mailbox)`
- `CanIf_TxConfirmation(PduIdType CanTxPduId)`
- `CanIf_ControllerBusOff(uint8 ControllerId)`
- `CanIf_ControllerModeIndication(uint8 ControllerId, CanIf_ControllerModeType ControllerMode)`

**Configuration**:
- Controller configuration (baud rate, bit timing)
- Hardware object handles (HTH/HRH)
- Interrupt configuration

---

### 2. Port Driver (AUTOSAR MCAL SWS)

**Required APIs**:
- `Port_Init(const Port_ConfigType* ConfigPtr)`
- `Port_SetPinDirection(Port_PinType Pin, Port_PinDirectionType Direction)`
- `Port_SetPinDirection(Port_PinType Pin, Port_PinDirectionType Direction)`

**Configuration**:
- CAN TX/RX pin configuration
- Pin direction, mode, pull-up/down

---

### 3. Mcu Driver (AUTOSAR MCAL SWS)

**Required APIs**:
- `Mcu_Init(const Mcu_ConfigType* ConfigPtr)`
- `Mcu_SetMode(Mcu_ModeType McuMode)` (for sleep/wake-up)

### 4. Adc Driver (AUTOSAR MCAL SWS)

**Required APIs**:
- `Adc_Init(const Adc_ConfigType* ConfigPtr)`
- `Adc_StartGroupConversion(Adc_GroupType Group)`
- `Adc_ReadGroup(Adc_GroupType Group, Adc_ValueGroupType* DataBufferPtr)`
- `Adc_EnableGroupNotification(Adc_GroupType Group)`
- `Adc_DisableGroupNotification(Adc_GroupType Group)`

### 5. Pwm Driver (AUTOSAR MCAL SWS)

**Required APIs**:
- `Pwm_Init(const Pwm_ConfigType* ConfigPtr)`
- `Pwm_SetDutyCycle(Pwm_ChannelType Channel, Pwm_DutyCycleType DutyCycle)`
- `Pwm_GetOutputState(Pwm_ChannelType Channel)`

**Configuration**:
- Clock configuration
- Reset configuration
- Power mode configuration

---

## MCAL Integration

### Interface Compliance

The MCAL implementation must:
1. **Follow AUTOSAR MCAL SWS**: All APIs must match the AUTOSAR MCAL Software Specification
2. **Provide Standard Interfaces**: No vendor-specific APIs in the interface layer
3. **Support Callbacks**: Implement callback mechanism for asynchronous events
4. **Configuration-Driven**: All configuration via ARXML → generated headers

### Integration Points

```
BSW Layer (This Project)
    │
    ├─> Can_Init()          [MCAL Can Driver]
    ├─> Can_SetControllerMode()
    ├─> Can_Write()
    │
    ├─> Port_Init()        [MCAL Port Driver]
    │
    └─> Mcu_Init()         [MCAL Mcu Driver]
```

### Callback Registration

MCAL drivers must support callback registration for:
- Frame reception: `CanIf_RxIndication()`
- Transmission confirmation: `CanIf_TxConfirmation()`
- Bus-off events: `CanIf_ControllerBusOff()`
- Mode changes: `CanIf_ControllerModeIndication()`

---

## MCAL Configuration

### ARXML Configuration

MCAL configuration is part of the ECU configuration (`config/modules/*.arxml`):

```xml
<ECU-CONFIG>
  <ECU-MODULE-CONFIGURATION>
    <SHORT-NAME>Can</SHORT-NAME>
    <CAN-CONFIG>
      <!-- CAN controller configuration -->
    </CAN-CONFIG>
  </ECU-MODULE-CONFIGURATION>
  
  <ECU-MODULE-CONFIGURATION>
    <SHORT-NAME>Port</SHORT-NAME>
    <PORT-CONFIG>
      <!-- Port pin configuration -->
    </PORT-CONFIG>
  </ECU-MODULE-CONFIGURATION>
  
  <ECU-MODULE-CONFIGURATION>
    <SHORT-NAME>Mcu</SHORT-NAME>
    <MCU-CONFIG>
      <!-- MCU configuration -->
    </MCU-CONFIG>
  </ECU-MODULE-CONFIGURATION>
</ECU-CONFIG>
```

### Generated Configuration

MCAL configuration generator produces:
- `Can_Cfg.h` - CAN driver configuration
- `Port_Cfg.h` - Port driver configuration
- `Mcu_Cfg.h` - MCU driver configuration

---

## MCAL Implementation Options

### Option 1: Commercial MCAL

Use a commercial AUTOSAR MCAL implementation for TC377/TC3xx:
- **Requirements**: AUTOSAR MCAL SWS compliant
- **Advantages**: Fully tested, production-ready
- **Considerations**: License costs, vendor support

### Option 2: Open-Source MCAL

Use or adapt open-source AUTOSAR MCAL:
- **Requirements**: AUTOSAR MCAL SWS compliant
- **Advantages**: No license costs, customizable
- **Considerations**: May require adaptation for TC377/TC3xx

### Option 3: Custom MCAL

Develop custom MCAL implementation:
- **Requirements**: Must follow AUTOSAR MCAL SWS
- **Advantages**: Full control, optimized for specific needs
- **Considerations**: Development effort, testing required

---

## MCAL Testing

### Unit Tests

MCAL drivers should be tested independently:
- Controller initialization
- Mode transitions
- Frame transmission/reception
- Error handling (bus-off, etc.)

### Integration Tests

MCAL integration with BSW:
- Can → CanIf integration
- Port → Can integration
- Mcu → EcuM integration

---

## MCAL Documentation Requirements

The MCAL implementation must provide:
1. **API Documentation**: All APIs documented per AUTOSAR MCAL SWS
2. **Configuration Guide**: ARXML configuration examples
3. **Integration Guide**: Integration with BSW layer
4. **Hardware Abstraction**: Hardware-specific notes

---

## References

- **AUTOSAR MCAL SWS**: AUTOSAR Microcontroller Abstraction Layer Software Specification
- **TC397 Datasheet**: Infineon TC377 (TC3xx family) microcontroller Datasheet
- **AUTOSAR CP SWS**: AUTOSAR Classic Platform Software Specification R24-11

---

## Compliance Checklist

- [x] MCAL Can driver follows AUTOSAR MCAL SWS
- [x] MCAL Port driver follows AUTOSAR MCAL SWS
- [x] MCAL Mcu driver follows AUTOSAR MCAL SWS
- [x] All required APIs implemented
- [x] Callback mechanism implemented
- [x] Configuration via ARXML supported
- [x] Documentation available
- [x] Unit tests available (BSW-level stubs)
- [x] Integration tested with BSW layer (demo profile)

---

## Notes

- This project includes an in-house MCAL implementation under `mcal/TC3xx`
- The demo profile uses a simplified register model; see `docs/08_mcal_implementation.md`
- MCAL must be AUTOSAR MCAL SWS compliant for production use

