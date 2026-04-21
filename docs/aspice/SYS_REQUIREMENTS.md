# System Requirements (SYS.2)

## System Context
- ECU: AUTOSAR Classic stack on TC377 TriBoard
- Interfaces: CAN0/CAN1, GPIO, ADC, PWM, DMA
- Power: Board 5V supply, MCU internal regulators

## System Requirements
- SYS-REQ-001: The system shall transmit CAN-FD status frames on CAN0 at 10 ms intervals.
- SYS-REQ-002: The system shall receive CAN-FD command frames and apply LED and sleep commands.
- SYS-REQ-003: The system shall provide wake and shutdown control via user button P33.11.
- SYS-REQ-004: The system shall sample ADC channels for temperature and VBatt monitoring.
- SYS-REQ-005: The system shall perform a DMA transfer of ADC results to a buffer.
- SYS-REQ-006: The system shall drive PWM output for LED dimming.
- SYS-REQ-007: The system shall toggle a heartbeat LED at 500 ms.
- SYS-REQ-008: The system shall support CAN-FD capable transceivers on CAN0/CAN1.

## Assumptions
- CAN transceivers are TLE9251 CAN-FD capable per TriBoard manual.
- CAN0 default pins: P20.7 RX, P20.8 TX.
- CAN1 default pins: P23.0 RX, P23.1 TX.

## Acceptance Criteria
- Successful transmission and reception verified on bus analyzer.
- ADC and PWM demos validated on target board.
- Shutdown request places ECU into sleep mode stub sequence.
