# AUTOSAR Det/SchM/BswM SWS — Trace to implementation

Target: AUTOSAR Classic Platform R24-11
Safety target: ASIL D

Scope: Development Error Tracer (Det), SchM scheduler hooks, and BswM mode management.

**Current refs**
- Implementation: [autosar_vs/src/Det.c](autosar_vs/src/Det.c#L1-L200), [autosar_vs/src/SchM.c](autosar_vs/src/SchM.c#L1-L200)
- Consumer integration: [autosar_vs/src/Com/Com.c](autosar_vs/src/Com/Com.c#L1-L250), [autosar_vs/src/Rte.c](autosar_vs/src/Rte.c#L1-L220), [autosar_vs/src/PduR/PduR.c](autosar_vs/src/PduR/PduR.c#L1-L120)

**Design notes**
- `Det` provides a small bounded error buffer and public APIs: `Det_Init()`, `Det_ReportError(...)`, `Det_GetErrorCount()`, and `Det_GetLastError()`.
- For unit-test integration we capture the last N errors (configurable buffer) so tests can assert which module/api raised a development error.
- Consumers (Com, Rte, PduR) were augmented to call `Det_ReportError` on invalid API parameters and uninitialized usage. This traces API-level contract violations back to module+api+error identifiers.

**Implemented traces / mapping**
- Com: reports `COM_MODULE_ID` on `Com_Init`, `Com_SendSignal`, `Com_ReceiveSignal`, and `Com_TriggerTransmit` parameter and state failures. See [autosar_vs/src/Com/Com.c](autosar_vs/src/Com/Com.c#L1-L250).
- Rte: reports `RTE_MODULE_ID` on invalid port/size parameters for `Rte_Write`/`Rte_Read`. See [autosar_vs/src/Rte.c](autosar_vs/src/Rte.c#L1-L220).
- PduR: header denotes `PDUR_MODULE_ID` for future reporting; minimal integration present in [autosar_vs/src/PduR/PduR.c](autosar_vs/src/PduR/PduR.c#L1-L120).

**Tests added**
- Unit test: [autosar_vs/tests/unit/unit_det.c](autosar_vs/tests/unit/unit_det.c#L1-L200) — exercises Det capture by calling `Com_SendSignal` and `Rte_Write` with invalid arguments and asserting the Det buffer records the expected module/api/error.

**Build changes**
- `autosar_vs/CMakeLists.txt` updated to compile `src/Det.c` into `autosar_vs_static` and a `unit_det` test target was added.

**Next tasks**
- Expand `Det` to support hooks for diagnostics and runtime reporting channels (e.g., freeze frame, transport) if required by ASIL D evidence.
- Add SchM discipline tests that verify Det is not called from within critical regions where interrupts are disabled (or document expected behavior).
- Extend PduR reporting to validate routing table indices and call Det when configuration mismatches are detected.
 
**BswM: Mode Management Trace**
- **Implemented mapping**: `BswM` evaluates rules based on `RequestedMode` and `CurrentState` and executes `ActionList` entries. Action types map to concrete requests:
	- `BSWM_ACTION_CANSM_REQUEST_MODE` -> calls `CanSM_RequestComMode()`
	- `BSWM_ACTION_COMM_REQUEST_MODE`  -> calls `ComM_RequestComMode()`

- **SWS linkage**: calls and state updates in `BswM.c` are traced to SWS R24-11 requirements: `BswM_Init`, `BswM_RequestMode`, `BswM_CurrentState`, `BswM_MainFunction` and action primitives. See implementation: [autosar_vs/src/BswM/BswM.c](autosar_vs/src/BswM/BswM.c#L1-L200).

- **Safety considerations (ASIL D)**: the implementation keeps rule evaluation deterministic and bounded: action lists are traversed with a fixed `ActionCount`, and configuration limits (`BSWM_MAX_NETWORKS`, `BSWM_MAX_RULES`) are enforced. Development error tracing (`Det_ReportError`) is invoked on invalid parameters or uninitialized use, enabling evidence capture for wrong API usage.

- **Tests**: A new unit test `unit_bswm` exercises BswM initialization, a mode request that triggers an action, and asserts that no `Det` errors are produced. See [autosar_vs/tests/unit/unit_bswm.c](autosar_vs/tests/unit/unit_bswm.c#L1-L120).

**Done**
- Added `unit_bswm` and integrated `BswM.c` into the `autosar_vs_static` target. CTest target `unit_bswm` was registered in `autosar_vs/CMakeLists.txt`.

