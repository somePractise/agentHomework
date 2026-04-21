# Module MCAL_Dio

## Status
- Implementation status: MVP
- Primary location: mcal/TC3xx/Dio

## Requirements (SWE.1)
- MCAL_Dio-REQ-001: Implement AUTOSAR MCAL SWS APIs for Dio.
- MCAL_Dio-REQ-002: Provide hardware abstraction for TC3xx family.
- MCAL_Dio-REQ-003: Validate parameters and report Det errors on misuse.

## Architecture and Design (SWE.2/SWE.3)
- Public APIs: see mcal/TC3xx/Dio/Dio.h
- Dependencies: see include statements in mcal/TC3xx/Dio/Dio.c

## Implementation Evidence (SWE.4)
- mcal/TC3xx/Dio/Dio.c
- mcal/TC3xx/Dio/Dio.h
- mcal/TC3xx/Dio/Dio_Cfg.h

## Unit Test Evidence (SWE.5)
- Planned (see docs/aspice/SWE_UNIT_TEST.md)

## Integration Test Evidence (SWE.6)
- See docs/aspice/SWE_INTEGRATION_TEST.md

## Gaps and Actions
- Validate hardware-specific register mappings on TC377 board.
