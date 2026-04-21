# SWDD — CanIf (CAN Interface)

## Overview
Minimal Software Detailed Design (SWDD) for the CanIf module. Extend this document with sequence diagrams, data models and traceability to requirements.

## Responsibilities
- Provide CAN interface APIs: initialization, controller mode, PDU transmit/receive, transceiver control and wakeup checks.
- Route Rx/Tx PDUs to/from PduR and the MCAL CAN driver.
- Support dynamic Tx ID overrides and PDU mode gating.
- Report Det errors for invalid parameters where configured.

## Public Interfaces
See `src/CanIf/CanIf.h` for function prototypes. Key APIs:
- `CanIf_Init(const CanIf_ConfigType* ConfigPtr)`
- `CanIf_Transmit(PduIdType TxPduId, const PduInfoType* PduInfoPtr)`
- `CanIf_RxIndication(Can_HwHandleType Hrh, const Can_HwType* Mailbox)`
- `CanIf_TxConfirmation(PduIdType CanTxPduId)`
- `CanIf_SetControllerMode(uint8 ControllerId, CanIf_ControllerModeType ControllerMode)`
- `CanIf_SetPduMode(uint8 ControllerId, CanIf_PduModeType PduMode)`
- `CanIf_SetTrcvMode(uint8 TransceiverId, CanTrcv_TrcvModeType TransceiverMode)`
- `CanIf_CheckWakeup(uint8 TransceiverId)`

## Design Notes
- PDU mapping is generated into `generated/CanIf/CanIf_Cfg.h` and `generated/CanIf/CanIf_Cfg.c`.
- Unit tests exercise PDU gating, dynamic Tx ID and routing to `PduR` and `Can` stubs.

## Test Mapping
- Unit tests: `tests/unit/test_canif.c` → maps to SWUT test cases listed in docs/SWUT/CanIf.md

## TODO
- Add sequence diagrams for transmit and receive paths.
- Add traceability matrix mapping to system requirements and SWUT test cases.

Traceability
- SRS requirement references:
  - REQ-CANIF-001
  - REQ-CANIF-002
  - REQ-CANIF-003
  - REQ-CANIF-004
  - REQ-CANIF-005
  - REQ-CANIF-006
  - REQ-CANIF-007
  - REQ-CANIF-008
