# AUTOSAR ComM / Nm / CanSM / CanTp SWS — Trace to implementation

Target: AUTOSAR Classic Platform R24-11
Safety target: ASIL D

Scope: Network management, communication manager, and TP interactions (stubs for non-MVP items).

Current refs
- `src/ComM`, `src/Nm`, `src/CanSM`, `src/CanTp` (many are stubs).

Initial gaps
- Full state machines and TP flow not implemented; need trace and plan for prioritized items.

Next tasks
- Create requirement trace and confirm minimal behaviors required for MVP scenarios.

CanSM implementation trace (R24-11)

- **Goal:** provide a minimal, ASIL D-appropriate CAN state manager that supports the core SWS functions needed by ComM/Nm and basic bus-off recovery for MVP integration and unit testing.

- **Implemented APIs and mapping to SWS requirements:**
	- `CanSM_Init(const CanSM_ConfigType*)` : initializes internal per-network state arrays and configuration pointer. (See: `src/CanSM/CanSM.c`)
	- `CanSM_RequestComMode(NetworkHandleType, ComM_ModeType)` : accepts ComM requests and attempts to bring controllers/transceivers into the requested mode, updating internal state and notifying BswM/ComM. (See: `src/CanSM/CanSM.c`)
	- `CanSM_GetCurrentComMode(NetworkHandleType, ComM_ModeType*)` : returns the current ComM-visible mode.
	- `CanSM_MainFunction(void)` : periodic handler for bus-off recovery and state transitions driven by requested modes.
	- `CanSM_ControllerBusOff(uint8)` : marks network as BUS_OFF and starts recovery timers/counters.
	- `CanSM_ControllerModeIndication(uint8, CanIf_ControllerModeType)` : informs CanSM about controller mode changes originating from CanIf.
	- `CanSM_TransceiverModeIndication(NetworkHandleType, CanTrcv_TrcvModeType)` : reacts to transceiver mode changes (standby/normal).
	- `CanSM_CheckWakeup(NetworkHandleType)` : delegates wakeup checks to the transceiver.

- **Notifications / Integration points:**
	- Notifies ComM via `ComM_BusSm_ModeIndication` and BswM via `BswM_CurrentState` when the network enters `FULL`, `SILENT` or `NO_COMMUNICATION`.
	- Uses `CanIf_SetControllerMode` / `CanIf_SetPduMode` and `CanTrcv_SetOpMode` to effect controller/transceiver changes.

- **Assumptions & limits for MVP:**
	- Configuration is provided via `CanSM_Config` (generated or the provided static `CanSM_Cfg.c`).
	- Error reporting uses `Det_ReportError` when callers pass invalid params or CanSM is uninitialized.
	- The implementation provides a simple retry/recovery policy for bus-off using `BusOffRecoveryTimeMs` and `MaxBusOffRecoveryAttempts` from the config. This is intentionally minimal and should be reviewed for ASIL D requirements of robustness.

- **Tests and validation:**
	- A unit test `autosar_vs/tests/unit/unit_cansm.c` is added to exercise `CanSM_Init`, `CanSM_RequestComMode`, `CanSM_GetCurrentComMode`, and basic transitions. The test is integrated into the `autosar_vs` CMake test targets.

Next steps
- Review the bus-off recovery policy for safety compliance (timeouts, persistent faults).
- Add more unit tests for `ControllerModeIndication`, `TransceiverModeIndication`, and `CanSM_MainFunction` timer-driven recovery paths.
- Add traceability matrix linking specific SWS paragraphs to functions and unit tests (if required by project QA).

ComM implementation trace (R24-11)

- **Goal:** provide a minimal Communication Manager that maps required SWS behavior for network-mode handling, integrates with `Nm` and `CanSM`, and is testable for MVP and ASIL D unit-level verification.

- **Implemented APIs and mapping to SWS requirements:**
	- `ComM_Init(const ComM_ConfigType*)` : initializes per-network internal state arrays and configuration pointer. Defaults to generated `ComM_Config` when `NULL` is provided. (See: `src/ComM/ComM.c`)
	- `Std_ReturnType ComM_RequestComMode(NetworkHandleType, ComM_ModeType)` : accepts requests from callers (BswM, applications) and records the requested mode per-network. Validates parameters and reports DET on errors. When a request for `FULL` or `SILENT` communication is made the function delegates a network request to `Nm` (`Nm_NetworkRequest`) and forwards the intent to `CanSM` (`CanSM_RequestComMode`). On `NO_COMMUNICATION` it calls `Nm_NetworkRelease` and notifies `CanSM`.
	- `Std_ReturnType ComM_GetCurrentComMode(NetworkHandleType, ComM_ModeType*)` : returns the current ComM-visible mode for a network (read from internal state). Validates pointer and network and reports DET on errors.
	- `void ComM_MainFunction(void)` : periodic handler that reconciles requested modes with the current `CanSM`-reported controller/transceiver mode via `CanSM_GetCurrentComMode`. When `CanSM` reports a new effective mode the internal ComM mode is updated.
	- `void ComM_BusSm_ModeIndication(NetworkHandleType, ComM_ModeType)` : API used by `CanSM`/BswM to indicate that the bus state machine has entered a given ComM-visible mode. Updates internal mode state (and therefore what `ComM_GetCurrentComMode` returns).

- **Network handling behavior (minimal):**
	- Per-network arrays track `ComM_Mode` and `ComM_RequestedMode` up to `COMM_MAX_NETWORKS`.
	- Requests for `FULL`/`SILENT` cause `Nm_NetworkRequest(network)` to be called so that the network-monitoring stack brings the network up.
	- Requests for `NO_COMMUNICATION` call `Nm_NetworkRelease(network)` to allow the NM to progress to bus-sleep.
	- The implementation intentionally keeps reconciliation simple: `ComM_MainFunction` polls `CanSM_GetCurrentComMode` and adopts the reported mode. This keeps the control flow deterministic for unit tests and MVP integration.

- **Notifications / Integration points:**
	- Calls into `Nm` via `Nm_NetworkRequest` / `Nm_NetworkRelease` to manage network resource usage when communication is requested or released.
	- Calls into `CanSM` via `CanSM_RequestComMode` and reads mode via `CanSM_GetCurrentComMode` for controller-level mode arbitration.
	- Receives `ComM_BusSm_ModeIndication` from `CanSM` when the bus state machine announces mode changes.

- **Assumptions & limits for MVP:**
	- ComM does not implement granular channel/partial network handling or user-group lock semantics — it's a minimal network-level implementation intended for integration tests and to act as a correct stub for higher layers.
	- Error reporting uses `Det_ReportError` for invalid parameters and uninitialized calls.
	- The reconciliation policy is intentionally straightforward to make unit tests deterministic; expanded SWS compliance (e.g., complex user groups, inhibitor handling, partial network) should be layered on top when required.

- **Tests and validation:**
	- Unit tests exercise `ComM_RequestComMode`, `ComM_BusSm_ModeIndication`, and `ComM_GetCurrentComMode`. A new `autosar_vs` unit test (`autosar_vs/tests/unit/unit_comm.c`) is added to validate the wrapper/library integration and minimal network-mode flow.

Next steps (ComM)
- Add tests for edge cases: invalid pointers, multi-network requests, and interactions with BswM action sequences.
- Expand traceability to map SWS paragraphs to each API and unit test.
