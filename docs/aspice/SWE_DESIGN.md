# Software Detailed Design (SWE.3)

## Communication Path
- App publishes data via Rte_Write_TempC/Vbatt/Tick/Flags
- Rte_MainFunctionTx sends Com signals and triggers PduR
- PduR routes to CanIf and Can MCAL
- Can MCAL transmits via MO1, Can_IsrHandler confirms

## Reception Path
- Can_IsrHandler receives via MO0
- CanIf_RxIndication routes to PduR
- Com_RxIndication updates PDU buffer
- Rte_MainFunctionRx reads LedCommand/SleepReq for App

## Task Scheduling
- Core 0: EcuM init, BswM, WdgM
- Core 1: CanSM, ComTx, ComRx
- Core 2: Adc trigger, Pwm update, App logic

## CAN-FD Handling
- DLC mapping uses Can_LengthToDlc and Can_DlcToLength
- Data phase timing configured via NFCR register fields

## Error Handling
- Det_ReportError used for parameter validation
- Can error state query uses ECR and NSR flags
