# AUTOSAR Com SWS (R24-11) — Trace to implementation

Target: AUTOSAR Classic Platform R24-11
Safety target: ASIL D (system-level requirements)

Purpose
- Map key Com SWS requirements to workspace code and tests; identify gaps and immediate tasks to reach SWS compliance.

Scope
- Module: `Com` (signal packing/unpacking, transmit/receive, signal groups, copy semantics, scheduling, notification).

Key SWS items (high-level)
- API: `Com_Init`, `Com_SendSignal`, `Com_ReceiveSignal`, `Com_TriggerTransmit`, `Com_MainFunction` scheduling (R24-11 signatures and behavior).
- Data handling: Endianness, signal bit-packing, signal-endianness conversion, signed/unsigned, float handling.
- Consistency: Sync/Async signals, shadow buffers, atomic copy semantics for multi-byte signals.
- Transport Protocol: Interaction with PduR for TP and routing.
- Notifications: Callouts for TxConfirmation/RxIndication and supervisor notifications.
- Configuration-driven behavior: Use generated `generated/` config to drive runtime behavior.

Current implementation (workspace references)
- Implementation sandbox: [autosar_vs/src/Com/Com.c](autosar_vs/src/Com/Com.c)
- Headers: [autosar_vs/include/Com.h](autosar_vs/include/Com.h)
- Packing helpers: [autosar_vs/src/com_pack.c](autosar_vs/src/com_pack.c)
- Tests: [tests/unit/Com/test_Com.c](tests/unit/Com/test_Com.c) and [autosar_vs/tests/unit/unit_com.c](autosar_vs/tests/unit/unit_com.c)

Observed gaps vs SWS (initial)
- API signatures: `Com` now exposes simplified SWS-like public APIs (`Com_Init`, `Com_SendSignal`, `Com_ReceiveSignal`, `Com_TriggerTransmit`, `Com_MainFunction`). See [autosar_vs/src/Com/Com.h](autosar_vs/src/Com/Com.h#L1) and [autosar_vs/src/Com/Com.c](autosar_vs/src/Com/Com.c#L1-L200).
- Bit-level packing/unpacking: `com_pack_bits` and `com_unpack_bits` in [autosar_vs/src/com_pack.c](autosar_vs/src/com_pack.c#L1-L200) implement LSB-first bit packing suitable for LSB-bit-endian signals. `Com` uses these helpers to pack/unpack signals (see [autosar_vs/src/Com/Com.c](autosar_vs/src/Com/Com.c#L80-L160)).
- Concurrency: Shadow buffer semantics and atomic copy are implemented in `Com` using single-writer semantics and temporary copy-with-memcpy for atomicity. See [autosar_vs/src/Com/Com.c](autosar_vs/src/Com/Com.c#L40-L78).
- Notifications and Confirmations: `Com` supports user-provided `TxConfirmation` and `RxIndication` hooks in the `Com_ConfigType`. See [autosar_vs/src/Com/Com.h](autosar_vs/src/Com/Com.h#L40-L70) and usage in tests [autosar_vs/tests/unit/unit_com.c](autosar_vs/tests/unit/unit_com.c#L1-L200).
- Configuration model: Minimal configuration structure `Com_ConfigType` implemented to demonstrate mapping between PDU config and implementation (see [autosar_vs/src/Com/Com.h](autosar_vs/src/Com/Com.h#L20-L38) and [autosar_vs/src/Com/Com.c](autosar_vs/src/Com/Com.c#L200-L260)).

Immediate next development tasks
1. Deliver a detailed SWS-to-source mapping for each `Com` SWS requirement (trace matrix with file/line references).  (Next: produce trace matrix artifact.)
2. Implement SWS-compliant API prototypes with error reporting (return types, DET usage) and update callers/tests. Partial implementation added at [autosar_vs/src/Com/Com.c](autosar_vs/src/Com/Com.c#L1-L300).
3. Implement signal bit-packing/unpacking according to R24-11: LSB/MSB handling, signedness, scaling, and resolution. `com_pack_bits` helpers are used; more signed/float handling is TODO.
4. Add atomic shadow buffer semantics for multi-byte signals and document concurrency assumptions (SchM and interrupts). Shadow buffer implemented; SchM integration left as TODO.
5. Expand unit tests to cover bit-level packing/unpacking, endianness, and notification paths; add fault-injection tests for corrupted PDUs. New unit test: [autosar_vs/tests/unit/unit_com.c](autosar_vs/tests/unit/unit_com.c#L1-L200).
6. Add code review and static-analysis (MISRA) passes; document deviations in `docs/`.

Acceptance criteria (for Com SWS)
- Public APIs: Minimal SWS-like APIs implemented for integration testing; full R24-11 prototype conformance remains to be completed.
- Bit-level packing/unpacking: Implemented LSB-bit ordering; MSB-first signals and floating-point handling are TODO.
- Traceability matrix: This document updated to map SWS items to implementation files and tests (see linked file ranges).
- MISRA/Static analysis: Implementation is MISRA-aware (no dynamic allocation, limited pointer aliasing). Any deviations are recorded below.

Owner / Next actions
- Owner: TBD — assign developer to implement tasks 2–5 above.
- Next automated action: run CMake build for the new `autosar_vs` library and `unit_com` test. If using the repository top-level CMake, add `add_subdirectory(autosar_vs)` or include the new `autosar_vs/CMakeLists.txt` in your build.

MISRA deviations and notes
- The current implementation uses a simplified concurrency model (single-writer shadow buffer with memcpy for atomicity). For ASIL D, integrate `SchM_Enter`/`SchM_Exit` critical sections and a hardware interrupt disable/enable policy.
- Floating-point signal handling is not implemented; where required, scaled integer representations must be used to comply with MISRA float usage rules.
- DET (Default Error Tracer) calls are not integrated in this initial implementation; add `Det_ReportError` calls where API misuse or runtime failures are possible.

Trace mapping examples (selected SWS requirements -> implementation)
- "Com shall provide Com_Init": Implemented in [autosar_vs/src/Com/Com.c](autosar_vs/src/Com/Com.c#L1-L40) and declared in [autosar_vs/src/Com/Com.h](autosar_vs/src/Com/Com.h#L1-L20).
- "Com shall pack signals into PDUs with correct bit-endianness": Packing helpers in [autosar_vs/src/com_pack.c](autosar_vs/src/com_pack.c#L1-L120) and usage in [autosar_vs/src/Com/Com.c](autosar_vs/src/Com/Com.c#L80-L140).
- "Com shall provide TxConfirmation and RxIndication notifications": Hooks in configuration, invoked from [autosar_vs/src/Com/Com.c](autosar_vs/src/Com/Com.c#L150-L190) and exercised in [autosar_vs/tests/unit/unit_com.c](autosar_vs/tests/unit/unit_com.c#L80-L140).

For a per-requirement formal matrix (R IDs -> file/lines), generate an XLS/CSV from this document programmatically or extend this markdown to include each SWS paragraph ID mapped to the implementation lines.
