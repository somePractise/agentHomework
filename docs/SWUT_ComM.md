**Software Unit Test Plan - ComM Module**

- **Module:** ComM
- **Test target:** unit_commm (CMake tests/unit/ComM)
- **Scope:** Unit-level API and state-machine tests for `ComM` (src/ComM)

1. Objectives
   - Verify initialization behavior and DET handling for invalid parameters.
   - Verify `ComM_RequestComMode` enforces valid networks and modes and updates internal state.
   - Verify `ComM_GetCurrentComMode` returns the current mode.
   - Verify `ComM_MainFunction` handles time-based state changes and notifications to `BswM`/`CanSM`.

2. Test Fixtures
   - Use stubs for `Nm`, `CanSM`, `PduR`, and `Det` located in `tests/unit/stubs`.
   - Use a minimal `ComM_Config` fixture (generated or hand-crafted) for deterministic tests.

3. Test Cases (examples)
   - TC01_Init_NullConfig: `ComM_Init(NULL)` should report DET and not crash.
   - TC02_Request_InvalidNetwork: `ComM_RequestComMode` with invalid `NetworkHandleType` should return `E_NOT_OK` and DET.
   - TC03_Request_ValidTransition: after `ComM_Init`, request `COMM_FULL_COMMUNICATION`, then verify `ComM_GetCurrentComMode` reports the requested mode.
   - TC04_MainFunction_Notification: simulate time progression and assert `CanSM`/`Nm` stubs received expected mode notifications.

4. Automation
   - Add executable `unit_commm` under `tests/unit/ComM` and register with CTest via the existing test CMakeLists.
   - Run with `ctest -R unit_commm --output-on-failure` in CI.

5. Pass/Fail Criteria
   - All unit tests pass and expected DET calls are asserted using stubs/mocks.
