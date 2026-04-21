# TIC-WP-420 Software Architecture Description (SWAD)

## Scope
Architecture for the AUTOSAR Classic demo stack (CAN, IO, OS, RTE) on TC377.

## Architectural overview
- Application Layer: App (demo logic)
- RTE: Rte (signal wrappers)
- BSW Services: EcuM, BswM, Det, ComM, CanSM
- Communication Stack: Com, PduR, CanIf
- MCAL: Can, Port, Mcu, Dio, Adc, Pwm, Dma
- OS: cooperative multicore scheduler

## Key interfaces
- Rte_Write_* -> Com_SendSignal
- Rte_Read_* <- Com_ReceiveSignal
- PduR_Transmit -> CanIf_Transmit -> Can_Write
- CanIf_RxIndication -> PduR_CanIfRxIndication -> Com_RxIndication

## Initialization sequence (demo profile)
1. Mcu_Init
2. Port_Init
3. Can_Init
4. Dio_Init / Adc_Init / Pwm_Init / Dma_Init
5. Det_Init
6. BswM_Init
7. CanSM_Init
8. CanIf_Init
9. PduR_Init
10. Com_Init
11. Rte_Init
12. App_Init

## Task allocation (3 cores)
- Core 0: EcuM_Init, BswM_Main, WdgM_Main
- Core 1: CanSM_Main, ComTx_Main, ComRx_Main
- Core 2: Adc_Main, Pwm_Main, App_Main

## Configuration architecture
- Inputs: `config/modules/*.arxml`
- Generator: `tools/generate_config.py`
- Outputs: `generated/<Module>/*_Cfg.h` and `generated/<Module>/*_Cfg.c`

## Constraints
- Single CAN network in demo profile.
- CAN FD capable MCAL.
- No NVM, no security stack in this profile.

## Requirement allocation (examples)
| SW requirement | Component(s) |
|---|---|
| SWRS-ECUM-002 | EcuM + MCAL init sequence |
| SWRS-CANIF-001 | CanIf + MCAL Can |
| SWRS-COM-001 | Com + PduR + CanIf |
| SWRS-OS-001 | Os + generated Os_Cfg |

## References
- docs/09_multicore_task_mapping.md
- docs/SWS_COMPLIANCE_MATRIX.md
