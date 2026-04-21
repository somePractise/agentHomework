# SRS — CanNm

Module: CanNm
Source: src/CanNm/
Related: docs/SWS_COMPLIANCE_MATRIX.md

Purpose
- Provide CAN network management behavior for the configured networks.

Requirements
- REQ-CANNM-001: The module shall initialize and enter its initial NM state deterministically.
- REQ-CANNM-002: The module shall implement the configured NM state machine and timers for all states in scope.
- REQ-CANNM-003: The module shall transmit NM PDUs and process received NM PDUs according to configured format.
- REQ-CANNM-004: The module shall coordinate with Nm and ComM for network request/release behavior.
- REQ-CANNM-005: The module shall handle bus-sleep and wakeup transitions per configured policy.
- REQ-CANNM-006: The module shall report Det errors for invalid parameters and invalid state transitions.
- REQ-CANNM-007: The module shall define concurrency constraints for main function vs Rx indications.
- REQ-CANNM-008: The module shall be verifiable via unit tests for state transitions and timeout handling.
