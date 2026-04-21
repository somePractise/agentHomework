# Module CanSM

## Status
- Implementation status: MVP
- Primary location: src/CanSM

## Requirements (SWE.1)
- CanSM-REQ-001: Provide AUTOSAR-conformant public APIs per module header.
- CanSM-REQ-002: Validate parameters and report Det errors on misuse.
- CanSM-REQ-003: Support integration within the configured AUTOSAR stack.

## Architecture and Design (SWE.2/SWE.3)
- Public APIs: see src/CanSM/CanSM.h
- Dependencies: see include statements in src/CanSM/CanSM.c

## Implementation Evidence (SWE.4)
- src/CanSM/CanSM.c
- src/CanSM/CanSM.h
- src/CanSM/CanSM_Cfg.h
- src/CanSM/CanSM_Types.h

## Unit Test Evidence (SWE.5)
- Planned (see docs/aspice/SWE_UNIT_TEST.md)

## Integration Test Evidence (SWE.6)
- See docs/aspice/SWE_INTEGRATION_TEST.md

## Gaps and Actions
- Review against AUTOSAR SWS for full compliance; add missing behaviors and tests.
