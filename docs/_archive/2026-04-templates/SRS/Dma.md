# SRS — Dma

Module: Dma
Source: src/Dma/ and mcal/TC3xx/Dma/
Related: docs/SWS_COMPLIANCE_MATRIX.md

Purpose
- Provide DMA transfer services and completion notifications within declared scope.

Requirements
- REQ-DMA-001: The module shall initialize DMA channels according to configuration.
- REQ-DMA-002: The module shall start transfers and provide completion indication as declared.
- REQ-DMA-003: The module shall define behavior for unsupported transfer modes.
- REQ-DMA-004: The module shall validate parameters and report Det errors.
- REQ-DMA-005: The module shall define concurrency constraints and channel ownership rules.
- REQ-DMA-006: The module shall define timing constraints for completion indication.
- REQ-DMA-007: The module shall provide host-testable behavior via fallback implementation or mocks.
- REQ-DMA-008: The module shall be verifiable via unit tests for start/complete/error paths.
