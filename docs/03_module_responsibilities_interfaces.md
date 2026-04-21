# Module Responsibilities & Interfaces

## Module Interaction Overview

```
┌─────────┐
│   App   │
└────┬────┘
     │ Com_SendSignal / Com_ReceiveSignal
┌────▼────┐
│   Com   │
└────┬────┘
     │ PduR_Transmit / PduR_RxIndication
┌────▼────┐
│  PduR   │
└────┬────┘
     │ CanIf_Transmit / CanIf_RxIndication
┌────▼────┐
│  CanIf  │
└────┬────┘
     │ Can_Write / Can_Read
┌────▼────┐
│   Can   │ (MCAL)
└─────────┘

Mode Management:
┌─────┐     ┌─────┐
│EcuM │────▶│BswM │
└─────┘     └─────┘
     │           │
     ▼           ▼
  CanSM      CanIf
```

---

## 1. EcuM (ECU State Manager)

### Responsibilities

- ECU initialization sequence (I, II, III)
- Shutdown sequence (I, II)
- Sleep mode management
- Wake-up event handling
- Mode request coordination with BswM

### Key APIs

```c
// Initialization
void EcuM_Init(const EcuM_ConfigType* ConfigPtr);
void EcuM_StartupTwo(void);
void EcuM_StartupThree(void);

// Shutdown
Std_ReturnType EcuM_Shutdown(void);
void EcuM_GoDown(void);
void EcuM_GoPoll(void);
void EcuM_GoSleep(void);

// Wake-up
void EcuM_EnableWakeupSources(EcuM_WakeupSourceType wakeupSource);
void EcuM_DisableWakeupSources(EcuM_WakeupSourceType wakeupSource);
EcuM_WakeupStatusType EcuM_CheckWakeup(EcuM_WakeupSourceType wakeupSource);

// Mode requests
void EcuM_RequestRUN(void);
void EcuM_ReleaseRUN(void);
void EcuM_RequestPOST_RUN(void);
void EcuM_RequestSHUTDOWN(void);
```

### Init Order

1. **Startup I**: Hardware initialization (Mcu, Port, Can)
2. **Startup II**: BSW module initialization (BswM, Det, CanSM, CanIf, PduR, Com)
3. **Startup III**: Application initialization

### Mode Management

- **OFF**: ECU powered off
- **STARTUP**: Initialization phases
- **RUN**: Normal operation
- **POST_RUN**: Cleanup before shutdown
- **SHUTDOWN**: Shutdown sequence
- **SLEEP**: Low-power mode

### Error Handling

- Det_ReportError for initialization failures
- Fallback to safe state (SHUTDOWN) on critical errors

---

## 2. BswM (Basic Software Mode Manager)

### Responsibilities

- Rule-based mode arbitration
- Action list execution on mode transitions
- Coordination of mode requests from multiple modules

### Key APIs

```c
// Initialization
void BswM_Init(const BswM_ConfigType* ConfigPtr);

// Mode requests
void BswM_RequestMode(NetworkHandleType network, BswM_ModeType mode);
void BswM_CurrentState(NetworkHandleType network, BswM_StateType state);

// Action callbacks (called by BswM)
void BswM_Action_CanSM_RequestMode(NetworkHandleType network, BswM_ModeType mode);
```

### Init Order

- Initialized in EcuM Startup II (after Det, before CanSM)

### Mode Management

- Monitors mode requests from CanSM, EcuM
- Executes action lists based on rules
- Triggers CanSM mode transitions

### Error Handling

- Det_ReportError for rule evaluation failures
- Default action: maintain current mode

---

## 3. Det (Development Error Tracer)

### Responsibilities

- Error reporting and logging
- Runtime error tracking
- Development/debugging support

### Key APIs

```c
// Error reporting
Std_ReturnType Det_ReportError(
    uint16 ModuleId,
    uint8 InstanceId,
    uint8 ApiId,
    uint8 ErrorId
);

// Runtime
void Det_Init(void);
void Det_GetVersionInfo(Std_VersionInfoType* versioninfo);
```

### Init Order

- First module initialized (in EcuM Startup II)

### Error Handling

- Logs errors to internal buffer
- No error recovery (reporting only)

---

## 4. Com (Communication)

### Responsibilities

- Signal-based communication API
- Signal-to-PDU mapping
- Signal group handling
- Transmission scheduling

