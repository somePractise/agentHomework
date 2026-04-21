# Module Com

## Status
- Implementation status: MVP
- Primary location: src/Com

## Requirements (SWE.1)
- Com-REQ-001: Provide AUTOSAR-conformant public APIs per module header.
- Com-REQ-002: Validate parameters and report Det errors on misuse.
- Com-REQ-003: Support integration within the configured AUTOSAR stack.

## Architecture and Design (SWE.2/SWE.3)
- Public APIs: see src/Com/Com.h
- Dependencies: see include statements in src/Com/Com.c

## Implementation Evidence (SWE.4)
- src/Com/Com.c
- src/Com/Com.h
- src/Com/Com_Cfg.c
- src/Com/Com_Cfg.h
- src/Com/Com_Types.h

## Unit Test Evidence (SWE.5)
- tests/unit/test_com_pdur.c

## Integration Test Evidence (SWE.6)
- See docs/aspice/SWE_INTEGRATION_TEST.md

## Gaps and Actions
- Review against AUTOSAR SWS for full compliance; add missing behaviors and tests.
