## CanTrcv Software Design Description (SWDD)

### Purpose
- Describe responsibilities and design of the CAN transceiver abstraction layer (CanTrcv).

### Scope
- Provide transceiver control, wakeup detection and integration points for Can, CanSM and EcuM.

### Requirements Mapping
- AUTOSAR SWS: CanTransceiver (map requirement IDs here). (TODO)

### Architecture
- Public API in `src/CanTrcv/CanTrcv.h`.
- Configuration supplied via `CanTrcv_ConfigType` (generated wrapper in `src/CanTrcv/CanTrcv_Cfg.h`).

### State Machine
- Operational modes: UNINIT -> NORMAL -> SLEEP
- Wakeup detection sets pending flag and notifies `EcuM`.

### Interfaces / APIs
- `CanTrcv_Init(const CanTrcv_ConfigType*)`
- `CanTrcv_SetOpMode(uint8, CanTrcv_TrcvModeType)`
- `CanTrcv_GetOpMode(uint8, CanTrcv_TrcvModeType*)`
- `CanTrcv_CheckWakeup(uint8)`

### Diagnostics / Error Handling
- Use `Det_ReportError` for API misuse and uninitialized calls.

### Testability
- Unit tests should validate initialization, parameter checks, mode transitions and wakeup behavior.

### TODO
- Add requirement IDs and traceability matrices.
- Add sequence diagrams for wakeup handling.
- Document interaction points with `Can`, `CanSM`, and `EcuM`.
# CanTrcv — Software Design Description (template)

Module: CanTrcv

Purpose: CAN Transceiver driver interface and configuration.

Responsibilities:
- Initialize transceiver
- Set mode (normal, standby)

Traceability
- SRS requirement references:
  - REQ-CANTRCV-001
  - REQ-CANTRCV-002
  - REQ-CANTRCV-003
  - REQ-CANTRCV-004
  - REQ-CANTRCV-005
  - REQ-CANTRCV-006
  - REQ-CANTRCV-007
  - REQ-CANTRCV-008