### Key APIs

```c
// Initialization
void Com_Init(const Com_ConfigType* ConfigPtr);

// Signal transmission
Std_ReturnType Com_SendSignal(Com_SignalIdType SignalId, const void* SignalDataPtr);
Std_ReturnType Com_SendSignalGroup(Com_SignalGroupIdType SignalGroupId);

// Signal reception
void Com_ReceiveSignal(Com_SignalIdType SignalId, void* SignalDataPtr);
void Com_ReceiveSignalGroup(Com_SignalGroupIdType SignalGroupId, const void* SignalDataPtr);

// Main function
void Com_MainFunctionTx(void);
void Com_MainFunctionRx(void);

// PDU callbacks (called by PduR)
void Com_RxIndication(PduIdType RxPduId, const PduInfoType* PduInfoPtr);
void Com_TxConfirmation(PduIdType TxPduId, Std_ReturnType result);
```

### Init Order

- Initialized in EcuM Startup II (after PduR)

### Mode Management

- No internal mode management (always active in RUN mode)

### Error Handling

- Det_ReportError for invalid signal IDs, buffer overflows
- Returns E_NOT_OK on transmission failures

---

## 5. PduR (PDU Router)

### Responsibilities

- Static PDU routing (Com ↔ CanIf)
- PDU buffer management
- PDU ID translation

### Key APIs

```c
// Initialization
void PduR_Init(const PduR_ConfigType* ConfigPtr);

// Transmission
Std_ReturnType PduR_Transmit(
    PduIdType TxPduId,
    const PduInfoType* PduInfoPtr
);

// Reception callbacks (called by CanIf)
void PduR_CanIfRxIndication(
    PduIdType RxPduId,
    const PduInfoType* PduInfoPtr
);

// Transmission callbacks (called by CanIf)
void PduR_CanIfTxConfirmation(
    PduIdType TxPduId,
    Std_ReturnType result
);

// Upper layer callbacks (called by PduR)
void PduR_ComRxIndication(PduIdType RxPduId, const PduInfoType* PduInfoPtr);
void PduR_ComTxConfirmation(PduIdType TxPduId, Std_ReturnType result);
```

### Init Order

- Initialized in EcuM Startup II (after CanIf, before Com)

### Mode Management

- No internal mode management (routing always active)

### Error Handling

- Det_ReportError for invalid PDU IDs, routing failures
- Returns E_NOT_OK on transmission failures

---

## 6. CanSM (CAN State Manager)

### Responsibilities

- CAN controller state management
- Bus-off detection and recovery
- Mode coordination with BswM

### Key APIs

```c
// Initialization
void CanSM_Init(const CanSM_ConfigType* ConfigPtr);

// Mode requests
Std_ReturnType CanSM_RequestComMode(NetworkHandleType network, ComM_ModeType mode);
Std_ReturnType CanSM_GetCurrentComMode(NetworkHandleType network, ComM_ModeType* mode);

// Main function
void CanSM_MainFunction(void);

// Callbacks (called by CanIf)
void CanSM_ControllerBusOff(uint8 ControllerId);
void CanSM_ControllerModeIndication(uint8 ControllerId, CanIf_ControllerModeType ControllerMode);
```

### Init Order

- Initialized in EcuM Startup II (after BswM, before CanIf)

### Mode Management

- **NO_COMMUNICATION**: Controller stopped
- **FULL_COMMUNICATION**: Controller active
- State transitions triggered by BswM

### Error Handling

- Det_ReportError for invalid controller IDs
- Bus-off recovery: automatic retry with backoff

---

## 7. CanIf (CAN Interface)

### Responsibilities

- CAN controller abstraction
- PDU transmission/reception
- Controller mode management
- Hardware filter abstraction (software filtering)

### Key APIs

