## CanSM Software Design Description (SWDD)

### Purpose
- Describe the responsibilities and design of the Can State Manager (CanSM).

### Scope
- Manages CAN controller/transceiver states and coordinates with ComM and EcuM.

### Requirements Mapping
- AUTOSAR requirement IDs and mapping (TODO: fill requirement IDs).

### Architecture
- Overview diagram: state machine (UNINIT -> INIT -> LIMIT/ FULL)
- Components and interfaces: CanTrcv, ComM, EcuM, Det/Dem.

### State Machine
- States: UNINIT, INIT, LIMIT, FULL
- Transitions: brief description and triggering events.

### Interfaces / APIs
- Refer to autosar_vs/include/CanSM.h for public API signatures.

### Diagnostics and Error Handling
- How errors are reported and handled (Det/Dem integration points).

### Timing and Concurrency
- Timing constraints, re-entrancy, and thread-safety notes.

### Testability
- Points for unit tests and integration tests.

### TODO
- Add requirement IDs, diagrams, and detailed transition tables.
# CanSM — Software Design Description (template)

Module: CanSM

Purpose: CAN State Manager — handle controller modes and bus states.

Responsibilities:
- Manage transceiver/controller state transitions
- Notify upper layers on bus off/wakeup

APIs:
- CanSM_Init(void)
- CanSM_MainFunction(void)

Traceability
- SRS requirement references:
  - REQ-CANSM-001
  - REQ-CANSM-002
  - REQ-CANSM-003
  - REQ-CANSM-004
  - REQ-CANSM-005
  - REQ-CANSM-006
  - REQ-CANSM-007
  - REQ-CANSM-008
