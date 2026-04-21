# SWDD — Com (detailed design)

Scope
- Detailed design for COM module in `src/Com/`.

Data types & headers
- Signal descriptors, PDU descriptors, and generated Com_Cfg.h.

Function signatures (placeholders)
- Std_ReturnType Com_SendSignal(SignalIdType id, const void* data);
- Std_ReturnType Com_ReceiveSignal(SignalIdType id, void* outData);

Design notes
- Packing algorithms, endianness handling, scheduler interaction with PduR.

Testing pointers
- Unit test stubs: docs/SWUT/Com.md

Traceability
- SRS requirement references:
  - REQ-COM-001
  - REQ-COM-002
  - REQ-COM-003
  - REQ-COM-004
  - REQ-COM-005
  - REQ-COM-006
  - REQ-COM-007
  - REQ-COM-008
