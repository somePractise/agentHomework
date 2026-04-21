# SRS — Nm

Module: Nm
Source: src/Nm/
Related: docs/SWS_COMPLIANCE_MATRIX.md

Purpose
- Provide network management coordination and abstract the NM implementation.

Requirements
- REQ-NM-001: The module shall provide network request and release APIs with deterministic behavior.
- REQ-NM-002: The module shall track NM state and provide state query APIs.
- REQ-NM-003: The module shall coordinate with CanNm and ComM according to the configured profile.
- REQ-NM-004: The module shall handle wakeup indications and propagate them according to policy.
- REQ-NM-005: The module shall validate parameters and report Det errors.
- REQ-NM-006: The module shall define concurrency constraints for main function and indications.
- REQ-NM-007: The module shall define timing constraints relevant to network request/release.
- REQ-NM-008: The module shall be verifiable via unit tests for state tracking and request behavior.
