# Software Unit Test (SWUT) Plan - CanNm

Module: CanNm

Scope
- Unit tests for the CanNm module skeleton.

Test Items
- `CanNm_Init()` sets internal mode to INIT.
- `CanNm_DeInit()` sets internal mode to UNINIT.
- `CanNm_SetMode()` accepts and sets known modes.

Test Approach
- Use a small host-based unit test harness. Replace AUTOSAR types with test-friendly types.

Pass/Fail Criteria
- Functions complete without runtime errors and side-effects match expected state transitions.

Notes
- Tests are placeholders; expand when module behavior is finalized.
