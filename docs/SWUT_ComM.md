**Software Unit Test - ComM Module**

- **Module:** ComM
- **Test target:** `unit_comm` (CMake: `unit_comm`)
- **Scope:** Host C unit-level API tests for `ComM`

## Requirements traceability

- **REQ-COMM-006:** The module shall validate parameters and report Det errors.

## Test cases

### TC-COMM-GET-01 — Invalid network

- **Requirement:** REQ-COMM-006
- **Preconditions:**
  - Call `ComM_Init(&ComM_Config)`
  - Call `DetStub_Reset()`
- **Actions:**
  - Set a `ComM_ModeType` output to sentinel `(ComM_ModeType)0xFFu`.
  - Call `ComM_GetCurrentComMode(ComM_Config.NetworkCount, &mode)`.
- **Expected results:**
  - API returns `E_NOT_OK`.
  - Output `mode` remains unchanged (still `(ComM_ModeType)0xFFu`).
  - DET reports exactly one error with:
    - `COMM_MODULE_ID`
    - `COMM_GET_CURRENT_COM_MODE_API_ID`
    - `COMM_E_PARAM_NETWORK`

### TC-COMM-GET-02 — Null output

- **Requirement:** REQ-COMM-006
- **Preconditions:**
  - Call `ComM_Init(&ComM_Config)`
  - Call `DetStub_Reset()`
- **Actions:**
  - Call `ComM_GetCurrentComMode(0u, NULL_PTR)`.
- **Expected results:**
  - API returns `E_NOT_OK`.
  - DET reports exactly one error with:
    - `COMM_MODULE_ID`
    - `COMM_GET_CURRENT_COM_MODE_API_ID`
    - `COMM_E_PARAM_POINTER`
