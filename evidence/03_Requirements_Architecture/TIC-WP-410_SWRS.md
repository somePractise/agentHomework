# TIC-WP-410 Software Requirements Specification (SWRS)

## Scope
Software requirements for the AUTOSAR Classic stack and demo application.
The AUTOSAR CP R24-11 SWS modules are treated as system-level requirements.

## System-level inputs (AUTOSAR SWS as SYS spec)
- AUTOSAR CP R24-11 SWS: EcuM, BswM, CanSM, CanIf, PduR, Com, ComM, Det, Os, Rte.
- AUTOSAR MCAL SWS: Can, Port, Mcu, Dio, Adc, Pwm, Dma.
- TriBoard TC377 manual for pin/board constraints.

## Assumptions and tailoring
- Demo profile: single CAN network, CAN FD capable, no LIN/Ethernet/DoIP.
- No NVM stack, no security stack, cooperative OS (no timing protection).
- Generator-driven configuration from `config/modules/*.arxml`.

## Requirements

| ID | Requirement | Source (AUTOSAR SWS module) | Verification | Implementation status |
|---|---|---|---|---|
| SWRS-ECUM-001 | EcuM shall initialize system state and store the configuration pointer. | EcuM | Review | Implemented |
| SWRS-ECUM-002 | EcuM shall perform StartupOne/Two/Three init sequences for configured modules. | EcuM | Review/IT | Partial |
| SWRS-ECUM-003 | EcuM shall request RUN/POST_RUN/SHUTDOWN via BswM/ComM according to state. | EcuM | IT | Partial |
| SWRS-ECUM-004 | EcuM shall manage wakeup sources and enter sleep via Mcu_SetMode. | EcuM | IT | Partial |
| SWRS-BSWM-001 | BswM shall track requested and current modes per network. | BswM | UT | Implemented |
| SWRS-BSWM-002 | BswM shall execute configured rules and action lists for mode arbitration. | BswM | Review/IT | Missing |
| SWRS-BSWM-003 | BswM shall report current state to mode requesters. | BswM | IT | Partial |
| SWRS-CANSM-001 | CanSM shall start/stop CanIf controller based on ComM requests. | CanSM | IT | Partial |
| SWRS-CANSM-002 | CanSM shall handle bus-off recovery per configured timing. | CanSM | IT | Partial |
| SWRS-CANSM-003 | CanSM shall report network state changes to BswM/ComM. | CanSM | IT | Partial |
| SWRS-CANIF-001 | CanIf shall transmit PDUs using configured CAN IDs. | CanIf | UT/IT | Partial |
| SWRS-CANIF-002 | CanIf shall gate Tx/Rx based on controller and PDU modes. | CanIf | UT | Implemented |
| SWRS-CANIF-003 | CanIf shall forward Rx indications and Tx confirmations to PduR. | CanIf | UT/IT | Partial |
| SWRS-CANIF-004 | CanIf shall support dynamic Tx CAN IDs. | CanIf | UT | Implemented |
| SWRS-PDUR-001 | PduR shall route Com PDUs to CanIf per routing config. | PduR | UT/IT | Implemented |
| SWRS-PDUR-002 | PduR shall route CanIf Rx PDUs to Com per routing config. | PduR | UT/IT | Implemented |
| SWRS-COM-001 | Com shall pack signals into PDUs and request PduR transmit. | Com | UT/IT | Partial |
| SWRS-COM-002 | Com shall unpack received PDUs into signal buffers. | Com | UT/IT | Implemented |
| SWRS-COM-003 | Com shall provide Tx/Rx main functions for pending PDUs. | Com | UT/IT | Partial |
| SWRS-COM-004 | Com shall validate signal length/offset within PDU. | Com | UT | Implemented |
| SWRS-COMM-001 | ComM shall store and report communication mode per network. | ComM | UT | Implemented |
| SWRS-COMM-002 | ComM shall request CanSM modes and coordinate with Nm. | ComM | UT/IT | Partial |
| SWRS-COMM-003 | ComM shall provide GetCurrentComMode for upper layers. | ComM | UT | Implemented |
| SWRS-OS-001 | OS shall schedule configured tasks on three cores. | Os | IT | Implemented |
| SWRS-OS-002 | OS shall provide ActivateTask/TerminateTask APIs. | Os | UT/IT | Implemented |
| SWRS-OS-003 | OS shall support alarms/counters and events for extended tasks. | Os | Review/IT | Partial |
| SWRS-DET-001 | Det shall log errors in a ring buffer of configured size. | Det | UT/Review | Implemented |
| SWRS-DET-002 | Det shall provide version info via Det_GetVersionInfo. | Det | UT/Review | Implemented |
| SWRS-RTE-001 | Rte shall provide read/write APIs for demo signals. | Rte | IT | Implemented |
| SWRS-MCAL-CAN-001 | MCAL Can shall support CAN FD frames up to 64 bytes. | Can | UT/IT | Partial |
| SWRS-MCAL-ADC-001 | MCAL Adc shall provide group conversion and read. | Adc | IT | Partial |
| SWRS-MCAL-PWM-001 | MCAL Pwm shall support duty cycle updates. | Pwm | IT | Partial |
| SWRS-MCAL-DMA-001 | MCAL Dma shall transfer ADC buffer to memory. | Dma | IT | Partial |

## Out of scope
- LIN, Ethernet, DoIP, full Dem, full Nm/CanNm, security stack, NVM stack.
- OS timing protection, memory protection, OS applications.

## Related documents
- docs/SWS_COMPLIANCE_MATRIX.md
- docs/aspice/modules/*.md
