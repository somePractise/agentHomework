# SWUT — Can (unit test plan)

Test scope
- Unit tests for CAN driver: init, transmit, receive, error handling, DET on invalid params.

Test cases (placeholders)
- TC-CAN-001: Can_Init with NULL config -> DET invoked / graceful fail.
- TC-CAN-002: Can_Write valid PDU -> success and Tx confirmation callback.
- TC-CAN-003: Buffer overflow scenario -> error reported.

Automation notes
- Tests should compile as CUnit/ctest friendly stubs under tests/unit/Can/ and be runnable by `ctest`.
**CAN Software Unit Test (SWUT) Plan**

- **Module:** Can
- **Test scope:** Unit tests for BSW-level CAN skeleton and later for
  full BSW implementations. Current patch adds scaffolding tests.

- **Test environment:** Host-based unit test runner in `tests/unit`.
  - Build target: `unit_can`
  - Includes: `src/Can/Can_Bsw.c`, `generated/Can/Can_Cfg.c`, stubs

- **Test cases (initial placeholders)**
  - TC_CAN_BSW_001: Can_BSW_Init rejects NULL
    - Steps: Call `Can_BSW_Init(NULL)`
    - Expected: No crash; DET error reported (stubbed in unit tests)

  - TC_CAN_BSW_002: Can_BSW_RegisterCallbacks stores callbacks
    - Steps: Call `Can_BSW_RegisterCallbacks(NULL,NULL,NULL,NULL)`
    - Expected: Call returns; callbacks stored (internal verification when implemented)

- **Acceptance criteria:**
  - Unit test executable `unit_can` builds and runs returning success
  - draft tests execute and do not crash

- **Next tests to add (future)**
  - TC_CAN_010: Can_Write parameter validation and Det reporting
  - TC_CAN_020: Can_SetControllerMode transitions and MCAL invocation
  - TC_CAN_030: Callback dispatch for Rx/TX/BusOff
  - TC_CAN_040: Baudrate calculation/reprogramming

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

REQ-linked Test Cases
- Each requirement has at least one explicit TC entry.

- TC-CAN-001: Verify REQ-CAN-001 behavior.
- TC-CAN-002: Verify REQ-CAN-002 behavior.
- TC-CAN-003: Verify REQ-CAN-003 behavior.
- TC-CAN-004: Verify REQ-CAN-004 behavior.
- TC-CAN-005: Verify REQ-CAN-005 behavior.
- TC-CAN-006: Verify REQ-CAN-006 behavior.
- TC-CAN-007: Verify REQ-CAN-007 behavior.
- TC-CAN-008: Verify REQ-CAN-008 behavior.
