**Software Unit Test Plan - Xcp Module (Template)**

- **Module:** `Xcp`
- **Test target:** `unit_xcp` (CMake tests/unit/Xcp)
- **Scope:** Unit-level API validation and command parsing

1. Objectives
   - Verify `Xcp_Init` stores config pointer and sets initialized flag.
   - Verify `Xcp_Connect`/`Xcp_Disconnect` behavior when initialized and uninitialized.
   - Verify `Xcp_ProcessCommand` handles invalid inputs safely.

2. Test Fixtures
   - Stubs for transport layer (e.g., transport send/receive callbacks).
   - DET stub to capture expected error reports when invalid parameters are provided.

3. Example Test Cases
   - TC01_Init_NullConfig: call `Xcp_Init(NULL)` and ensure module is initialised (no crash).
   - TC02_Connect_Uninit: call `Xcp_Connect` before `Xcp_Init` and expect `E_NOT_OK`.
   - TC03_Connect_Disconnect: `Xcp_Init(NULL)` then `Xcp_Connect` and `Xcp_Disconnect` return `E_OK`.
   - TC04_ProcessCommand_Null: call `Xcp_ProcessCommand(NULL, 0)` and ensure no crash.

4. Automation
   - Test target: `unit_xcp` is added under `tests/unit/Xcp` and registered with CTest.
   - Use CI to run `ctest --output-on-failure` and collect UTR artifacts.

5. Pass/Fail Criteria
   - All unit tests must pass.
   - DET reports must be asserted in negative tests where expected.

6. Open TODOs
   - Expand tests with real transport adapter mocks and command round-trip verification.