```c
// Initialization
void CanIf_Init(const CanIf_ConfigType* ConfigPtr);

// Controller management
Std_ReturnType CanIf_SetControllerMode(uint8 ControllerId, CanIf_ControllerModeType ControllerMode);
Std_ReturnType CanIf_GetControllerMode(uint8 ControllerId, CanIf_ControllerModeType* ControllerModePtr);

// PDU transmission
Std_ReturnType CanIf_Transmit(
    PduIdType TxPduId,
    const PduInfoType* PduInfoPtr
);

// PDU reception (callback from Can driver)
void CanIf_RxIndication(
    uint8 Hth,
    const Can_HwType* Mailbox
);

// Main function
void CanIf_MainFunction(void);

// Callbacks (called by Can driver)
void CanIf_TxConfirmation(PduIdType CanTxPduId);
void CanIf_ControllerBusOff(uint8 ControllerId);
void CanIf_ControllerModeIndication(uint8 ControllerId, CanIf_ControllerModeType ControllerMode);

// Transceiver + wakeup
Std_ReturnType CanIf_SetTrcvMode(uint8 TransceiverId, CanTrcv_TrcvModeType TransceiverMode);
Std_ReturnType CanIf_GetTrcvMode(uint8 TransceiverId, CanTrcv_TrcvModeType* TransceiverModePtr);
Std_ReturnType CanIf_CheckWakeup(uint8 TransceiverId);
```

### Init Order

- Initialized in EcuM Startup II (after CanSM, before PduR)

### Mode Management

- **CANIF_CS_UNINIT**: Uninitialized
- **CANIF_CS_STOPPED**: Stopped
- **CANIF_CS_STARTED**: Active

### Error Handling

- Det_ReportError for invalid controller IDs, transmission failures
- Bus-off reported to CanSM

---

## 8. Can (CAN Driver - MCAL)

### Responsibilities

- CAN controller hardware access
- Frame transmission/reception
- Controller initialization
- Interrupt handling

### Key APIs (AUTOSAR SWS)

```c
// Initialization
void Can_Init(const Can_ConfigType* ConfigPtr);

// Controller management
Std_ReturnType Can_SetControllerMode(uint8 Controller, Can_ControllerStateType Transition);
Can_ControllerStateType Can_GetControllerState(uint8 Controller);

// Frame transmission
Std_ReturnType Can_Write(
    Can_HwHandleType Hth,
    const Can_PduType* PduPtr
);

// Callbacks (called by Can driver)
void CanIf_RxIndication(Can_HwHandleType Hrh, const Can_HwType* Mailbox);
void CanIf_TxConfirmation(PduIdType CanTxPduId);
```

### Init Order

- Initialized in EcuM Startup I (hardware layer)

### Mode Management

- **CAN_CS_UNINIT**: Uninitialized
- **CAN_CS_STOPPED**: Stopped
- **CAN_CS_STARTED**: Active
- **CAN_CS_SLEEP**: Sleep mode

### Error Handling

- Hardware error reporting via callbacks
- Bus-off detection and reporting

---

## Init Sequence Summary

```
EcuM_Init()
  └─> EcuM_StartupOne()
      └─> Mcu_Init()
      └─> Port_Init()
      └─> Can_Init()
  └─> EcuM_StartupTwo()
      └─> Det_Init()
      └─> BswM_Init()
      └─> CanSM_Init()
      └─> CanIf_Init()
      └─> PduR_Init()
      └─> Com_Init()
  └─> EcuM_StartupThree()
      └─> App_Init() [Application]
```

---

## Error Propagation

```
Hardware Error (Can)
  └─> CanIf (reports to CanSM)
      └─> CanSM (reports to BswM)
          └─> BswM (triggers mode change)
              └─> EcuM (may trigger shutdown)

Application Error (Com)
  └─> Det_ReportError()
  └─> Returns E_NOT_OK to application
```

---

## Wake-up Sequence

```
Wake-up Event (CAN)
  └─> Mcal_Can_Wakeup() [MCAL]
      └─> EcuM_CheckWakeup(ECUM_WKSOURCE_CAN)
          └─> EcuM_EnableWakeupSources()
          └─> EcuM_RequestRUN()
              └─> BswM_RequestMode() [via action]
                  └─> CanSM_RequestComMode()
                      └─> CanIf_SetControllerMode()
                          └─> Can_SetControllerMode()
```

---

## Shutdown Sequence

```
Application/EcuM_RequestSHUTDOWN()
  └─> EcuM_GoDown()
      └─> BswM_RequestMode(SHUTDOWN) [via action]
          └─> CanSM_RequestComMode(NO_COMMUNICATION)
              └─> CanIf_SetControllerMode(STOPPED)
                  └─> Can_SetControllerMode(STOPPED)
      └─> EcuM_GoPoll() / EcuM_GoSleep()
```

