# AUTOSAR EcuM SWS (R24-11) — Trace to implementation

Target: AUTOSAR Classic Platform R24-11
Safety target: ASIL D

Scope: ECU state management, startup/shutdown sequencing, wakeup handling.

Source: autosar_vs/src/EcuM/EcuM.c

State machine (simplified for unit test sandbox)

- States:
	- `ECUM_STATE_UNINIT` : module not initialised
	- `ECUM_STATE_STARTUP` : early startup
	- `ECUM_STATE_RUN` : normal operation (networks operational)
	- `ECUM_STATE_SLEEP` : low-power mode (limited comms)
	- `ECUM_STATE_SHUTDOWN` : terminal state (not used in sandbox)

- Transitions:
	- `Init()` : UNINIT -> STARTUP -> RUN (startup completes immediately)
	- `RequestSleep()` : RUN -> SLEEP (requests limited CANSM)
	- `SetWakeupEvent(src)` while SLEEP: SLEEP -> RUN and request CANSM_FULL
	- `RequestRun()` : forces state to RUN and requests CANSM_FULL

API mapping to implementation

- `EcuM_Init()` : initializes state to RUN for tests
- `EcuM_RequestSleep()` : moves to SLEEP, calls `CanSM_SetState(CANSM_LIMITED)`
- `EcuM_SetWakeupEvent(source)` : records pending wakeup, transitions to RUN when sleeping and calls `CanSM_SetState(CANSM_FULL)`
- `EcuM_ValidateWakeup(source)` : confirms a recorded wakeup source and clears it

Integration points

- Notifies `CanSM` via `CanSM_SetState(...)` to request communication state changes. This maps to the CAN network manager responsibilities in a real stack.
- The sandbox uses existing `CanIf` and `Can` minimal stubs for message plumbing; EcuM does not transmit PDUs in this simplified model.

Safety invariants (ASIL D considerations implemented / documented)

- Invariant: Wakeup must be explicitly validated before being used for safety-critical decisions.
	- Implementation: `EcuM_SetWakeupEvent()` records the source but `EcuM_ValidateWakeup()` must be called to return `E_OK`.

- Invariant: Transition to RUN must make network comms reachable before application-level operations.
	- Implementation: on transition to RUN, EcuM requests `CANSM_FULL` (via `CanSM_SetState`) so that tests can validate network state.

- Invariant: No spontaneous transition out of UNINIT.
	- Implementation: APIs return `E_NOT_OK` if called in `ECUM_STATE_UNINIT`.

Test coverage added

- Unit tests in `autosar_vs/tests/unit/unit_ecum.c` cover:
	- RUN -> SLEEP via `EcuM_RequestSleep()`
	- SLEEP -> RUN via `EcuM_SetWakeupEvent()` and verification that `CanSM` enters `CANSM_FULL`
	- `EcuM_ValidateWakeup()` accepts only the exact pending source

Notes and limitations

- This is a sandbox/simplified implementation intended for unit testing and architecture-level verification. The real AUTOSAR `EcuM` has many more APIs and safety mechanisms (shutdown sequence ordering, RAM/clock protection, restart management, multiple wakeup sources arbitration, etc.).
- For ASIL D production, replace the simplified wakeup-recording and CanSM calls with the full validated wakeup chain and redundant checks per the certification plan.

