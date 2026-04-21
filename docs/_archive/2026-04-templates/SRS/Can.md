# SRS — Can

Module: Can
Source: src/Can/ and mcal/TC3xx/Can/
Related: docs/SWS_COMPLIANCE_MATRIX.md

Purpose
- Provide AUTOSAR CAN Driver services to CanIf, including controller mode control, Tx/Rx handling, and wakeup/bus-off notifications within the declared product scope.

Requirements
- REQ-CAN-001: The module shall initialize CAN controller resources using generated configuration and a deterministic init sequence.
- REQ-CAN-002: The module shall provide `Can_Write` behavior with defined return codes, buffering policy, and Tx confirmation behavior.
- REQ-CAN-003: The module shall support controller mode transitions (START/STOP/SLEEP) with defined preconditions and postconditions.
- REQ-CAN-004: The module shall provide Rx indication and filtering behavior consistent with the configured acceptance rules.
- REQ-CAN-005: The module shall provide bus-off detection and recovery hooks as required by CanSM integration.
- REQ-CAN-006: The module shall report development errors via Det for invalid parameters and invalid state transitions.
- REQ-CAN-007: The module shall define ISR vs task context rules for each API and callback.
- REQ-CAN-008: The module shall provide host-testable behavior using mocks where hardware access is not available.

Acceptance criteria
- SWUT defines unit tests for init, mode transitions, transmit, error handling, and callback dispatch.

Traceability
- SWS references and design/test mapping maintained in the traceability matrix under `evidence/03_Requirements_Architecture/`.
