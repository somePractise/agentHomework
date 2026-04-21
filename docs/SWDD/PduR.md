# SWDD — PduR (detailed design)

Scope
- Detailed design for Pdu Router in `src/PduR/`.

Data types & headers
- Routing table layout, buffer descriptors, TP state machines.

Function signatures (placeholders)
- Std_ReturnType PduR_RouteTransmit(PduIdType id, const PduInfoType* info);

Design notes
- Routing algorithm, buffering strategy, concurrency considerations.

Testing pointers
- Unit tests: docs/SWUT/PduR.md

Traceability
- SRS requirement references:
  - REQ-PDUR-001
  - REQ-PDUR-002
  - REQ-PDUR-003
  - REQ-PDUR-004
  - REQ-PDUR-005
  - REQ-PDUR-006
  - REQ-PDUR-007
  - REQ-PDUR-008
