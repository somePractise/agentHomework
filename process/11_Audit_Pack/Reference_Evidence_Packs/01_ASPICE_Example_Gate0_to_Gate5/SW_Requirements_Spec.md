# Software Requirements Specification (EXAMPLE)

## Allocated requirements
| ID | Derived from | Requirement | Acceptance criteria |
|---|---|---|---|
| SW-REQ-001 | SYS-REQ-001 | SW shall create an event record with timestamp and event code. | Unit tests demonstrate record fields; integration test shows log output format. |
| SW-REQ-002 | SYS-REQ-002 | SW shall manage a circular buffer of 1000 events. | Buffer overwrites oldest; verified by tests. |

## Review
- Reviewed with independent reviewer: Yes (see Requirements_Review_Record.md)
