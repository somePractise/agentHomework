**Software Unit Test Plan - Com Module (Template)**

- **Module:** `Com`
- **CTest targets:** `unit_com` (separate Com smoke test); `unit_com_pdur` (TC02)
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
   - TC02_SendSignal_InvalidPtr
     - Preconditions: Initialize Com with `Com_Init(&Com_Config)`, then reset the DET stub with
       `DetStub_Reset()`.
     - Step: Call `Com_SendSignal(COM_SIGNAL_ID_TempC, NULL_PTR)` once.
     - Expected results: The call returns `E_NOT_OK`. Exactly one DET report is recorded with
       module ID `COM_MODULE_ID`, API ID `COM_SEND_SIGNAL_API_ID`, and error ID `COM_E_PARAM_POINTER`.
     - Automated test: `test_ComSendSignal_NullPointer` in `tests/unit/test_com_pdur.c`
       (CTest target `unit_com_pdur`).
   - TC03_SendReceive_Roundtrip: write signal via `Com_SendSignal`, then read via `Com_ReceiveSignal`.
   - TC04_TriggerTransmit: call `Com_TriggerTransmit` and assert returned `SduLength` and data pointer.

4. Automation
   - Run the suite containing TC02 with `ctest --test-dir build_host -R '^unit_com_pdur$' -V`.
   - Host CI runs the full CTest suite.

5. Pass/Fail Criteria
   - All unit tests must pass and any DET calls must be asserted where expected.

6. Open TODOs
   - Add TP streaming tests when `Com_CopyTxData`/`Com_CopyRxData` are implemented.
