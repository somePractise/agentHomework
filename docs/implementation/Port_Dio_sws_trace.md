# AUTOSAR Port/Dio SWS (R24-11) — Trace to implementation

Target: AUTOSAR Classic Platform R24-11
Safety target: ASIL D

Scope: Pin configuration and digital I/O semantics; simulated I/O (`DioSim`) for host tests.

Current refs
- Sim: [autosar_vs/src/DioSim.c](autosar_vs/src/DioSim.c)

Initial gaps
- Pinmux/config mapping and runtime direction/level safety checks.

Next tasks
- Trace requirements, expand simulation hooks, and create unit tests for pin-level invariants.
