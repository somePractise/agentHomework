# Module Std_Types

## Status
- Implementation status: MVP
- Primary location: src/Std_Types

## Requirements (SWE.1)
- Std_Types-REQ-001: Provide AUTOSAR-conformant public APIs per module header.
- Std_Types-REQ-002: Validate parameters and report Det errors on misuse.
- Std_Types-REQ-003: Support integration within the configured AUTOSAR stack.

## Architecture and Design (SWE.2/SWE.3)
- Public APIs: see src/Std_Types/Std_Types.h
- Dependencies: see include statements in src/Std_Types/Std_Types.c

## Implementation Evidence (SWE.4)
- src/Std_Types/Std_Types.h

## Unit Test Evidence (SWE.5)
- Return codes (Std_Types-REQ-001, return-code portion only):
  - `unit_stdtypes` (`tests/unit/Std_Types/test_stdtypes.c`)

## Integration Test Evidence (SWE.6)
- See docs/aspice/SWE_INTEGRATION_TEST.md

## Gaps and Actions
- Review against AUTOSAR SWS for full compliance; add missing behaviors and tests.
