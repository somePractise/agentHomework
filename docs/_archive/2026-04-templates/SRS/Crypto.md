# SRS — Crypto

Module: Crypto
Source: src/Crypto/
Related: docs/SWS_COMPLIANCE_MATRIX.md

Purpose
- Provide cryptographic primitives and driver behavior required by the product scope.

Requirements
- REQ-CRYPTO-001: The module shall implement the configured primitive set (enumerated in design) with deterministic behavior.
- REQ-CRYPTO-002: The module shall define key handling and key storage assumptions for the product.
- REQ-CRYPTO-003: The module shall define and implement synchronous/asynchronous job behavior in scope.
- REQ-CRYPTO-004: The module shall validate parameters and report Det errors.
- REQ-CRYPTO-005: The module shall define behavior for RNG and entropy sources if applicable.
- REQ-CRYPTO-006: The module shall define memory and timing constraints for cryptographic operations.
- REQ-CRYPTO-007: The module shall define concurrency constraints for job processing.
- REQ-CRYPTO-008: The module shall be verifiable via unit tests for supported primitives and error paths.
