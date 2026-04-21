# SRS — CanTp

Module: CanTp
Source: src/CanTp/
Related: docs/SWS_COMPLIANCE_MATRIX.md

Purpose
- Provide ISO-TP segmentation and reassembly services with defined timing and buffer rules.

Requirements
- REQ-CANTP-001: The module shall support segmented transmit and receive flows for the configured addressing mode.
- REQ-CANTP-002: The module shall enforce configured timing parameters for all protocol phases.
- REQ-CANTP-003: The module shall define and enforce buffer ownership and copy semantics with PduR.
- REQ-CANTP-004: The module shall define and implement flow control behavior in scope.
- REQ-CANTP-005: The module shall support the configured number of channels deterministically.
- REQ-CANTP-006: The module shall validate parameters and report Det errors.
- REQ-CANTP-007: The module shall define concurrency constraints for main function and Rx indications.
- REQ-CANTP-008: The module shall be verifiable via unit tests for SF/FF/CF/FC flows and error recovery.
