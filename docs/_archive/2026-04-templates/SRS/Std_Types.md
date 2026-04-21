# SRS — Std_Types

Module: Std_Types
Source: src/Std_Types/
Related: docs/SWS_COMPLIANCE_MATRIX.md

Purpose
- Provide standard AUTOSAR types and return codes for the product.

Requirements
- REQ-STDTYPES-001: The module shall define standard integer types with explicit widths.
- REQ-STDTYPES-002: The module shall define Std_ReturnType and standard return codes used across modules.
- REQ-STDTYPES-003: The module shall ensure consistent type definitions across host and target builds.
- REQ-STDTYPES-004: The module shall define boolean and standard macro conventions used by BSW.
- REQ-STDTYPES-005: The module shall define pointer macros and NULL_PTR conventions consistently.
- REQ-STDTYPES-006: The module shall define compiler abstraction policy where required.
- REQ-STDTYPES-007: The module shall be verifiable via compile-time checks for type sizes.
- REQ-STDTYPES-008: The module shall provide traceability to AUTOSAR type definitions relevant to the profile.
