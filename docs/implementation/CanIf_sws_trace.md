# AUTOSAR CanIf SWS (R24-11) — Trace to implementation

Target: AUTOSAR Classic Platform R24-11
Safety target: ASIL D

Scope: CAN Interface layer: PDU routing, buffering, confirmation, and interaction with Can driver and PduR.

Current refs
- Sandbox: [autosar_vs/src/CanIf.c](autosar_vs/src/CanIf.c) (if present)

Initial gaps
- Full PDU routing, confirmation, and error handling not fully implemented.

Next tasks
- Create trace matrix and implement routing + confirmation unit tests.

Implemented items (unit scope)
- Minimal `CanIf` implementation added: `autosar_vs/src/CanIf/CanIf.c` and `CanIf.h`.
- Simple sandboxes for lower/upper layers: `autosar_vs/src/Can/Can.c`, and `autosar_vs/src/PduR/PduR.c`.
- Unit tests: `autosar_vs/tests/unit/unit_canif.c` covering:
	- successful transmit routing to `Can` and forwarding TxConfirmation to `PduR`;
	- error path when `Can_Transmit` returns failure;
	- invalid PDU id and length-mismatch rejection.

Design notes
- Configuration: `CanIf_ConfigType` provides `RouteToPdu[]` and `PduLength[]` arrays mapping CanIf PDU IDs to upper-layer PDU IDs (PduR/Com) and expected lengths.
- Transmit flow implemented: `CanIf_Transmit` validates the PDU and calls `Can_Transmit` (sandbox). When the Can driver calls `CanIf_TxConfirmation`, the CanIf looks up the mapped upper-layer PDU id and calls `PduR_TxConfirmation`.

Testing and integration
- CMake: `autosar_vs/CMakeLists.txt` updated to compile the new sources and add `unit_canif` test target.
- The unit test executes locally (no scheduler) and asserts routing and confirmation semantics.

Next steps
- Harden API to match SWS details (confirmation status, multiple routing targets).
- Add integration tests connecting `Com` -> `PduR` -> `CanIf` -> `Can` full transmit/receive flows.
- Replace sandboxes with generated/configured routing in `PduR` and real `Can` driver hooks.
