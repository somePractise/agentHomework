# AUTOSAR Adc SWS (R24-11) — Trace to implementation

Target: AUTOSAR Classic Platform R24-11
Safety target: ASIL D

Scope: ADC sampling, conversion, buffering, and notification semantics.

Current refs
- Demo: `src/Adc` and `autosar_vs` demo hooks.

Initial gaps
- Safety margins for sampling and validation for ASIL D not yet implemented.

Next tasks
- Trace requirements and add unit tests to validate sampling correctness and error handling.
