# Software Detailed Design - CanNm

Module: CanNm

Purpose
- Provide network management functions for CAN networks (skeleton).

Interfaces
- `CanNm_Init()` - initialize module
- `CanNm_DeInit()` - de-initialize module
- `CanNm_SetMode(mode)` - set module mode

Responsibilities
- Manage module mode and provide initialization/de-initialization hooks.

Design
- Module maintains an internal `CanNm_ModeType` state.
- Public API is minimal; detailed behavior to be implemented per AUTOSAR spec.

Non-functional Requirements
- Minimal footprint for MCAL integration.

Known Limitations
- This document is a skeleton; timing, error detection, and interaction with CAN drivers are not implemented.
