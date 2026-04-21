# TIC-WP-450 Integration Test Plan (ITP)

## Scope
Integration tests for the AUTOSAR Classic communication stack and IO demo.

## Test environment
- Target: HITEX KIT_A2G_TC377_5V_TRB_S
- CAN: external CAN FD analyzer or loopback.
- Build: `build_ucrt64_vscode` (host) or target toolchain builds.

## Integration scenarios

| Test ID | Description | Requirements | Expected result |
|---|---|---|---|
| IT-COM-001 | App -> Rte -> Com -> PduR -> CanIf -> Can transmit on CAN0 | SWRS-COM-001, SWRS-CANIF-001 | CAN frame observed on bus |
| IT-COM-002 | CAN0 receive -> CanIf -> PduR -> Com -> Rte -> App | SWRS-COM-002, SWRS-CANIF-003 | App consumes LED/Sleep commands |
| IT-IO-001 | ADC conversion and DMA transfer update RTE data | SWRS-MCAL-ADC-001, SWRS-MCAL-DMA-001 | Rte data reflects ADC values |
| IT-IO-002 | PWM duty update driven by LedCommand | SWRS-MCAL-PWM-001 | LED duty follows command |
| IT-PWR-001 | Shutdown request transitions EcuM to sleep path | SWRS-ECUM-003 | EcuM requests shutdown and Mcu_SetMode |

## Entry criteria
- Unit tests passing.
- Generated config up to date.
- Target build and flashing confirmed.

## Exit criteria
- All integration tests executed with pass status or documented deviation.
