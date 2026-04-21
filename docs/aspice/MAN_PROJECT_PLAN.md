# Project Plan (MAN.3/MAN.6)

## Objectives
- Implement a slim AUTOSAR Classic Platform stack aligned to R24-11
- Provide MCAL for TC377 with CAN-FD support and demo application
- Deliver documentation and tests for MVP quality gates

## Scope
- In-scope: AUTOSAR BSW modules listed in docs/02_slim_profile_definition.md, MCAL drivers, demo app
- Out-of-scope: LIN/Ethernet/DoIP, safety case, production bootloader

## Milestones
1. Platform baseline (EcuM, BswM, CanIf, PduR, Com) integrated
2. MCAL demos (ADC, PWM, DMA, DIO) working on target board
3. CAN-FD communication loop with DBC-defined signals
4. Multicore OS task mapping and RTE MVP
5. Verification pass: unit + integration tests

## Schedule (Nominal)
- Week 1-3: Core BSW + MCAL baseline
- Week 4-6: CAN-FD + diagnostics stubs
- Week 7-9: Multicore OS + RTE MVP
- Week 10-12: Verification and documentation closure

## Roles
- Architect: overall platform decisions, AUTOSAR compliance
- MCAL engineer: low-level drivers (Can, Port, Mcu, Adc, Pwm, Dma, Dio)
- BSW integrator: Com/CanIf/PduR/CanSM/ComM integration
- Verification: unit and integration test ownership

## Measurement
- Build health: clean build success on configured toolchain
- Test coverage target: >= 80 percent for BSW logic where applicable
- Defect tracking: open/closed counts per milestone

## Deliverables
- Source code and configuration under src/, mcal/, generated/
- Documentation in docs/ and docs/aspice/
- Test suites in tests/

## Acceptance Criteria
- Successful build on configured toolchain
- CAN-FD send/receive demo on board
- ADC/PWM/DMA/DIO demo verified
- Documentation complete per PROCESS_MATRIX.md
