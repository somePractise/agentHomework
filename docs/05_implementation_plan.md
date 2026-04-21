# Implementation Plan - Vertical Slices & Milestones

## Overview

**Approach**: Vertical slices (end-to-end functionality) with incremental integration  
**Timeline**: 12-16 weeks (1 FTE)  
**Methodology**: Test-driven development with integration milestones

---

## Vertical Slices

### Slice 1: Foundation & Error Handling (Weeks 1-2)

**Goal**: Establish foundation with error reporting

**Modules**:
- Det (Development Error Tracer)
- Basic build system (CMake, GCC)

**Deliverables**:
- Det module implementation
- Det unit tests
- CMake build system
- Basic project structure

**Acceptance Criteria**:
- Det_ReportError() functional
- Unit tests pass (100% coverage)
- Build system compiles without errors

**Integration Points**:
- None (foundation module)

---

### Slice 2: Mode Management Foundation (Weeks 2-3)

**Goal**: Basic mode management and initialization

**Modules**:
- EcuM (minimal: init, startup sequence)
- BswM (minimal: init, basic rules)

**Deliverables**:
- EcuM implementation (Startup I, II, III)
- BswM implementation (init, basic rule evaluation)
- Integration test: Init sequence

**Acceptance Criteria**:
- EcuM_Init() → EcuM_StartupThree() executes successfully
- BswM_Init() executes successfully
- Init sequence logged via Det

**Integration Points**:
- EcuM → Det
- BswM → Det

---

### Slice 3: CAN Hardware Abstraction (Weeks 3-4)

**Goal**: CAN controller initialization and basic I/O

**Modules**:
- Can (MCAL integration)
- CanIf (basic controller management)

**Deliverables**:
- Can driver wrapper (AUTOSAR MCAL integration)
- CanIf implementation (controller init, mode control)
- Hardware test: CAN loopback

**Acceptance Criteria**:
- Can_Init() initializes controller
- Can_SetControllerMode() functional
- Can loopback test passes (TX → RX)

**Integration Points**:
- CanIf → Can (MCAL)
- CanIf → Det

**Risks**:
- MCAL API compatibility
- Hardware access issues

---

### Slice 4: CAN State Management (Weeks 4-5)

**Goal**: CAN network state management

**Modules**:
- CanSM (state machine, bus-off recovery)

**Deliverables**:
- CanSM implementation
- Integration with BswM
- Bus-off recovery test

**Acceptance Criteria**:
- CanSM state transitions functional
- Bus-off detection and recovery
- Mode coordination with BswM

**Integration Points**:
- CanSM → CanIf
- CanSM → BswM
- CanSM → Det

---

### Slice 5: PDU Routing (Weeks 5-6)

**Goal**: Static PDU routing

**Modules**:
- PduR (static routing Com ↔ CanIf)

**Deliverables**:
- PduR implementation
- Routing table generation
- Integration test: PDU routing

**Acceptance Criteria**:
- PduR_Transmit() routes to CanIf
- PduR_CanIfRxIndication() routes to Com
- Routing table validated

**Integration Points**:
- PduR → CanIf
- PduR → Com (stub)

---

### Slice 6: Communication Layer (Weeks 6-8)

**Goal**: Signal-based communication API

**Modules**:
- Com (signal API, PDU mapping)

**Deliverables**:
- Com implementation
- Signal-to-PDU mapping
- Integration test: Signal transmission

**Acceptance Criteria**:
- Com_SendSignal() functional
- Com_ReceiveSignal() functional
- Signal-to-PDU mapping correct

**Integration Points**:
- Com → PduR
- Com → Det

---

### Slice 7: End-to-End CAN Communication (Weeks 8-9)

**Goal**: Complete CAN communication path

**Modules**:
- Integration of all communication modules

**Deliverables**:
- End-to-end test: App → Com → PduR → CanIf → Can → CAN bus
- Signal round-trip test
- Performance test (throughput, latency)

**Acceptance Criteria**:
- Signal transmission end-to-end
- Signal reception end-to-end
- Round-trip latency < 10ms (example)

**Integration Points**:
- Full stack integration

---

### Slice 8: Wake-up & Shutdown (Weeks 9-11)

**Goal**: Wake-up and shutdown management

**Modules**:
- EcuM (wake-up, shutdown sequences)
- BswM (shutdown actions)
- Can wake-up integration

**Deliverables**:
- Wake-up detection and handling
- Shutdown sequence
- Integration test: Wake → Run → Shutdown

**Acceptance Criteria**:
- CAN wake-up detected
- Wake-up sequence executes correctly
- Shutdown sequence executes correctly
- Low-power mode entered

**Integration Points**:
- EcuM → Can (wake-up)
- EcuM → BswM (shutdown actions)
- BswM → CanSM (shutdown)

**Risks**:
- Wake-up timing issues
- Power management complexity

---

### Slice 9: Configuration & Code Generation (Weeks 11-12)

**Goal**: ARXML-based configuration

**Modules**:
- Configuration generator
- ARXML parser

**Deliverables**:
- ARXML parser
- Code generator (C headers/sources)
- Configuration validation tool
- Sample ARXML files

