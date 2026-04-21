# Module CanIf

## Status
- Implementation status: MVP
- Primary location: src/CanIf

## Requirements (SWE.1)
- CanIf-REQ-001: Provide AUTOSAR-conformant public APIs per module header.
- CanIf-REQ-002: Validate parameters and report Det errors on misuse.
- CanIf-REQ-003: Support integration within the configured AUTOSAR stack.

## Architecture and Design (SWE.2/SWE.3)
- Public APIs: see src/CanIf/CanIf.h
- Dependencies: see include statements in src/CanIf/CanIf.c

## Implementation Evidence (SWE.4)
- src/CanIf/CanIf.c
- src/CanIf/CanIf.h
- src/CanIf/CanIf_Cfg.c
- src/CanIf/CanIf_Cfg.h
- src/CanIf/CanIf_Types.h

## Unit Test Evidence (SWE.5)
- tests/unit/test_canif.c

## Integration Test Evidence (SWE.6)
- See docs/aspice/SWE_INTEGRATION_TEST.md

## Gaps and Actions
- Review against AUTOSAR SWS for full compliance; add missing behaviors and tests.
