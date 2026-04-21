# Module MCAL_Can

## Status
- Implementation status: MVP (CAN-FD capable)
- Primary location: mcal/TC3xx/Can

## Requirements (SWE.1)
- MCAL_Can-REQ-001: Implement AUTOSAR MCAL SWS APIs for Can.
- MCAL_Can-REQ-002: Provide hardware abstraction for TC3xx family.
- MCAL_Can-REQ-003: Validate parameters and report Det errors on misuse.

## Architecture and Design (SWE.2/SWE.3)
- Public APIs: see mcal/TC3xx/Can/Can.h
- Dependencies: see include statements in mcal/TC3xx/Can/Can.c

## Implementation Evidence (SWE.4)
- mcal/TC3xx/Can/Can.c
- mcal/TC3xx/Can/Can.h
- mcal/TC3xx/Can/Can_Cfg.c
- mcal/TC3xx/Can/Can_Cfg.h
- mcal/TC3xx/Can/Can_Reg.h
- mcal/TC3xx/Can/Can_Utils.c
- mcal/TC3xx/Can/Can_Utils.h

## Unit Test Evidence (SWE.5)
- tests/unit/test_canif.c

## Integration Test Evidence (SWE.6)
- See docs/aspice/SWE_INTEGRATION_TEST.md

## Gaps and Actions
- Validate hardware-specific register mappings on TC377 board.
