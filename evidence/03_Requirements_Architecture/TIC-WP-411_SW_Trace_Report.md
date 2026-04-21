# TIC-WP-411 SW Trace Report (SYS to SW to TEST)

## Scope
Trace AUTOSAR SWS (system-level spec) to software requirements and tests.

Detailed, module-level bidirectional trace (requirements ↔ architecture/design refs ↔ verification refs) is captured in:
- evidence/03_Requirements_Architecture/TRACEABILITY_MATRIX.csv

This document is a summary subset intended for quick review.

## Trace matrix

| System-level requirement (AUTOSAR SWS) | SW requirement | Tests |
|---|---|---|
| SYS-SWS-ECUM-INIT | SWRS-ECUM-001 | IT-PWR-001 |
| SYS-SWS-ECUM-STARTUP | SWRS-ECUM-002 | IT-COM-001, IT-IO-001 |
| SYS-SWS-ECUM-STATE | SWRS-ECUM-003 | IT-PWR-001 |
| SYS-SWS-ECUM-WAKEUP | SWRS-ECUM-004 | IT-PWR-001 |
| SYS-SWS-BSWM-MODE | SWRS-BSWM-001 | IT-PWR-001 |
| SYS-SWS-BSWM-RULES | SWRS-BSWM-002 | Review (pending) |
| SYS-SWS-CANSM-REQ | SWRS-CANSM-001 | IT-COM-001 |
| SYS-SWS-CANSM-BUSOFF | SWRS-CANSM-002 | IT-COM-001 (planned) |
| SYS-SWS-CANIF-TXRX | SWRS-CANIF-001 | UT-CANIF-002, IT-COM-001 |
| SYS-SWS-CANIF-MODE | SWRS-CANIF-002 | UT-CANIF-001 |
| SYS-SWS-CANIF-DYNID | SWRS-CANIF-004 | UT-CANIF-003 |
| SYS-SWS-PDUR-ROUTE | SWRS-PDUR-001 | UT-PDUR-001, IT-COM-001 |
| SYS-SWS-COM-SIGNALS | SWRS-COM-001 | UT-COM-001, IT-COM-001 |
| SYS-SWS-COM-RX | SWRS-COM-002 | UT-COM-002, IT-COM-002 |
| SYS-SWS-COMM-MODE | SWRS-COMM-001 | UT-COMM-001 |
| SYS-SWS-OS-SCHEDULE | SWRS-OS-001 | IT-IO-001 |
| SYS-SWS-DET-LOG | SWRS-DET-001 | Review |
| SYS-SWS-RTE-API | SWRS-RTE-001 | IT-COM-001 |
| SYS-SWS-MCAL-CANFD | SWRS-MCAL-CAN-001 | UT-CAN-001, IT-COM-001 |

## Notes
- UT-COM-001/002 are implemented in tests/unit/test_com_pdur.c.
- UT-CANIF-001/002/003 are implemented in tests/unit/test_canif.c.
- UT-COMM-001 is implemented in tests/unit/test_comm.c.
- Integration and qualification tests are planned and described in TIC-WP-450/460.
