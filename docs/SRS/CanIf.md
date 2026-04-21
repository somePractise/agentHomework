# SRS — CanIf

Module: CanIf
Source: src/CanIf/
Related: docs/SWS_COMPLIANCE_MATRIX.md

Purpose
- Provide CAN Interface services between upper layers (Com/PduR/Nm) and the CAN driver.

Requirements
- REQ-CANIF-001: The module shall initialize using generated configuration and set initial controller and PDU modes deterministically.
- REQ-CANIF-002: The module shall transmit PDUs through Can with deterministic return codes and confirmation handling.
- REQ-CANIF-003: The module shall deliver received PDUs to configured upper-layer indications.
- REQ-CANIF-004: The module shall enforce controller mode gating and PDU mode gating per configuration.
- REQ-CANIF-005: The module shall integrate with CanTrcv for transceiver mode and wakeup indications.
- REQ-CANIF-006: The module shall validate parameters and report Det errors.
- REQ-CANIF-007: The module shall define concurrency rules for callbacks and main functions.
- REQ-CANIF-008: The module shall be verifiable via host unit tests using CAN mocks.
