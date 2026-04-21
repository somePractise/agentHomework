## CanTrcv Software Unit Test (SWUT) Plan

### Purpose
- Define unit-tests for the CAN transceiver (`CanTrcv`).

### Scope
- Initialization, mode transitions, parameter validation and wakeup handling.

### Test Environment
- Compiler, unit-test runner, and minimal stubs for `Can`, `CanSM`, `EcuM`, and `Det`.

### Test Cases (placeholders)
- TC1: `CanTrcv_Init` with valid config sets default mode to NORMAL.
- TC2: `CanTrcv_GetOpMode` returns E_NOT_OK on invalid pointer.
- TC3: `CanTrcv_SetOpMode` transitions to SLEEP and notifies CanSM.
- TC4: `CanTrcv_CheckWakeup` sets wakeup event when underlying CAN reports wakeup.

### Test Data
- Minimal single-channel `CanTrcv_ConfigType` instances for boundary tests.

### Acceptance Criteria
- Unit tests pass and exercise all error paths and state transitions.

### TODO
- Implement mocks for `Can_CheckWakeup`, `CanSM_TransceiverModeIndication` and `EcuM_SetWakeupEvent`.
- Flesh out test harness and integrate into `tests/unit` CMake targets.
# CanTrcv — Software Unit Test Template

Module: CanTrcv

Test plan (draft):
- Init and mode set
- Communication with MCAL transceiver stubs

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

REQ-linked Test Cases
- Each requirement has at least one explicit TC entry.

- TC-CANTRCV-001: Verify REQ-CANTRCV-001 behavior.
- TC-CANTRCV-002: Verify REQ-CANTRCV-002 behavior.
- TC-CANTRCV-003: Verify REQ-CANTRCV-003 behavior.
- TC-CANTRCV-004: Verify REQ-CANTRCV-004 behavior.
- TC-CANTRCV-005: Verify REQ-CANTRCV-005 behavior.
- TC-CANTRCV-006: Verify REQ-CANTRCV-006 behavior.
- TC-CANTRCV-007: Verify REQ-CANTRCV-007 behavior.
- TC-CANTRCV-008: Verify REQ-CANTRCV-008 behavior.
