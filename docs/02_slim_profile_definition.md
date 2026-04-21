# Slim Profile Definition - AUTOSAR CP R24-11 MVP

## Profile Overview

**Profile Name**: `AUTOSAR_CP_R24-11_SLIM_CAN_POWERTRAIN`  
**Target**: Minimal viable stack for CAN communication with wake/shutdown on TC397  
**Compliance**: AUTOSAR Classic Platform R24-11 SWS

---

## Included Modules (MVP Scope)

### System Services Layer

1. **EcuM (ECU State Manager)**
   - **Version**: SWS R24-11
   - **Features**: 
     - Fixed configuration (no post-build)
     - Startup sequence (I, II, III)
     - Shutdown sequence (I, II)
     - Sleep/Wake-up handling
     - **Excluded**: Post-build configuration, multi-core support

2. **BswM (Basic Software Mode Manager)**
   - **Version**: SWS R24-11
   - **Features**:
     - Rule-based mode arbitration
     - Action lists for mode transitions
     - **Excluded**: Complex mode graphs, post-build configuration

3. **Det (Development Error Tracer)**
   - **Version**: SWS R24-11
   - **Features**:
     - Error reporting API
     - Runtime error logging
     - **Excluded**: Production error handling (Dlt), complex filtering

### Communication Services Layer

4. **Com (Communication)**
   - **Version**: SWS R24-11
   - **Features**:
     - Signal-based API (Com_SendSignal, Com_ReceiveSignal)
     - Static PDU routing
     - **Excluded**: 
       - Gateway functionality
       - Dynamic PDU routing
       - IPDU multiplexing
       - Com timeout monitoring (simplified)

5. **PduR (PDU Router)**
   - **Version**: SWS R24-11
   - **Features**:
     - Static PDU routing (Com ↔ CanIf)
     - PDU buffer management
     - **Excluded**:
       - Gateway routing
       - Dynamic routing
       - Multiple upper layers (only Com)

6. **CanSM (CAN State Manager)**
   - **Version**: SWS R24-11
   - **Features**:
     - CAN controller state management (UNINIT → STARTED)
     - Bus-off recovery
     - **Excluded**:
       - TTCAN support
       - Partial networking
       - Complex bus-off strategies

7. **CanIf (CAN Interface)**
   - **Version**: SWS R24-11
   - **Features**:
     - CAN controller abstraction
     - PDU transmission/reception
     - Controller mode management
     - **Excluded**:
       - Multiple CAN controllers (single controller MVP)
       - Hardware filters (software filtering only)
       - Wake-up support (handled at MCAL level)

### Hardware Abstraction Layer

8. **Can (CAN Driver)**
   - **Version**: AUTOSAR MCAL SWS (via MCAL implementation)
   - **Features**:
     - CAN controller initialization
     - Frame transmission/reception
     - Controller mode control
     - **Excluded**: 
       - Wake-up (handled separately)
       - Hardware filters (software only)

9. **Port (Port Driver)**
   - **Version**: AUTOSAR MCAL SWS (via MCAL implementation)
   - **Features**: CAN TX/RX pin configuration

10. **Mcu (Microcontroller Driver)**
    - **Version**: AUTOSAR MCAL SWS (via MCAL implementation)
    - **Features**: Clock configuration, reset handling

---

## Excluded Modules & Features

### Explicitly Excluded (Not in MVP)

1. **Communication Stack**
   - LIN stack (LinIf, LinSM, Lin)
   - Ethernet stack (EthIf, EthSM, SoAd, DoIP)
   - FlexRay stack
   - CAN FD (standard CAN only)

2. **System Services**
   - Dcm (Diagnostic Communication Manager)
   - Dem (Diagnostic Event Manager)
   - FiM (Function Inhibition Manager)
   - NvM (Non-Volatile Memory Manager)
   - WdgM (Watchdog Manager)
   - Dlt (Diagnostic Log and Trace)

3. **Memory Services**
   - Fee (Flash EEPROM Emulation)
   - Ea (EEPROM Abstraction)
   - NvM (Non-Volatile Memory Manager)

4. **I/O Services**
   - IoHwAb (I/O Hardware Abstraction)
   - Adc (Analog-to-Digital Converter)

5. **Complex Features**
   - Multi-core support
   - Post-build configuration
   - Dynamic configuration
   - Gateway functionality
   - Partial networking
   - Secure communication

---

## Module Configuration Scope

### Fixed Configuration (Compile-Time Only)

- All modules use fixed configuration (no post-build)
- Configuration via ARXML → C header generation
- No runtime reconfiguration

### Static Routing

- PDU routing tables are static
- Signal-to-PDU mapping is static
- No dynamic gateway routing

---

## Memory Footprint Estimate

| Module | RAM (bytes) | ROM (bytes) | Notes |
|--------|-------------|-------------|-------|
| EcuM | ~2K | ~8K | Minimal state machine |
| BswM | ~1K | ~4K | Simple rule engine |
| Det | ~512 | ~2K | Error logging buffer |
| Com | ~4K | ~12K | Signal buffers |
| PduR | ~2K | ~6K | PDU routing tables |
| CanSM | ~512 | ~3K | State machine |
| CanIf | ~2K | ~8K | PDU buffers |
| Can (MCAL) | ~1K | ~4K | Controller buffers |
| **Total** | **~13K** | **~47K** | Conservative estimate |

---

## Compliance Statement

This slim profile is **SWS-compliant** but **feature-limited**:
- All included modules follow AUTOSAR SWS R24-11 interfaces
- Excluded features are explicitly documented
- No non-standard APIs or workarounds
- Configuration follows AUTOSAR ARXML schema

---

## Profile Validation

To validate this profile:
1. Verify all required SWS interfaces are implemented
2. Check ARXML configuration against AUTOSAR schema
3. Validate against AUTOSAR conformance test suite (if available)
4. Code review against SWS requirements

