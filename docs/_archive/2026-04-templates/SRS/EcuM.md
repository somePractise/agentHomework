# SRS — EcuM

Module: EcuM
Source: src/EcuM/
Related: docs/SWS_COMPLIANCE_MATRIX.md

Purpose
- Provide ECU lifecycle management: startup sequences, RUN/POST-RUN management, shutdown, sleep, and wakeup validation.

Requirements
- REQ-ECUM-001: The module shall initialize and perform startup sequencing with a documented init order and callout policy.
- REQ-ECUM-002: The module shall manage ECU states and provide deterministic state query APIs.
- REQ-ECUM-003: The module shall manage RUN/POST-RUN requests including requester tracking within the declared profile.
- REQ-ECUM-004: The module shall perform shutdown sequences with defined interactions to BswM, CanSM/ComM, and Os.
- REQ-ECUM-005: The module shall implement wakeup source detection and validation policy and report wakeup events.
- REQ-ECUM-006: The module shall report development errors via Det for invalid usage and invalid state transitions.
- REQ-ECUM-007: The module shall define concurrency rules for APIs callable from tasks vs ISRs.
- REQ-ECUM-008: The module shall be verifiable via host unit tests for state logic and via target integration tests for wake/sleep.

Acceptance criteria
- SWUT contains unit tests for state transitions, request handling, shutdown path, and error handling.

Traceability
- Trace links stored in `evidence/03_Requirements_Architecture/TRACEABILITY_MATRIX.csv`.
