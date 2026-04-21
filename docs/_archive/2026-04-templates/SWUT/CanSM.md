## CanSM Software Unit Test (SWUT) Plan

### Purpose
- Define unit-tests for the Can State Manager (CanSM).

### Scope
- Unit tests for initialization, state transitions, and error handling.

### Test Environment
- Compiler, test framework (e.g., Unity/CMock), and include paths.

### Test Cases (placeholders)
- TC1: CanSM_Init sets state to INIT
- TC2: State transition UNINIT->INIT
- TC3: Invalid transition handling
- TC4: Concurrency / re-entrancy checks

### Test Data
- Mocked responses for CAN transceiver and ComM interactions.

### Acceptance Criteria
- All unit tests pass; edge cases handled and reported.

### TODO
- Flesh out each test with setups, expected values, and mocks.
# CanSM — Software Unit Test Template

Module: CanSM

Test plan (draft):
- Init and mode change
- Bus-off detection and recovery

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

REQ-linked Test Cases
- Each requirement has at least one explicit TC entry.

- TC-CANSM-001: Verify REQ-CANSM-001 behavior.
- TC-CANSM-002: Verify REQ-CANSM-002 behavior.
- TC-CANSM-003: Verify REQ-CANSM-003 behavior.
- TC-CANSM-004: Verify REQ-CANSM-004 behavior.
- TC-CANSM-005: Verify REQ-CANSM-005 behavior.
- TC-CANSM-006: Verify REQ-CANSM-006 behavior.
- TC-CANSM-007: Verify REQ-CANSM-007 behavior.
- TC-CANSM-008: Verify REQ-CANSM-008 behavior.
