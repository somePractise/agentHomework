# Software Integration Test Plan (SWE.5)

## Scope
Integration tests for BSW communication stack and MCAL interactions.

## Integration Scenarios
- IT-COM-001: App -> Rte -> Com -> PduR -> CanIf -> Can transmit on CAN0
- IT-COM-002: CAN0 receive -> CanIf -> PduR -> Com -> Rte -> App
- IT-IO-001: ADC conversion and DMA transfer updates RTE data
- IT-IO-002: PWM duty update driven by LedCommand
- IT-PWR-001: Shutdown request transitions EcuM to sleep path

## Evidence
- tests/integration/*
- docs/06_test_plan.md
- evidence/04_Implementation_Verification/TIC-WP-450_ITP.md
- evidence/04_Implementation_Verification/TIC-WP-452_SITR.md
