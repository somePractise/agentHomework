# SRS — CanTrcv

Module: CanTrcv
Source: src/CanTrcv/
Related: docs/SWS_COMPLIANCE_MATRIX.md

Purpose
- Provide transceiver mode control and wakeup detection/validation as declared by the product scope.

Requirements
- REQ-CANTRCV-001: The module shall initialize transceiver channels per configuration.
- REQ-CANTRCV-002: The module shall provide set/get mode APIs with deterministic behavior.
- REQ-CANTRCV-003: The module shall provide wakeup detection and validation policy and report wakeup events to EcuM.
- REQ-CANTRCV-004: The module shall define behavior for unsupported hardware on host.
- REQ-CANTRCV-005: The module shall validate parameters and report Det errors.
- REQ-CANTRCV-006: The module shall define concurrency constraints for mode changes.
- REQ-CANTRCV-007: The module shall define timing constraints for wakeup validation.
- REQ-CANTRCV-008: The module shall be verifiable via unit tests for mode transitions and wakeup reporting.
