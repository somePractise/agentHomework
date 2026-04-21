# SRS — WdgM

Module: WdgM
Source: src/WdgM/
Related: docs/SWS_COMPLIANCE_MATRIX.md

Purpose
- Provide watchdog supervision and reaction handling within declared scope.

Requirements
- REQ-WDGM-001: The module shall initialize supervised entities according to configuration.
- REQ-WDGM-002: The module shall implement alive supervision behavior for supervised entities.
- REQ-WDGM-003: The module shall define checkpoint/deadline supervision scope and behavior.
- REQ-WDGM-004: The module shall implement failure reactions as declared by the profile.
- REQ-WDGM-005: The module shall integrate with WdgIf for trigger behavior.
- REQ-WDGM-006: The module shall validate parameters and report Det errors.
- REQ-WDGM-007: The module shall define concurrency constraints.
- REQ-WDGM-008: The module shall be verifiable via unit tests for supervision logic and failure paths.
