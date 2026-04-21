# Software Unit Test Plan (SWE.4, TIC)

## Scope
Unit tests for Com, PduR, CanIf, Rte, and MCAL drivers (Port/Pwm).

## Unit Test Cases
- UT-COM-001: Com_SendSignal packs data to PDU buffer
- UT-COM-002: Com_RxIndication unpacks signals
- UT-COM-003: Com_MainFunctionRx reports deadline timeout
- UT-PDUR-001: PduR_Transmit routes to CanIf
- UT-CANIF-001: Pdu mode gating blocks transmit
- UT-CANIF-002: Transceiver mode and wakeup API paths
- UT-CAN-001: DLC mapping functions for 0..64 bytes
- UT-CAN-002: Error state detection from ECR values
- UT-RTE-001: Rte initializes buffers and read defaults
- UT-RTE-002: Rte write before init returns error
- UT-MCAL-PORT-001: Port_SetPinDirection updates OMR bits
- UT-MCAL-PWM-001: Pwm_GetOutputState reflects duty cycle

## Negative Tests
- Null pointer handling for API calls
- Invalid IDs return E_NOT_OK

## Evidence
- tests/unit/test_com_pdur.c
- tests/unit/test_canif.c
- tests/unit/test_rte.c
- tests/unit/test_mcal_port.c
- tests/unit/test_mcal_pwm.c
- evidence/04_Implementation_Verification/TIC-WP-440_UTS.md
- evidence/04_Implementation_Verification/TIC-WP-445_UTR.md
