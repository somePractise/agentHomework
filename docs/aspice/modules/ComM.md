# Module ComM

## Status
- Implementation status: MVP
- Primary location: src/ComM

## Requirements (SWE.1)
- ComM-REQ-001: Provide AUTOSAR-conformant public APIs per module header.
- ComM-REQ-002: Validate parameters and report Det errors on misuse.
- ComM-REQ-003: Support integration within the configured AUTOSAR stack.

## Architecture and Design (SWE.2/SWE.3)
- Public APIs: see src/ComM/ComM.h
- Dependencies: see include statements in src/ComM/ComM.c

## Implementation Evidence (SWE.4)
- src/ComM/ComM.c
- src/ComM/ComM.h
- src/ComM/ComM_Types.h

## Unit Test Evidence (SWE.5)
- Planned (see docs/aspice/SWE_UNIT_TEST.md)

## Integration Test Evidence (SWE.6)
- See docs/aspice/SWE_INTEGRATION_TEST.md

## Gaps and Actions
- Review against AUTOSAR SWS for full compliance; add missing behaviors and tests.
