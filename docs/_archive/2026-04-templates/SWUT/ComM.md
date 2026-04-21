# ComM Module — Software Unit Test (SWUT) Plan

Version: 0.1

Scope
-----
Unit tests for the `ComM` module validating initialization, request handling, and basic error conditions.

Test cases
----------
- TC01: Init sets initialized flag and default modes.
- TC02: Request valid mode on valid network returns E_OK and triggers underlying requests (Nm/CanSM) — use stubs/mocks.
- TC03: Request invalid mode returns error and reports DET.
- TC04: Request before Init returns E_NOT_OK and reports DET.
- TC05: GetCurrentComMode with null pointer returns error.

Test harness
------------
Implement a lightweight harness in `tests/unit/ComM` that compiles the module with stubbed `Nm`, `CanSM`, and `Det` implementations.

Automation
----------
Add CMake target `test_ComM` that builds the test executable and registers it with CTest.

Notes
-----
Use existing project test conventions and link against the project's test support libraries where possible.
# ComM — Software Unit Test Template

Module: ComM

Test plan (draft):
- Request/release network
- Mode transitions and notifications

Traceability
- SRS requirement references:
  - REQ-COMM-001
  - REQ-COMM-002
  - REQ-COMM-003
  - REQ-COMM-004
  - REQ-COMM-005
  - REQ-COMM-006
  - REQ-COMM-007
  - REQ-COMM-008

REQ-linked Test Cases
- Each requirement has at least one explicit TC entry.

- TC-COMM-001: Verify REQ-COMM-001 behavior.
- TC-COMM-002: Verify REQ-COMM-002 behavior.
- TC-COMM-003: Verify REQ-COMM-003 behavior.
- TC-COMM-004: Verify REQ-COMM-004 behavior.
- TC-COMM-005: Verify REQ-COMM-005 behavior.
- TC-COMM-006: Verify REQ-COMM-006 behavior.
- TC-COMM-007: Verify REQ-COMM-007 behavior.
- TC-COMM-008: Verify REQ-COMM-008 behavior.
