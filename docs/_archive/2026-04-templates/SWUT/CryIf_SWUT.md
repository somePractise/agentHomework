<!-- Software Unit Test Description (SWUT) for CryIf -->
# CryIf — Unit Test Specification (SWUT)

## Test Objective
Verify basic CryIf module behavior: initialization and job processing return expected status codes and handle NULL/invalid inputs gracefully.

## Test Items
- `CryIf_Init`
- `CryIf_ProcessJob`

## Test Cases (summary)
- TC1: Call `CryIf_Init(NULL)` then `CryIf_ProcessJob(0)` → expect `CRYIF_OK`.
- TC2: Call `CryIf_ProcessJob(0)` before init → expect `CRYIF_NOT_OK`.
- TC3: Invalid parameters handling — ensure module does not crash.

## Test Artifacts
- Unit tests: `tests/unit/CryIf/*`
- Test runner: CMake `tests/unit/CryIf/CMakeLists.txt`

## Acceptance
All unit tests must pass under the project unit-test harness.
