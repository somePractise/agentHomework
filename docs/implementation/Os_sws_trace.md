# AUTOSAR OS SWS (R24-11) — Trace to implementation

Target: AUTOSAR Classic Platform R24-11
Safety target: ASIL D

Scope: Task scheduling, ISR handling, timing protection. The repository contains a hardened
reference implementation in [autosar_vs/src/SchM.c](autosar_vs/src/SchM.c) and API in
[autosar_vs/include/SchM.h](autosar_vs/include/SchM.h) that provide basic critical-section
semantics and timing hooks for unit testing and early safety analysis.

Implemented features
- **Per-module critical sections:** `SchM_Enter()`/`SchM_Exit()` with per-module nesting counts.
- **Global IRQ masking:** Platform hooks `SchM_DisableIRQs()` / `SchM_EnableIRQs()` are invoked
	on first enter and last exit respectively to provide atomic sections across modules.
- **ISR tracking:** `SchM_IsrEnter()` / `SchM_IsrExit()` increment ISR nesting and `SchM_IsInISR()`
	allows callers to query ISR context.
- **Timing invariants / budget checks:** per-module budgets (microseconds) can be configured via
	`SchM_SetBudgetUs()` and are checked on module exit. Violations are currently reported via
	a diagnostic print; platforms must integrate escalation policies.

Design notes for ASIL D
- The implementation is deliberately conservative: the first caller disables IRQs globally
	(via `SchM_DisableIRQs()` hook) ensuring atomicity for critical RTE sections. Nesting counts
	ensure re-entrant use by the same context.
- Timing checks rely on a monotonic microsecond time source `SchM_GetTimeUs()` which is provided
	as a weak/default stub; for production ASIL D the platform MUST provide a reliable hardware
	timer and a trusted implementation.

Limitations and required OS/platform features (not implemented here)
- Hardware IRQ masking: this code calls `SchM_DisableIRQs()`/`SchM_EnableIRQs()` but does not
	implement real interrupt controller operations. Target integration must implement these
	functions to actually mask/unmask IRQs atomically.
- Atomic memory and memory barriers: the simple counters assume 32-bit atomic access. On
	architectures where this is insufficient, the platform must add appropriate memory barriers
	or use atomic primitives.
- Preemptive scheduling and priority inversion: this reference does not implement priority
	management, priority ceiling protocol, or resource-oriented OS APIs required by full AUTOSAR
	OS. Integrators must ensure the OS/resource manager provides required protocols for ASIL D.
- Timing protection enforcement and escalation: the code only prints violations. A complete
	ASIL D system must define detection, containment and escalation (e.g., transition to a safe
	state, Diagnostic Event Manager reporting, watchdog actions).
- ISR entry integration: real ISRs must call `SchM_IsrEnter()`/`SchM_IsrExit()` or the platform
	must provide equivalent hooks to the SchM to maintain correct ISR nesting state.

Testing
- A unit test `autosar_vs/tests/unit/unit_schm.c` exercises nesting, IRQ hook counts,
	timing budget detection, and ISR enter/exit. The test provides mock implementations for
	`SchM_GetTimeUs()` and the IRQ hooks.

Next tasks and acceptance criteria for ASIL D
- Provide platform implementations for `SchM_DisableIRQs()`, `SchM_EnableIRQs()`, and
	`SchM_GetTimeUs()` using a validated timer and the interrupt controller API.
- Replace the diagnostic print of timing violations with a safety manager escalation path.
- Define formal acceptance criteria: worst-case execution time (WCET) measurement method,
	timing budgets per critical section, and verification steps (static analysis, MC/DC where
	applicable, and integration tests on target hardware).

