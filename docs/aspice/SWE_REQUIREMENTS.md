# Software Requirements (SWE.1)

## Scope
Software requirements for AUTOSAR Classic Platform stack and demo app.

## Software Requirements
- SWE-REQ-001: EcuM shall initialize MCAL and BSW modules in the defined order.
- SWE-REQ-002: BswM shall manage mode transitions for communication and shutdown.
- SWE-REQ-003: CanIf shall provide transmit, receive, and mode APIs to upper layers.
- SWE-REQ-004: Can MCAL shall support CAN-FD frames up to 64 bytes.
- SWE-REQ-005: PduR shall route PDU data between Com and CanIf.
- SWE-REQ-006: Com shall pack and unpack signals for Demo_Status and Demo_Command.
- SWE-REQ-007: OS shall schedule tasks on three cores as defined in docs/09_multicore_task_mapping.md.
- SWE-REQ-008: RTE shall provide read/write APIs for demo signals.
- SWE-REQ-009: App shall publish temp, voltage, tick, and flags, and consume LED and sleep commands.

## Constraints
- AUTOSAR Classic R24-11 naming and layering conventions.
- Generator-driven configuration preferred over hand edits.
