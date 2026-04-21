# Multicore Task Mapping (TC377)

This project uses AUTOSAR OS-style task mapping across 3 cores. The current mapping is implemented in `src/Os/Os_Cfg.c` and the task entry points are in `src/Os/Os_Tasks.c`.

## Core 0 (System Services)
- Task_EcuM_Init (period 1 tick, priority 5): one-time init of EcuM and startup sequence.
- Task_BswM_Main (period 10 ticks, priority 4): BswM rules.
- Task_WdgM_Main (period 50 ticks, priority 3): watchdog servicing.

## Core 1 (BSW Communication)
- Task_CanSM_Main (period 5 ticks, priority 4): CAN state management.
- Task_ComTx_Main (period 10 ticks, priority 3): ComTx + PduR/CanIf transmit path.
- Task_ComRx_Main (period 10 ticks, priority 3): ComRx processing.

## Core 2 (ASW / Demo)
- Task_Adc_Main (period 5 ticks, priority 3): ADC conversion trigger.
- Task_Pwm_Main (period 5 ticks, priority 2): PWM update.
- Task_App_Main (period 10 ticks, priority 1): demo application logic.

## Inter-core Data
- RTE buffers for sensor/command exchange use a spinlock from `src/Os/Os_Spinlock.c`.
- OS task/event state uses spinlocks for multicore-safe activation and event signaling.
