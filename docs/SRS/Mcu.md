# SRS — Mcu

Module: Mcu
Source: src/Mcu/ and mcal/TC3xx/Mcu/
Related: docs/SWS_COMPLIANCE_MATRIX.md

Purpose
- Provide MCU clock/mode/reset services within declared product scope.

Requirements
- REQ-MCU-001: The module shall initialize MCU clocks per configuration deterministically.
- REQ-MCU-002: The module shall support mode switching per declared modes and restrictions.
- REQ-MCU-003: The module shall provide reset reason and state reporting as declared.
- REQ-MCU-004: The module shall validate parameters and report Det errors.
- REQ-MCU-005: The module shall define safety constraints for forbidden mode transitions.
- REQ-MCU-006: The module shall define timing constraints for clock and mode changes.
- REQ-MCU-007: The module shall define concurrency constraints.
- REQ-MCU-008: The module shall be verifiable via unit tests for configuration validation and host behavior.
