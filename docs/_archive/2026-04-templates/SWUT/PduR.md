# SWUT — PduR (unit test plan)

Test scope
- Routing tests, TP segmentation/reassembly, buffer boundary checks.

Test cases (placeholders)
- TC-PDUR-001: RouteTx valid PDU -> verify routed to correct lower layer.
- TC-PDUR-002: TP segmentation -> verify sequence of PDUs reassembled correctly.

Automation notes
- Add tests under tests/unit/PduR/ with stub lower layers.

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

REQ-linked Test Cases
- Each requirement has at least one explicit TC entry.

- TC-PDUR-001: Verify REQ-PDUR-001 behavior.
- TC-PDUR-002: Verify REQ-PDUR-002 behavior.
- TC-PDUR-003: Verify REQ-PDUR-003 behavior.
- TC-PDUR-004: Verify REQ-PDUR-004 behavior.
- TC-PDUR-005: Verify REQ-PDUR-005 behavior.
- TC-PDUR-006: Verify REQ-PDUR-006 behavior.
- TC-PDUR-007: Verify REQ-PDUR-007 behavior.
- TC-PDUR-008: Verify REQ-PDUR-008 behavior.
