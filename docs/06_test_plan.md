# Test Plan - MVP Scenario

## Overview

**Scope**: End-to-end testing of CAN communication with wake/shutdown  
**Test Levels**: Unit, Integration, System  
**Coverage Target**: > 80% code coverage  
**Framework**: Unity (unit tests), Custom (integration/system tests)

---

## Unit Tests

### Det Module Tests

**Location**: `tests/unit/Det/`

**Test Cases**:
1. `test_Det_Init` - Verify initialization
2. `test_Det_ReportError` - Verify error logging
3. `test_Det_ReportError_BufferOverflow` - Test buffer overflow handling
4. `test_Det_GetVersionInfo` - Verify version information

**Coverage**: All Det APIs, error paths

---

### EcuM Module Tests

**Location**: `tests/unit/EcuM/`

**Test Cases**:
1. `test_EcuM_Init` - Verify initialization
2. `test_EcuM_StartupSequence` - Verify startup I, II, III
3. `test_EcuM_RequestRUN` - Verify RUN mode request
4. `test_EcuM_RequestSHUTDOWN` - Verify shutdown request
5. `test_EcuM_EnableWakeupSources` - Verify wake-up enable
6. `test_EcuM_CheckWakeup` - Verify wake-up detection
7. `test_EcuM_GoDown` - Verify go down sequence
8. `test_EcuM_GoSleep` - Verify sleep mode

**Coverage**: State machine, mode transitions, error handling

---

### BswM Module Tests

**Location**: `tests/unit/BswM/`

**Test Cases**:
1. `test_BswM_Init` - Verify initialization
2. `test_BswM_RequestMode` - Verify mode request
3. `test_BswM_CurrentState` - Verify state reporting
4. `test_BswM_RuleEvaluation` - Verify rule evaluation
5. `test_BswM_ActionExecution` - Verify action execution

**Coverage**: Rule engine, action lists, mode coordination

---

### Com Module Tests

**Location**: `tests/unit/Com/`

**Test Cases**:
1. `test_Com_Init` - Verify initialization
2. `test_Com_SendSignal` - Verify signal transmission
3. `test_Com_ReceiveSignal` - Verify signal reception
4. `test_Com_SignalToPduMapping` - Verify signal-to-PDU mapping
5. `test_Com_RxIndication` - Verify PDU reception handling
6. `test_Com_TxConfirmation` - Verify transmission confirmation
7. `test_Com_MainFunctionTx` - Verify transmission scheduling
8. `test_Com_MainFunctionRx` - Verify reception processing

**Coverage**: Signal API, PDU mapping, buffer management

---

### PduR Module Tests

**Location**: `tests/unit/PduR/`

**Test Cases**:
1. `test_PduR_Init` - Verify initialization
2. `test_PduR_Transmit` - Verify PDU transmission routing
3. `test_PduR_CanIfRxIndication` - Verify reception routing
4. `test_PduR_CanIfTxConfirmation` - Verify transmission confirmation routing
5. `test_PduR_RoutingTable` - Verify routing table lookup

**Coverage**: Routing logic, PDU ID translation

---

### CanSM Module Tests

**Location**: `tests/unit/CanSM/`

**Test Cases**:
1. `test_CanSM_Init` - Verify initialization
2. `test_CanSM_RequestComMode` - Verify mode request
3. `test_CanSM_GetCurrentComMode` - Verify mode retrieval
4. `test_CanSM_ControllerBusOff` - Verify bus-off handling
5. `test_CanSM_BusOffRecovery` - Verify bus-off recovery
6. `test_CanSM_ControllerModeIndication` - Verify mode indication

**Coverage**: State machine, bus-off recovery

---

### CanIf Module Tests

**Location**: `tests/unit/CanIf/`

**Test Cases**:
1. `test_CanIf_Init` - Verify initialization
2. `test_CanIf_SetControllerMode` - Verify controller mode setting
3. `test_CanIf_GetControllerMode` - Verify controller mode retrieval
4. `test_CanIf_Transmit` - Verify PDU transmission
5. `test_CanIf_RxIndication` - Verify frame reception
6. `test_CanIf_TxConfirmation` - Verify transmission confirmation
7. `test_CanIf_PduToCanMapping` - Verify PDU-to-CAN mapping
8. `test_CanIf_TransceiverModeAndWakeup` - Verify transceiver APIs

