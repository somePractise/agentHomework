# SWDD — Can (detailed design)

Scope
- Detailed design for CAN driver implementation in `src/Can/`.

Data types & headers
- List generated headers: generated/Can/Can_Cfg.h and runtime config structs.

Function signatures (placeholders)
- void Can_Init(const Can_ConfigType* config);
- Std_ReturnType Can_Write(PduIdType id, const PduInfoType* pduInfo);

Design notes
- ISR flow, buffer lifecycle, error recovery strategy.

Testing pointers
- Unit test hooks and mocks: docs/SWUT/Can.md
**CAN Software Design Description (SWDD)**

- **Module:** Can
- **Location:** src/Can (BSW layer), mcal/TC3xx/Can (MCAL)
- **Purpose:** Provide AUTOSAR SWS-compliant CAN services to upper layers
  (CanIf, PduR) and to coordinate MCAL CAN hardware driver.

- **Module Responsibilities:**
  - Initialization and configuration management (BSW-level)
  - State machine for controller modes (STARTED/STOPPED/SLEEP)
  - Error reporting and DET integration
  - Provide API entry points defined by AUTOSAR Can SWS
  - Register and dispatch callbacks for Rx/Tx/BusOff/Mode events

**Interfaces & APIs (current source baseline)**
- The MCAL driver (mcal/TC3xx/Can/Can.h) currently exposes the majority
  of AUTOSAR CAN API prototypes including:
  - Can_Init
  - Can_SetControllerMode
  - Can_GetControllerState
  - Can_Write
  - Can_SetBaudrate
  - Can_GetControllerErrorState
  - Can_GetControllerRxErrorCounter
  - Can_GetControllerTxErrorCounter
  - Can_DisableControllerInterrupt / Can_EnableControllerInterrupt
  - Can_CheckWakeup
  - Can_GetVersionInfo
  - Can_RegisterCallbacks
  - Can_IsrHandler

**BSW Layer (src/Can) status and intended behavior**
- Current `src/Can` contains lightweight wrappers and a BSW skeleton
  (`Can_Bsw.h`, `Can_Bsw.c`) to centralize BSW-specific behaviors. The
  MCAL implementation is the canonical functional implementation used by
  `CanIf` today.

**Missing / incomplete SWS items (observed gaps & recommended work)**
- BSW-level deterministic error checks and `Det_ReportError` mappings
  for all API entry points (e.g., `Can_Write` guard checks).  (TODO)
- Full BSW state machine and configuration validation (mapping
  `Can_ConfigType` to runtime controller structures). (TODO)
- Integration layer to register BSW callbacks with MCAL and to translate
  MCAL notifications into BSW events for upper layers. (TODO)
- Unit test coverage for all APIs (skeleton tests added). (TODO)
- SWDD traceability sections (requirements → design → tests). (TODO)

**Data Structures (high level)**
- `Can_ConfigType` – provided by generated/Can/Can_Cfg.c
- `Can_ControllerConfigType` – per-controller timing, FD settings, etc.

**Design Notes / Decisions**
- To avoid symbol duplication with MCAL during incremental work, the
  BSW skeleton is implemented in `Can_Bsw.c` and is intended to be
  enabled/extended while MCAL remains the primary functional driver.

**Files added by this patch**
- `src/Can/Can_Bsw.h` – BSW wrapper API declarations
- `src/Can/Can_Bsw.c` – BSW skeleton implementation

Traceability
- SRS requirement references:
  - REQ-CAN-001
  - REQ-CAN-002
  - REQ-CAN-003
  - REQ-CAN-004
  - REQ-CAN-005
  - REQ-CAN-006
  - REQ-CAN-007
  - REQ-CAN-008
