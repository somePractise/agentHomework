**Software Unit Test Plan - Com Module (Template)**

- **Module:** `Com`
- **Test target:** `unit_com` (CMake tests/unit/Com)
- **Scope:** Unit-level function and API validation for `Com.c`

1. Objectives
   - Verify initialization behavior and error handling.
   - Verify `Com_SendSignal` updates PDU buffers correctly.
   - Verify `Com_ReceiveSignal` copies from PDU buffer.
   - Verify `Com_MainFunctionTx` triggers `PduR_Transmit` when scheduled.
   - Verify `Com_RxIndication` updates signals and timers.
   - Verify `Com_TriggerTransmit` returns the current PDU content.

2. Test Fixtures
   - Use `tests/unit/stubs/Det_Stub.c` and `PduR_Stub.c` as needed.
   - Use generated `Com_Config` from `generated/Com/Com_Cfg.c`.

3. Test Cases (examples)
   - TC01_Init_NullConfig: call `Com_Init(NULL)` and expect DET report.
   - TC02_SendSignal_InvalidPtr: `Com_SendSignal` with NULL pointer -> DET.
   - TC03_SendReceive_Roundtrip: write signal via `Com_SendSignal`, then read via `Com_ReceiveSignal`.
   - TC04_TriggerTransmit: call `Com_TriggerTransmit` and assert returned `SduLength` and data pointer.

4. Automation
   - Test target: add executable `unit_com` and register with CTest.
   - Add tests to CI pipeline that call `ctest --output-on-failure`.

5. Pass/Fail Criteria
   - All unit tests must pass and any DET calls must be asserted where expected.

6. Open TODOs
   - Add TP streaming tests when `Com_CopyTxData`/`Com_CopyRxData` are implemented.
