# SWUT — Os (unit test plan)

Test scope
- Scheduler activation, alarm expiry, resource locks, and ISR-to-task handoff.

Test cases (placeholders)
- TC-OS-001: ActivateTask sequence -> task executes expected action.
- TC-OS-002: Alarm triggers -> associated callback executes timely.

Automation notes
- Tests under tests/unit/Os/; use deterministic tick simulation for alarm/counter tests.

Traceability
- SRS requirement references:
  - REQ-OS-001
  - REQ-OS-002
  - REQ-OS-003
  - REQ-OS-004
  - REQ-OS-005
  - REQ-OS-006
  - REQ-OS-007
  - REQ-OS-008

REQ-linked Test Cases
- Each requirement has at least one explicit TC entry.

- TC-OS-001: Verify REQ-OS-001 behavior.
- TC-OS-002: Verify REQ-OS-002 behavior.
- TC-OS-003: Verify REQ-OS-003 behavior.
- TC-OS-004: Verify REQ-OS-004 behavior.
- TC-OS-005: Verify REQ-OS-005 behavior.
- TC-OS-006: Verify REQ-OS-006 behavior.
- TC-OS-007: Verify REQ-OS-007 behavior.
- TC-OS-008: Verify REQ-OS-008 behavior.
