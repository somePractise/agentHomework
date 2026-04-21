# SRS — CryIf

Module: CryIf
Source: src/CryIf/
Related: docs/SWS_COMPLIANCE_MATRIX.md

Purpose
- Provide cryptographic interface routing between upper layers and Crypto drivers.

Requirements
- REQ-CRYIF-001: The module shall initialize job routing configuration deterministically.
- REQ-CRYIF-002: The module shall route crypto jobs to the configured driver(s) according to job configuration.
- REQ-CRYIF-003: The module shall define synchronous/asynchronous execution behavior in scope.
- REQ-CRYIF-004: The module shall provide deterministic error codes and job status reporting.
- REQ-CRYIF-005: The module shall validate parameters and report Det errors.
- REQ-CRYIF-006: The module shall define buffer ownership rules for job data.
- REQ-CRYIF-007: The module shall define concurrency constraints for job submission and completion.
- REQ-CRYIF-008: The module shall be verifiable via unit tests for routing and error paths.
