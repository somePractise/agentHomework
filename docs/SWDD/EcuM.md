# SWDD — EcuM (detailed design)

Scope
- Detailed design for ECU Manager sequencing and wakeup handling in `src/EcuM/`.

Data types & headers
- Boot sequence tables, state machine definitions, EcuM_Cfg.h references.

Function signatures (placeholders)
- void EcuM_Init(void);
- void EcuM_Shutdown(void);

Design notes
- Ordered initialization, interaction with BswM and ComM, wakeup validation flows.

Testing pointers
- Boot/shutdown tests: docs/SWUT/EcuM.md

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
