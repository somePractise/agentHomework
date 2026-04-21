# SRS — Adc

Module: Adc
Source: src/Adc/ and mcal/TC3xx/Adc/
Related: docs/SWS_COMPLIANCE_MATRIX.md

Purpose
- Provide ADC group-based conversions and notifications for the declared profile.

Requirements
- REQ-ADC-001: The module shall initialize using generated configuration and reject invalid configuration pointers.
- REQ-ADC-002: The module shall support starting a group conversion and reporting conversion status.
- REQ-ADC-003: The module shall provide readout of conversion results with defined buffer ownership rules.
- REQ-ADC-004: The module shall support notification callbacks for completed conversions (if enabled in configuration).
- REQ-ADC-005: The module shall report detected development errors via Det according to configured policy.
- REQ-ADC-006: The module shall define timing constraints for conversion triggering and result availability.
- REQ-ADC-007: The module shall be re-entrant or explicitly document non-reentrancy for each API.
- REQ-ADC-008: The module shall provide unit-testable host behavior using mocks where hardware is unavailable.

Acceptance criteria
- Unit tests exist and map to SWUT for init, start conversion, read results, and invalid-parameter handling.

Traceability
- SWS refs: to be enumerated per profile.
