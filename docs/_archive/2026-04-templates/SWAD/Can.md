# SWAD — Can

Overview
- CAN driver component diagram and interactions with CanIf/MCAL.

Architecture placeholders
- Components: Controller, Hardware Abstraction, Interrupt Handler, Buffers.
- Runtime interactions: Tx path, Rx path, error handling and wakeup.

Key interfaces
- `Can_Init()`, `Can_DeInit()`, `Can_Write()`, ISR entry points.

Source pointers
- Implementation: src/Can/
- Config: generated/Can/

Next steps: add sequence diagrams, resource constraints, and mapping to SWDD and tests.

Traceability
- SRS requirement references:
  - REQ-CAN-001
  - REQ-CAN-002
  - REQ-CAN-003
  - REQ-CAN-004
  - REQ-CAN-005
  - REQ-CAN-006
  - REQ-CAN-007
  - REQ-CAN-008
