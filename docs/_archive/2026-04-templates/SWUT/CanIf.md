# SWUT — CanIf (Software Unit Test Plan)

## Purpose
Host-buildable unit test plan (SWUT) for the CanIf module. These tests are implemented as C unit-tests under `tests/unit` and use the local stubs for MCAL and BSW collaborators.

## Test Cases (baseline)
- UT-CANIF-INIT: `test_CanIf_Init` — Verify initialization sets internal state and does not call MCU.
- UT-CANIF-PDU-MODE: `test_CanIf_PduModeBlocksTransmit` — Transmit blocked in offline PDU mode.
- UT-CANIF-TRANSMIT: `test_CanIf_TransmitOnlineCallsCanWrite` — Transmit on-line routes to `Can_Write` (stub).
- UT-CANIF-DYNAMIC-TXID: `test_CanIf_DynamicTxIdOverrides` — Dynamic Tx ID overrides applied.
- UT-CANIF-RX-OFFLINE: `test_CanIf_RxIndicationOfflineNoRoute` — Rx when offline should not route to PduR.
- UT-CANIF-RX-ONLINE: `test_CanIf_RxIndicationOnlineRoutes` — Rx when online routes to `PduR_CanIfRxIndication`.
- UT-CANIF-TRCV-WAKEUP: `test_CanIf_TransceiverModeAndWakeup` — Trcv mode and wakeup checks.

## Test Artifacts
- Test binary target: `unit_canif` (defined in `tests/unit/CMakeLists.txt`).
- Test source: `tests/unit/test_canif.c`.
- Stubs used: `tests/unit/stubs/Can_Stub.c`, `CanTrcv_Stub.c`, `PduR_Stub.c`, `CanSM_Stub.c`, `Det_Stub.c`.
- Generated config: `generated/CanIf/CanIf_Cfg.c` and `generated/CanIf/CanIf_Cfg.h`.

## Acceptance Criteria
- All listed tests compile into `unit_canif` and pass on host build.
- Tests map to SWDD design items and system requirements (add traceability table).

## TODO
- Add detailed test vectors, pre/post conditions and expected outputs for each test case.
- Add coverage targets and thresholds for CI evidence.

Traceability
- SRS requirement references:
  - REQ-CANIF-001
  - REQ-CANIF-002
  - REQ-CANIF-003
  - REQ-CANIF-004
  - REQ-CANIF-005
  - REQ-CANIF-006
  - REQ-CANIF-007
  - REQ-CANIF-008

REQ-linked Test Cases
- Each requirement has at least one explicit TC entry.

- TC-CANIF-001: Verify REQ-CANIF-001 behavior.
- TC-CANIF-002: Verify REQ-CANIF-002 behavior.
- TC-CANIF-003: Verify REQ-CANIF-003 behavior.
- TC-CANIF-004: Verify REQ-CANIF-004 behavior.
- TC-CANIF-005: Verify REQ-CANIF-005 behavior.
- TC-CANIF-006: Verify REQ-CANIF-006 behavior.
- TC-CANIF-007: Verify REQ-CANIF-007 behavior.
- TC-CANIF-008: Verify REQ-CANIF-008 behavior.
