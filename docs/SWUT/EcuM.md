# SWUT — EcuM (unit test plan)

Test scope
- Boot/shutdown sequence, wakeup validation and ordered BSW initialization.

Test cases (placeholders)
- TC-ECUM-001: Boot sequence executes modules in configured order -> verify init calls.
- TC-ECUM-002: Wakeup event accepted/rejected based on validator rules.

Automation notes
- Tests under tests/unit/EcuM/; use mocks for downstream BSW modules.

Traceability
- SRS requirement references:
  - REQ-ECUM-001
  - REQ-ECUM-002
  - REQ-ECUM-003
  - REQ-ECUM-004
  - REQ-ECUM-005
  - REQ-ECUM-006
  - REQ-ECUM-007
  - REQ-ECUM-008

REQ-linked Test Cases
- Each requirement has at least one explicit TC entry.

- TC-ECUM-001: Verify REQ-ECUM-001 behavior.
- TC-ECUM-002: Verify REQ-ECUM-002 behavior.
- TC-ECUM-003: Verify REQ-ECUM-003 behavior.
- TC-ECUM-004: Verify REQ-ECUM-004 behavior.
- TC-ECUM-005: Verify REQ-ECUM-005 behavior.
- TC-ECUM-006: Verify REQ-ECUM-006 behavior.
- TC-ECUM-007: Verify REQ-ECUM-007 behavior.
- TC-ECUM-008: Verify REQ-ECUM-008 behavior.
