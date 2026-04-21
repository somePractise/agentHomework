# TIC-WP-430 Software Detailed Design (SDD)

## Scope
Detailed design notes for core modules in the demo profile.

## EcuM
- Maintains state machine for STARTUP -> RUN -> POST_RUN -> SHUTDOWN.
- StartupOne/Two/Three are executed sequentially by Task_EcuM_Init.
- Uses BswM to request communication mode and Mcu_SetMode for sleep.

## BswM
- Tracks requested/current modes per network.
- Action path currently routes to CanSM (mode requests).
- Future: rule table and action list execution.

## CanSM
- Stores network mode and state.
- RequestComMode changes CanIf controller and PDU modes.
- Bus-off recovery uses timer counters with limited attempts.

## CanIf
- Transmit path validates PDU ID, controller mode, and DLC.
- Rx indication matches CAN ID to PDU config and routes via PduR.
- Supports dynamic Tx CAN IDs.

## PduR
- Routes Com PDUs to CanIf and routes Rx to Com based on routing table.
- Uses generated routing paths with fixed indices.

## Com
- Signal buffer holds current values per signal ID.
- Tx: pack signal data into PDU buffer, mark pending, MainFunctionTx calls PduR_Transmit.
- Rx: Com_RxIndication updates PDU buffer and signal buffers.

## ComM
- Tracks per-network mode and forwards requests to CanSM and Nm.
- Simplified arbitration for demo profile.

## OS
- Cooperative scheduler per core; selects highest priority ready task.
- Event APIs supported for extended tasks.
- Alarms and counters increment via Os_ProcessCounters.

## RTE
- Rte_Write_* wraps Com_SendSignal.
- Rte_Read_* wraps Com_ReceiveSignal.

## MCAL (demo behavior)
- Can: basic Tx/Rx + FD DLC mapping, MO0/MO1 usage.
- Adc: group conversion fills result buffer; simulated values when HW disabled.
- Pwm: duty cycle update with either HW or software PWM path.
- Dma: memcpy-based transfer for demo.

## Error handling
- Det_ReportError called on parameter validation failures.

## Concurrency notes
- BswM, CanSM, ComTx, ComRx run on separate cores.
- Shared buffers in Com and PduR are accessed without OS resource locking in demo profile.

## References
- src/EcuM/EcuM.c
- src/CanIf/CanIf.c
- src/Com/Com.c
- src/Os/Os.c
- mcal/TC3xx/*
