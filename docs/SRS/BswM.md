# SRS — BswM

Module: BswM
Source: src/BswM/
Related: docs/SWS_COMPLIANCE_MATRIX.md

Purpose
- Provide mode management and rule-based action dispatch for BSW modules.

Requirements
- REQ-BSWM-001: The module shall initialize from generated configuration and expose deterministic init/shutdown behavior.
- REQ-BSWM-002: The module shall evaluate configured rules deterministically and request modes for dependent modules.
- REQ-BSWM-003: The module shall define rule priority and tie-breaking behavior.
- REQ-BSWM-004: The module shall define supported action types and their execution order.
- REQ-BSWM-005: The module shall validate inputs and report Det errors for invalid API usage.
- REQ-BSWM-006: The module shall define concurrency rules for rule evaluation and action execution.
- REQ-BSWM-007: The module shall provide a testable interface for verifying rule outcomes on host.
- REQ-BSWM-008: The module shall provide traceability links to SWAD/SWDD and SWUT test cases.

Acceptance criteria
- SWUT includes tests for rule evaluation, priority resolution, and error paths.
