# TIC-WP-440 Unit Test Specification (UTS)

## Scope
Unit tests for core communication modules and managers.

## Test environment
- Host build: MSYS2 UCRT64 toolchain
- Build command: `cmake -S . -B build_ucrt64_vscode -G "MinGW Makefiles"`
- Test command: `ctest --test-dir build_ucrt64_vscode --output-on-failure`

## Unit test cases

| Test ID | Target | Requirement(s) | Description | Expected result |
|---|---|---|---|---|
| UT-COM-001 | Com | SWRS-COM-001 | Com_SendSignal packs data and triggers PduR | PduR transmit called with correct data |
| UT-COM-002 | Com | SWRS-COM-002 | Com_RxIndication unpacks signals | Signal values updated |
| UT-PDUR-001 | PduR | SWRS-PDUR-001 | PduR_Transmit routes to CanIf | CanIf_Transmit called |
| UT-CANIF-001 | CanIf | SWRS-CANIF-002 | PDU mode blocks transmit when offline | E_NOT_OK, no Can_Write |
| UT-CANIF-002 | CanIf | SWRS-CANIF-001 | Online transmit calls Can_Write | Can_Write called, ID correct |
| UT-CANIF-003 | CanIf | SWRS-CANIF-004 | Dynamic Tx ID overrides config | Can_Write uses dynamic ID |
| UT-COMM-001 | ComM | SWRS-COMM-001 | ComM request updates mode | Mode updated and CanSM called |

## Evidence
- tests/unit/test_com_pdur.c
- tests/unit/test_canif.c
- tests/unit/test_comm.c
