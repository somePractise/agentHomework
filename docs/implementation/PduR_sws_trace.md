# AUTOSAR PduR SWS (R24-11) — Requirement to Implementation Trace (upgrade)

Target: AUTOSAR Classic Platform R24-11
Safety target: ASIL D

Scope: Trace mapping of SWS PduR requirements (routing, gatewaying, TP buffering, Det reporting)
to the current implementation and unit tests. This document is an "upgrade stub" — it
captures the most critical requirements and where they are implemented/tested in the
repository so verification work can proceed and gaps can be prioritized.

## Trace matrix (selected, requirement-level)
- **PduR_Init (SWS: PduR initialization)**: initializes internal state and routing
	- Implementation: [src/PduR/PduR.c](src/PduR/PduR.c#L1-L200)
	- Routing helper initialized: [src/PduR/PduR_Routing.c](src/PduR/PduR_Routing.c#L1-L120)
	- Test coverage: [autosar_vs/tests/unit/unit_pdur.c](autosar_vs/tests/unit/unit_pdur.c)

- **PduR_Transmit (SWS: route transmit from upper to lower)**:
	- Requirement: validate pointer, module init, PDU id and route to lower layer
	- Implementation: [src/PduR/PduR.c](src/PduR/PduR.c#L1-L200) delegates to
		[src/PduR/PduR_Routing.c](src/PduR/PduR_Routing.c#L1-L120)
	- Error reporting: uses `Det_ReportError` for NULL pointers, uninitialized, invalid PDU
	- Test coverage: `unit_pdur` verifies routing calls into CanIf stub

- **Routing lookup and dispatch (SWS: routing table consumption)**:
	- Requirement: configuration-driven routing using generated configuration
	- Implementation: [src/PduR/PduR_Routing.c](src/PduR/PduR_Routing.c#L1-L200) reads
		`PduR_Config.RoutingPaths` and routes to `CanIf_Transmit` (lower) or
		`PduR_ComRxIndication`/`CanNm`/`CanTp` (upper) based on `UpperLayer` field
	- Configuration source: [generated/PduR/PduR_Cfg.c](generated/PduR/PduR_Cfg.c)
	- Test coverage: `unit_pdur` exercises Transmit routing

- **TP buffering and segmented PDUs (SWS: transport protocol interface)**:
	- Requirement: support `StartOfReception`, `CopyRxData`, `CopyTxData`, `RxIndication`, `TxConfirmation`
	- Implementation: [src/PduR/PduR.c](src/PduR/PduR.c#L200-L420) implements buffering
		arrays and the CanTp-facing APIs (`PduR_CanTpStartOfReception`, `PduR_CanTpCopyRxData`, etc.)
	- Test coverage: `unit_pdur` simulates segmented reception and validates reassembly

- **Development Error Tracer (Det) integration (SWS: error reporting)**:
	- Requirement: report development errors for NULL pointers, invalid PDU IDs, uninitialized module
	- Implementation: `Det_ReportError` invocations in [src/PduR/PduR.c](src/PduR/PduR.c) and
		[src/PduR/PduR_Routing.c](src/PduR/PduR_Routing.c)
	- Test hooks: repository contains `tests/unit/stubs/Det_Stub.*` to capture Det calls during unit tests

## Known gaps & next actions
- Expand test matrix to cover Tx confirmation, error paths, overflow handling and multiple routing targets.
- Add formal trace mapping entries to SWS requirement identifiers (external doc) — this file should be extended
	with explicit requirement IDs and verification status as part of the ASIL D deliverable.
- Add negative tests for Det error reporting via `Det_Stub` assertions where appropriate.

## Files touched by this upgrade
- Implementation: `src/PduR/PduR.c`, `src/PduR/PduR_Routing.c`
- Config: `generated/PduR/PduR_Cfg.c`
- Unit test: `autosar_vs/tests/unit/unit_pdur.c`
- Build/test target: `autosar_vs/CMakeLists.txt` (added `unit_pdur`)

If you want, I can now:
- extend trace matrix with explicit SWS IDs and link to verification status,
- add more unit tests for TX confirmation, error reporting, and overflow cases,
- run the unit tests (requires CMake build on host).

