# SRS — CanSM

Module: CanSM
Source: src/CanSM/
Related: docs/SWS_COMPLIANCE_MATRIX.md

Purpose
- Provide CAN state management, including controller mode control and bus-off recovery.

Requirements
- REQ-CANSM-001: The module shall initialize and manage per-network CanSM states deterministically.
- REQ-CANSM-002: The module shall implement bus-off detection and recovery strategy per configuration.
- REQ-CANSM-003: The module shall coordinate mode requests with ComM and CanIf.
- REQ-CANSM-004: The module shall integrate transceiver handling where in scope.
- REQ-CANSM-005: The module shall enforce timers for state transitions and recovery.
- REQ-CANSM-006: The module shall validate parameters and report Det errors.
- REQ-CANSM-007: The module shall define concurrency constraints for main function and callback entry points.
- REQ-CANSM-008: The module shall be verifiable via unit tests for state transitions and timer expiry.
