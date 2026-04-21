# Unit Test Specification (EXAMPLE)

## Scope
- `event_store` circular buffer behavior

## Test cases
| ID | Description | Requirement | Expected |
|---|---|---|---|
| UT-001 | Add one event record | SW-REQ-001 | Record fields set correctly |
| UT-002 | Buffer overwrites oldest at capacity | SW-REQ-002 | Oldest overwritten, size remains 1000 |
