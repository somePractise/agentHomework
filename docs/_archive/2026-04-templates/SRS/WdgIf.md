# SRS — WdgIf

Module: WdgIf
Source: src/WdgIf/
Related: docs/SWS_COMPLIANCE_MATRIX.md

Purpose
- Provide watchdog interface services for watchdog drivers and supervisors.

Requirements
- REQ-WDGIF-001: The module shall initialize watchdog devices according to configuration.
- REQ-WDGIF-002: The module shall provide set/get mode APIs with deterministic behavior.
- REQ-WDGIF-003: The module shall provide trigger service behavior with defined timing constraints.
- REQ-WDGIF-004: The module shall define behavior when no hardware watchdog is present.
- REQ-WDGIF-005: The module shall validate parameters and report Det errors.
- REQ-WDGIF-006: The module shall define concurrency constraints.
- REQ-WDGIF-007: The module shall be verifiable via unit tests for mode/trigger logic.
- REQ-WDGIF-008: The module shall provide traceability to SWAD/SWDD and SWUT.
