# Module MCAL_Port

## Status
- Implementation status: Partial
- Primary location: mcal/TC3xx/Port

## Requirements (SWE.1)
- MCAL_Port-REQ-001: Implement AUTOSAR MCAL SWS APIs for Port.
- MCAL_Port-REQ-002: Provide hardware abstraction for TC3xx family.
- MCAL_Port-REQ-003: Validate parameters and report Det errors on misuse.

## Architecture and Design (SWE.2/SWE.3)
- Public APIs: see mcal/TC3xx/Port/Port.h
- Dependencies: see include statements in mcal/TC3xx/Port/Port.c

## Implementation Evidence (SWE.4)
- mcal/TC3xx/Port/Port.c
- mcal/TC3xx/Port/Port.h
- mcal/TC3xx/Port/Port_Cfg.c
- mcal/TC3xx/Port/Port_Cfg.h
- mcal/TC3xx/Port/Port_Reg.h

## Unit Test Evidence (SWE.5)
- Planned (see docs/aspice/SWE_UNIT_TEST.md)

## Integration Test Evidence (SWE.6)
- See docs/aspice/SWE_INTEGRATION_TEST.md

## Gaps and Actions
- Validate hardware-specific register mappings on TC377 board.
