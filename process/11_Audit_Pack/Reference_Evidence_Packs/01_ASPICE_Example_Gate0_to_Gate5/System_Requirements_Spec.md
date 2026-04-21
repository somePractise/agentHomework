# System Requirements Specification (EXAMPLE)

## Scope
- Feature update example

## Requirements (sample)
| ID | Requirement | Acceptance criteria | Rationale |
|---|---|---|---|
| SYS-REQ-001 | The system shall record an event when condition X occurs. | Event is recorded within 100 ms; log entry contains timestamp and event code. | Operational need |
| SYS-REQ-002 | The system shall retain the last 1000 events. | Oldest event is overwritten when capacity reached; no crash. | Capacity |

## Traceability
- Needs: N-001 → SYS-REQ-001
- Needs: N-002 → SYS-REQ-002
