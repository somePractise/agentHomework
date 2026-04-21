# CanTp — Software Design Description (template)

Module: CanTp

Purpose: Transport protocol over CAN for segmented PDUs (draft).

Responsibilities:
- Fragmentation/reassembly
- Flow control
- Upper layer Pdu routing

APIs:
- CanTp_Init(const CanTp_ConfigType* config)
- CanTp_Transmit(PduIdType id, const PduInfoType* pduInfo)

Notes: Fill AUTOSAR SWS references and state-machine diagrams.

Traceability
- SRS requirement references:
  - REQ-CANTP-001
  - REQ-CANTP-002
  - REQ-CANTP-003
  - REQ-CANTP-004
  - REQ-CANTP-005
  - REQ-CANTP-006
  - REQ-CANTP-007
  - REQ-CANTP-008