**Coverage**: Controller management, PDU handling

---

### Can Module Tests

**Location**: `tests/unit/Can/`

**Test Cases**:
1. `test_Can_Init` - Verify initialization
2. `test_Can_SetControllerMode` - Verify controller mode setting
3. `test_Can_GetControllerState` - Verify state retrieval
4. `test_Can_Write` - Verify frame transmission
5. `test_Can_MCALIntegration` - Verify MCAL integration

**Coverage**: MCAL wrapper, hardware abstraction

---

## Integration Tests

### Communication Stack Integration

**Location**: `tests/integration/communication/`

**Test Cases**:
1. `test_ComToPduRIntegration` - Com → PduR integration
2. `test_PduRToCanIfIntegration` - PduR → CanIf integration
3. `test_CanIfToCanIntegration` - CanIf → Can integration
4. `test_EndToEndTransmission` - App → Com → PduR → CanIf → Can
5. `test_EndToEndReception` - Can → CanIf → PduR → Com → App

**Coverage**: Module interactions, callback chains

---

### Mode Management Integration

**Location**: `tests/integration/mode/`

**Test Cases**:
1. `test_EcuMToBswMIntegration` - EcuM → BswM integration
2. `test_BswMToCanSMIntegration` - BswM → CanSM integration
3. `test_CanSMToCanIfIntegration` - CanSM → CanIf integration
4. `test_ModeTransitionSequence` - Complete mode transition sequence

**Coverage**: Mode coordination, state synchronization

---

## System Tests

### MVP Scenario 1: CAN Signal Transmission

**Location**: `tests/system/mvp_scenario_1/`

**Objective**: Verify end-to-end CAN signal transmission

**Test Steps**:
1. Initialize ECU (EcuM_Init → EcuM_StartupThree)
2. Request RUN mode
3. Application calls Com_SendSignal()
4. Verify signal transmitted on CAN bus
5. Verify transmission confirmation received

**Expected Results**:
- Signal transmitted on CAN bus
- Transmission confirmation received
- No errors reported

**Test Data**:
- Signal ID: EngineSpeed (0x100)
- Signal Value: 2000 RPM
- CAN ID: 0x100
- DLC: 8

---

### MVP Scenario 2: CAN Signal Reception

**Location**: `tests/system/mvp_scenario_2/`

**Objective**: Verify end-to-end CAN signal reception

**Test Steps**:
1. Initialize ECU
2. Request RUN mode
3. Inject CAN frame on bus
4. Verify signal received by application
5. Verify signal value correct

**Expected Results**:
- CAN frame received
- Signal extracted correctly
- Application notified

**Test Data**:
- CAN ID: 0x101
- CAN Data: [0x00, 0x00, 0x07, 0xD0, ...] (2000 RPM)
- Expected Signal: VehicleSpeed = 2000

---

### MVP Scenario 3: Wake-up Sequence

**Location**: `tests/system/mvp_scenario_3/`

**Objective**: Verify CAN wake-up sequence

**Test Steps**:
1. Initialize ECU
2. Enter sleep mode (EcuM_GoSleep)
3. Inject CAN wake-up frame
4. Verify wake-up detected
5. Verify startup sequence executed
6. Verify RUN mode entered

**Expected Results**:
- Wake-up detected
- Startup sequence executed
- RUN mode entered
- Communication active

**Test Data**:
- Wake-up source: CAN
- Wake-up frame: Any valid CAN frame

---

### MVP Scenario 4: Shutdown Sequence

**Location**: `tests/system/mvp_scenario_4/`

**Objective**: Verify shutdown sequence

**Test Steps**:
1. Initialize ECU
2. Enter RUN mode
3. Request shutdown (EcuM_RequestSHUTDOWN)
4. Verify shutdown sequence executed
5. Verify communication stopped
6. Verify sleep mode entered

**Expected Results**:
- Shutdown sequence executed
- Communication stopped
- Sleep mode entered
- Wake-up sources enabled

---

### MVP Scenario 5: Bus-off Recovery

**Location**: `tests/system/mvp_scenario_5/`

**Objective**: Verify bus-off detection and recovery

