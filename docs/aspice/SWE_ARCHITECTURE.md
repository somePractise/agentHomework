# Software Architecture (SWE.2)

## Layering
- Application Layer: App (demo logic)
- RTE: Rte (signal wrappers)
- BSW Services: EcuM, BswM, Det, ComM, CanSM
- Communication: Com, PduR, CanIf
- MCAL: Can, Port, Mcu, Dio, Adc, Pwm, Dma

## Key Interfaces
- Rte_Write_* -> Com_SendSignal
- Rte_Read_* <- Com_ReceiveSignal
- PduR_Transmit -> CanIf_Transmit -> Can_Write
- CanIf_RxIndication -> PduR_CanIfRxIndication -> Com_RxIndication

## Initialization Order (MVP)
1. Mcu_Init
2. Port_Init
3. Can_Init
4. Dio/Adc/Pwm/Dma Init
5. Det_Init
6. BswM_Init
7. CanSM_Init
8. CanIf_Init
9. PduR_Init
10. Com_Init
11. Rte_Init
12. App_Init

## Runtime Mode Management
- ComM requests full communication
- CanSM starts controller and sets CanIf PDU mode online
- EcuM handles shutdown and sleep entry
