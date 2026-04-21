# SWUT — Com (unit test plan)

Test scope
- Encode/decode tests, periodic TX scheduling, PduR interactions and timeout handling.

Test cases (placeholders)
- TC-COM-001: Signal encode boundary values -> verify packed bytes.
- TC-COM-002: Periodic transmission scheduling -> verify Tx callbacks fired.

Automation notes
- Add tests under tests/unit/Com/ and wire minimal PduR mocks.

Traceability
- SRS requirement references:
  - REQ-COM-001
  - REQ-COM-002
  - REQ-COM-003
  - REQ-COM-004
  - REQ-COM-005
  - REQ-COM-006
  - REQ-COM-007
  - REQ-COM-008

REQ-linked Test Cases
- Each requirement has at least one explicit TC entry.

- TC-COM-001: Verify REQ-COM-001 behavior.
- TC-COM-002: Verify REQ-COM-002 behavior.
- TC-COM-003: Verify REQ-COM-003 behavior.
- TC-COM-004: Verify REQ-COM-004 behavior.
- TC-COM-005: Verify REQ-COM-005 behavior.
- TC-COM-006: Verify REQ-COM-006 behavior.
- TC-COM-007: Verify REQ-COM-007 behavior.
- TC-COM-008: Verify REQ-COM-008 behavior.
