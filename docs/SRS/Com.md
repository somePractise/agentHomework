# SRS — Com

Module: Com
Source: src/Com/
Related: docs/SWS_COMPLIANCE_MATRIX.md

Purpose
- Provide AUTOSAR COM services for signal processing and I-PDU handling within the declared product scope.

Requirements
- REQ-COM-001: The module shall initialize using generated configuration and provide deterministic init behavior.
- REQ-COM-002: The module shall support packing and unpacking of configured signals into I-PDUs with defined endianness and bit-level behavior.
- REQ-COM-003: The module shall support periodic transmission of configured I-PDUs with defined scheduling jitter bounds.
- REQ-COM-004: The module shall support reception processing including deadline monitoring where configured.
- REQ-COM-005: The module shall support Tx confirmation handling and configured timeout actions.
- REQ-COM-006: The module shall validate inputs and report development errors via Det.
- REQ-COM-007: The module shall define concurrency rules for read/write APIs and main functions.
- REQ-COM-008: The module shall be unit-testable on host for encoding/decoding and timing-related logic.

Acceptance criteria
- SWUT provides unit tests for signal encode/decode, periodic scheduling, Rx deadline behavior, and Det error paths.

Traceability
- Trace links captured in `evidence/03_Requirements_Architecture/TRACEABILITY_MATRIX.csv`.
