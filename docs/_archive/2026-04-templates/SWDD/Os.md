# SWDD — Os (detailed design)

Scope
- Detailed design for OS scheduler, resources and alarms in `src/Os/`.

Data types & headers
- Task control blocks, alarm descriptors, resource tables.

Function signatures (placeholders)
- void Os_Start(void);
- StatusType ActivateTask(TaskType taskId);

Design notes
- Scheduling policy, ISR-to-task conventions, priority and resource handling.

Testing pointers
- Concurrency tests: docs/SWUT/Os.md

Traceability
- SRS requirement references:
  - REQ-OS-001
  - REQ-OS-002
  - REQ-OS-003
  - REQ-OS-004
  - REQ-OS-005
  - REQ-OS-006
  - REQ-OS-007
  - REQ-OS-008
