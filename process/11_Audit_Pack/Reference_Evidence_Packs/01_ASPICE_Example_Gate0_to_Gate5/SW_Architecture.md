# Software Architecture (EXAMPLE)

## Modules
- `event_detector`
- `event_store` (circular buffer)
- `logger`

## Key design decisions
- Circular buffer size fixed at 1000
- Event record contains timestamp and event code

## Traceability
- SW-REQ-001 → `event_store.add(event)`
- SW-REQ-002 → `circular_buffer`
