# SRS — Csm

Module: Csm
Source: src/Csm/
Related: docs/SWS_COMPLIANCE_MATRIX.md

Purpose
- Provide crypto services manager APIs and coordinate use of CryIf/Crypto.

Requirements
- REQ-CSM-001: The module shall initialize configured services deterministically.
- REQ-CSM-002: The module shall implement the configured service API set and return deterministic status.
- REQ-CSM-003: The module shall coordinate service execution via CryIf with defined routing rules.
- REQ-CSM-004: The module shall define synchronous/asynchronous service behavior in scope.
- REQ-CSM-005: The module shall validate parameters and report Det errors.
- REQ-CSM-006: The module shall define buffer ownership rules for service inputs/outputs.
- REQ-CSM-007: The module shall define concurrency constraints for service usage.
- REQ-CSM-008: The module shall be verifiable via unit tests for each service and error path.
