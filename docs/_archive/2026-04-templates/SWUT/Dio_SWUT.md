# Dio - Software Unit Test Plan (SWUT)

Test Objectives
- Verify `Dio_Init`, `Dio_WritePin`, and `Dio_ReadPin` basic behavior.

Test Environment
- Host-based unit tests use the in-memory stub in `src/Dio/Dio.c`.
- Integration tests on target must use the platform-specific HAL implementation.

Test Cases (placeholder)
- TC1: After `Dio_Init`, reading any pin yields `DIO_LOW`.
- TC2: `Dio_WritePin(port,pin,DIO_HIGH)` then `Dio_ReadPin` returns `DIO_HIGH`.
- TC3: Write/Read multiple pins across ports to ensure no cross-talk in software representation.

Automation
- Replace this placeholder with project test harness (CMake target, Unity tests, or vendor framework).