**Test Steps**:
1. Initialize ECU
2. Enter RUN mode
3. Simulate bus-off condition
4. Verify bus-off detected
5. Verify recovery sequence executed
6. Verify communication resumed

**Expected Results**:
- Bus-off detected
- Recovery sequence executed
- Communication resumed
- No data loss

---

## Negative Test Cases

### Error Handling Tests

**Location**: `tests/negative/`

**Test Cases**:
1. `test_InvalidSignalId` - Invalid signal ID handling
2. `test_InvalidPduId` - Invalid PDU ID handling
3. `test_NullPointer` - NULL pointer handling
4. `test_UninitializedModule` - Uninitialized module handling
5. `test_BufferOverflow` - Buffer overflow handling
6. `test_TransmissionTimeout` - Transmission timeout handling
7. `test_ReceptionTimeout` - Reception timeout handling

**Coverage**: Error paths, boundary conditions

---

## Performance Tests

### Latency Tests

**Location**: `tests/performance/`

**Test Cases**:
1. `test_SignalTransmissionLatency` - Measure transmission latency
2. `test_SignalReceptionLatency` - Measure reception latency
3. `test_RoundTripLatency` - Measure round-trip latency

**Requirements**:
- Transmission latency < 5ms
- Reception latency < 5ms
- Round-trip latency < 10ms

---

### Throughput Tests

**Test Cases**:
1. `test_MaximumTransmissionRate` - Measure maximum transmission rate
2. `test_MaximumReceptionRate` - Measure maximum reception rate

**Requirements**:
- Support CAN bus load up to 50%

---

## Memory Tests

**Location**: `tests/memory/`

**Test Cases**:
1. `test_StackUsage` - Measure stack usage
2. `test_HeapUsage` - Measure heap usage (if applicable)
3. `test_BufferUsage` - Measure buffer usage

**Requirements**:
- Stack usage < allocated stack size
- No memory leaks
- Buffer usage within limits

---

## Test Execution

### Unit Test Execution

```bash
# Build unit tests
cd build
cmake ..
make unit_tests

# Run unit tests
./tests/unit/run_unit_tests
```

### Integration Test Execution

```bash
# Build integration tests
make integration_tests

# Run integration tests
./tests/integration/run_integration_tests
```

### System Test Execution

```bash
# Build system tests
make system_tests

# Run system tests (requires hardware)
./tests/system/run_system_tests
```

---

## Test Coverage

### Coverage Measurement

```bash
# Generate coverage report
gcov src/*.c
lcov --capture --directory . --output-file coverage.info
genhtml coverage.info --output-directory coverage_report
```

### Coverage Requirements

- **Unit Tests**: > 80% code coverage
- **Integration Tests**: > 70% integration coverage
- **System Tests**: All MVP scenarios covered

---

## Test Reporting

### Test Report Format

- Test case name
- Test result (PASS/FAIL)
- Execution time
- Error messages (if failed)
- Coverage information

### Test Report Location

- Unit tests: `reports/unit_test_report.html`
- Integration tests: `reports/integration_test_report.html`
- System tests: `reports/system_test_report.html`

---

## Test Environment

### Hardware Requirements

- TC397 development board
- CAN transceiver
- CAN bus analyzer
- Oscilloscope/logic analyzer

### Software Requirements

- GCC toolchain
- Unity test framework
- CAN bus simulation tool (optional)

---

## Test Schedule

- **Week 2**: Unit tests for Det, EcuM, BswM
- **Week 4**: Unit tests for Com, PduR, CanSM, CanIf, Can
- **Week 6**: Integration tests
- **Week 8**: System tests (MVP scenarios)
- **Week 10**: Negative tests, performance tests
- **Week 12**: Test coverage analysis, test report

---

## Test Pass Criteria

### Unit Tests

- All unit tests pass
- Code coverage > 80%
- No memory leaks
- No undefined behavior

### Integration Tests

- All integration tests pass
- Module interactions verified
- Callback chains verified

### System Tests

- All MVP scenarios pass
- Performance requirements met
- Memory requirements met

---

## Test Maintenance

### Test Updates

- Update tests when requirements change
- Update tests when code changes
- Maintain test documentation

### Test Review

- Review test cases during code review
- Review test coverage regularly
- Review test results regularly

