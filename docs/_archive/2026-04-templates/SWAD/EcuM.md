# SWAD — EcuM

Overview
- ECU Manager architecture: startup/shutdown sequencing, wakeup handling and coordination with BSW.

Architecture placeholders
- Components: Boot Sequence Executor, Wakeup Validator, State Manager, Notifications to BswM/ComM.

Key interfaces
- EcuM_Init(), EcuM_Shutdown(), EcuM_CheckWakeup(), EcuM_SetState().

Source pointers
- Implementation: src/EcuM/

Traceability
- SRS requirement references:
  - REQ-ECUM-001
  - REQ-ECUM-002
  - REQ-ECUM-003
  - REQ-ECUM-004
  - REQ-ECUM-005
  - REQ-ECUM-006
  - REQ-ECUM-007
  - REQ-ECUM-008
