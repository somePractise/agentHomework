# Traceability Matrix

Canonical, detailed trace for SWE.1/SWE.2/SWE.4-style bidirectional coverage is maintained in:
- evidence/03_Requirements_Architecture/TRACEABILITY_MATRIX.csv

evidence/03_Requirements_Architecture/TIC-WP-411_SW_Trace_Report.md is a human-readable summary subset that links a few high-level AUTOSAR-SWS-derived items to SWRS items and representative tests.

## Summary (subset)

| System-level requirement | SW requirement | Tests |
| --- | --- | --- |
| SYS-SWS-ECUM-INIT | SWRS-ECUM-001 | IT-PWR-001 |
| SYS-SWS-ECUM-STARTUP | SWRS-ECUM-002 | IT-COM-001, IT-IO-001 |
| SYS-SWS-CANIF-TXRX | SWRS-CANIF-001 | UT-CANIF-002, IT-COM-001 |
| SYS-SWS-PDUR-ROUTE | SWRS-PDUR-001 | UT-PDUR-001, IT-COM-001 |
| SYS-SWS-COM-SIGNALS | SWRS-COM-001 | UT-COM-001, IT-COM-001 |
| SYS-SWS-COM-RX | SWRS-COM-002 | UT-COM-002, IT-COM-002 |
| SYS-SWS-OS-SCHEDULE | SWRS-OS-001 | IT-IO-001 |
| SYS-SWS-MCAL-CANFD | SWRS-MCAL-CAN-001 | UT-CAN-001, IT-COM-001 |

Update TIC-WP-411 when new requirements or tests are added.
