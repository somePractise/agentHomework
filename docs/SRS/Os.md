# SRS — Os

Module: Os
Source: src/Os/
Related: docs/SWS_COMPLIANCE_MATRIX.md

Purpose
- Provide scheduling and OS primitives required by BSW and RTE within the declared product scope.

Requirements
- REQ-OS-001: The module shall initialize OS state deterministically before any application scheduling occurs.
- REQ-OS-002: The module shall provide task activation, termination, and scheduling behavior consistent with the configured priorities.
- REQ-OS-003: The module shall support counters and alarms in scope and enforce configured timing parameters.
- REQ-OS-004: The module shall provide ISR-to-task interaction behavior in scope with defined restrictions.
- REQ-OS-005: The module shall provide resource/critical section primitives required by SchM/Rte with deterministic behavior.
- REQ-OS-006: The module shall define concurrency and reentrancy constraints for each API in scope.
- REQ-OS-007: The module shall validate parameters and define error reporting behavior (Det integration if enabled).
- REQ-OS-008: The module shall be verifiable via unit tests for scheduling, alarms, and resource handling.

