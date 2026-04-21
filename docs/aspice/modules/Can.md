# Module Can

## Status
- Implementation status: Wrapper
- Primary location: src/Can

## Requirements (SWE.1)
- Can-REQ-001: Provide AUTOSAR-conformant public APIs per module header.
- Can-REQ-002: Validate parameters and report Det errors on misuse.
- Can-REQ-003: Support integration within the configured AUTOSAR stack.

## Architecture and Design (SWE.2/SWE.3)
- Public APIs: see src/Can/Can.h
- Dependencies: see include statements in src/Can/Can.c

## Implementation Evidence (SWE.4)
- src/Can/Can.h
- src/Can/Can_Cfg.h

## Unit Test Evidence (SWE.5)
- Planned (see docs/aspice/SWE_UNIT_TEST.md)

## Integration Test Evidence (SWE.6)
- See docs/aspice/SWE_INTEGRATION_TEST.md

## Gaps and Actions
- Review against AUTOSAR SWS for full compliance; add missing behaviors and tests.
