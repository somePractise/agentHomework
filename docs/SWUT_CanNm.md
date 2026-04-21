```markdown
**Software Unit Test Plan - CanNm Module (Template)**

- **Module:** `CanNm`
- **Test target:** `unit_cannm` (CMake tests/unit/CanNm)
- **Scope:** Unit-level function and API validation for `CanNm.c`

1. Objectives
   - Verify initialization behavior and DET error handling.
   - Verify `CanNm_NetworkRequest`/`CanNm_NetworkRelease` state transitions.
   - Verify `CanNm_RxIndication` and `CanNm_TxConfirmation` interactions with PduR/CanIf.
   - Verify timing behavior exercised via `CanNm_MainFunction` (MsgCycle, Timeout, WaitSleep).

2. Test Fixtures
   - Use `tests/unit/stubs/Det_Stub.c`, `PduR_Stub.c`, and `CanIf_Stub.c` where available.
   - Provide a minimal `CanNm_Config` instance (or pass NULL to exercise default handling).

3. Test Cases (examples)
   - TC01_Init_NullConfig: call `CanNm_Init(NULL)` and expect DET report or default handling.
   - TC02_NetworkRequest_Uninit: call `CanNm_NetworkRequest` before init -> DET.
   - TC03_NetworkRequest_InvalidHandle: call with out-of-range network handle -> DET.
   - TC04_RequestRelease_Roundtrip: request network, run `CanNm_MainFunction` cycles, release network, verify state returns to sleep.
   - TC05_RxIndication_ValidPdu: simulate `PduR` calling `CanNm_RxIndication` with valid NM PDU and observe state/timers.
   - TC06_TxConfirmation_Result: verify `CanNm_TxConfirmation` handles success and error cases.

4. Automation
   - Add `unit_cannm` executable under `tests/unit/CanNm` and register with CTest.
   - Use CTest for CI: `ctest --output-on-failure`.

5. Pass/Fail Criteria
   - All unit tests pass and expected DET calls are observed where asserted.

6. Open TODOs
   - Add fault-injection tests for timer expiries and message loss.
   - Add integration tests with generated `CanNm_Cfg` when config generation is used.

```
