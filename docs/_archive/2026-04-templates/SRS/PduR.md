# SRS — PduR

Module: PduR
Source: src/PduR/
Related: docs/SWS_COMPLIANCE_MATRIX.md

Purpose
- Route PDUs between COM/transport/protocol modules with defined buffering and ownership rules.

Requirements
- REQ-PDUR-001: The module shall route PDUs according to generated configuration deterministically.
- REQ-PDUR-002: The module shall validate PDU IDs and lengths and return deterministic error codes.
- REQ-PDUR-003: The module shall deliver Rx indications to the configured destination modules.
- REQ-PDUR-004: The module shall provide Tx confirmation routing to the configured source modules.
- REQ-PDUR-005: The module shall support transport protocol routing (Tp) behavior in scope with defined buffer ownership.
- REQ-PDUR-006: The module shall define and enforce concurrency constraints for main functions vs indication callbacks.
- REQ-PDUR-007: The module shall validate parameters and report Det errors when enabled.
- REQ-PDUR-008: The module shall be verifiable via unit tests for routing tables, error paths, and Tp buffer behavior.

