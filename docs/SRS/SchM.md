# SRS — SchM

Module: SchM
Source: src/SchM/
Related: docs/SWS_COMPLIANCE_MATRIX.md

Purpose
- Provide exclusive area and scheduling integration required by BSW modules.

Requirements
- REQ-SCHM-001: The module shall implement exclusive areas for in-scope modules.
- REQ-SCHM-002: The module shall define HOST vs TARGET exclusive area strategy.
- REQ-SCHM-003: The module shall define nesting and reentrancy rules for exclusive areas.
- REQ-SCHM-004: The module shall define concurrency constraints and lock ordering policy.
- REQ-SCHM-005: The module shall ensure deterministic behavior for critical sections.
- REQ-SCHM-006: The module shall be verifiable on host via unit tests or analysis.
- REQ-SCHM-007: The module shall define interactions with Os resources.
- REQ-SCHM-008: The module shall provide traceability links to SWAD/SWDD and SWUT.
