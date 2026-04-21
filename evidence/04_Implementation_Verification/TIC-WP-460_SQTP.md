# TIC-WP-460 Software Qualification Test Plan (SQTP)

## Scope
Qualification tests against AUTOSAR SWS-derived system requirements and demo behavior.

## Qualification environment
- Target: HITEX KIT_A2G_TC377_5V_TRB_S
- CAN FD analyzer for external verification.

## Qualification scenarios

| Test ID | Description | Acceptance criteria |
|---|---|---|
| SQT-001 | CAN FD status transmission at configured interval | Frames observed at expected rate |
| SQT-002 | CAN FD command reception and response | LED and sleep behavior applied |
| SQT-003 | ADC/DMA monitoring | Valid ADC data reported via RTE |
| SQT-004 | PWM output behavior | Duty cycle changes match commands |
| SQT-005 | Shutdown sequence | EcuM enters sleep path without errors |

## Entry criteria
- Integration tests complete or waivered.
- Hardware setup validated.

## Exit criteria
- All SQT tests pass or approved deviation logged.