**Acceptance Criteria**:
- ARXML → C code generation functional
- Configuration validation passes
- Generated code compiles

**Integration Points**:
- Configuration → All modules

---

### Slice 10: Integration & Validation (Weeks 12-14)

**Goal**: Full system integration and validation

**Modules**:
- All modules integrated
- System tests

**Deliverables**:
- System integration tests
- Performance validation
- Memory profiling
- Documentation

**Acceptance Criteria**:
- All MVP scenarios pass
- Memory footprint within limits
- Performance meets requirements

**Integration Points**:
- Full system

---

### Slice 11: ISO 26262 Artifacts (Weeks 14-16)

**Goal**: Safety documentation and artifacts

**Deliverables**:
- Safety analysis (FMEA, FTA)
- Safety manual
- Test reports
- Traceability matrix

**Acceptance Criteria**:
- Safety artifacts complete
- Traceability verified
- Test coverage > 80%

---

## Milestones

### Milestone 1: Foundation (Week 2)
- ✅ Det module complete
- ✅ Build system functional
- ✅ Unit test framework established

### Milestone 2: Basic Initialization (Week 3)
- ✅ EcuM/BswM init sequence functional
- ✅ Module initialization order verified

### Milestone 3: CAN Hardware Access (Week 4)
- ✅ CAN controller initialized
- ✅ CAN loopback test passes

### Milestone 4: CAN Communication (Week 6)
- ✅ CanSM state management functional
- ✅ Basic CAN frame transmission/reception

### Milestone 5: Signal Communication (Week 8)
- ✅ Com module functional
- ✅ Signal transmission/reception

### Milestone 6: End-to-End Communication (Week 9)
- ✅ Full communication stack functional
- ✅ Signal round-trip test passes

### Milestone 7: Power Management (Week 11)
- ✅ Wake-up functional
- ✅ Shutdown functional

### Milestone 8: Configuration System (Week 12)
- ✅ ARXML code generation functional
- ✅ Configuration validation passes

### Milestone 9: System Integration (Week 14)
- ✅ All MVP scenarios pass
- ✅ System tests complete

### Milestone 10: Safety Artifacts (Week 16)
- ✅ ISO 26262 artifacts complete
- ✅ Documentation complete

---

## Risk Mitigation

### High-Risk Items

1. **MCAL Integration** (Slice 3)
   - **Mitigation**: Early MCAL API review, prototype in Week 1
   - **Contingency**: Adapter layer if API incompatible

2. **Wake-up Detection** (Slice 8)
   - **Mitigation**: Hardware prototype early, timing analysis
   - **Contingency**: Polling-based wake-up if interrupt-based fails

3. **Memory Constraints** (All slices)
   - **Mitigation**: Continuous memory profiling, buffer optimization
   - **Contingency**: Reduce buffer sizes, optimize data structures

4. **Configuration Complexity** (Slice 9)
   - **Mitigation**: Start with manual config, automate later
   - **Contingency**: Manual configuration if generator fails

---

## Testing Strategy

### Unit Tests (Per Module)

- **Framework**: Unity or custom test framework
- **Coverage Target**: > 80% code coverage
- **Location**: `tests/unit/<Module>/`

### Integration Tests (Per Slice)

- **Framework**: Custom integration test framework
- **Scope**: Module interactions
- **Location**: `tests/integration/<Slice>/`

### System Tests (Slice 10)

- **Scope**: End-to-end scenarios
- **Scenarios**:
  - CAN signal transmission
  - CAN signal reception
  - Wake-up sequence
  - Shutdown sequence
- **Location**: `tests/system/`

---

## Build & CI/CD

### Build System

- **Tool**: CMake
- **Compiler**: GCC for TC397
- **Location**: `build/`

### Continuous Integration

- **Trigger**: On commit
- **Actions**:
  - Unit tests
  - Integration tests
  - Static analysis (MISRA C)
  - Code coverage

---

## Documentation Deliverables

1. **API Documentation** (Doxygen)
2. **Architecture Document** (this document + module docs)
3. **User Guide** (configuration, integration)
4. **Test Reports** (unit, integration, system)
5. **Safety Manual** (ISO 26262)
6. **Security Manual** (ISO 21434)

---

## Dependencies & Prerequisites

### Week 1 Prerequisites

- TC397 development board
- GCC toolchain installed
- AUTOSAR MCAL implementation available for TC397
- CAN transceiver hardware
- Oscilloscope/logic analyzer (for debugging)

### Ongoing Dependencies

- ARXML authoring tool (or manual editing capability)
- Test hardware (CAN bus, other ECUs or CAN analyzer)
- Documentation tools (Doxygen, LaTeX)

---

## Success Criteria

### MVP Complete When:

1. ✅ CAN signal transmission end-to-end
2. ✅ CAN signal reception end-to-end
3. ✅ Wake-up from CAN functional
4. ✅ Shutdown sequence functional
5. ✅ All unit tests pass
6. ✅ All integration tests pass
7. ✅ Memory footprint within limits
8. ✅ Configuration system functional
9. ✅ Documentation complete
10. ✅ ISO 26262 artifacts complete

