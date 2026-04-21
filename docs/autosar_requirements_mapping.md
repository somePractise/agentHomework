AUTOSAR Requirements Mapping — repo: Autosar VSCODe
=================================================

Purpose
- Provide a concise, actionable mapping from repository modules under `src/` to AUTOSAR SWS responsibilities and acceptance criteria.

How to use
- For each `src/<Module>` entry, identify SWS behaviors (Init, API semantics, DET, concurrency, timing) and create per-module checklist items.

Master module mapping (starter)

- Adc (src/Adc): SWS: Adc driver API, notifications, DET, config binding.
  - Acceptance: unit tests for invalid params (DET called); integration: simulated conversions and notifications.

- Dio (src/Dio): SWS: Digital IO API, PBcfg mapping, DET.
  - Acceptance: host unit tests with MCAL mocks verify mapping and DET calls.

- Mcu (src/Mcu): SWS: MCU init, clock, reset control.
  - Acceptance: unit test for init/clock queries; EcuM startup smoke test.

- EcuM (src/EcuM): SWS: ECU startup/shutdown, wakeup validation, ordered BSW init.
  - Acceptance: EcuM_BootSequence integration test.

- CAN stack (Can, CanIf, CanTp, CanTrcv, CanSM, CanNm): routing, TP semantics, dynamic Tx ID, wakeup handling.
  - Acceptance: per-module unit tests and CAN_Stack_E2E integration test.

- PduR (src/PduR): routing, TP buffering, bounds checks.
  - Acceptance: routing unit tests and TP flow tests.

- Com / ComM (src/Com, src/ComM): signal packing, periodic TX, RX timeouts, interactions with PduR.
  - Acceptance: signal encode/decode tests and integration with PduR.

- RTE (src/Rte): API semantics, spinlock usage, Com interaction.
  - Acceptance: RTE_Write/Read tests and SWC interaction integration.

- Os / SchM (src/Os, src/SchM): scheduling, resources, alarms, spinlocks.
  - Acceptance: scheduler behavior unit tests and spinlock concurrency tests.

- Det / Dem (src/Det, src/Dem): DET reporting and event lifecycle/persistence.
  - Acceptance: Det reporting tests and Dem event tests with NvM hooks.

- Crypto / CryIf / Csm / KeyM: job APIs, key handling, backend abstraction.
  - Acceptance: job lifecycle tests with mock backend and known-answer tests for primitives.

- Dma / Pwm / Port: MCAL-adjacent drivers, config mapping and DET.
  - Acceptance: unit tests for transfers, duty updates, pin read/write.

- BswM (src/BswM): mode manager rule engine and action lists.
  - Acceptance: rule evaluation tests and action invocation checks.

Checklist to reach 100% coverage
1. Inventory SWS clauses per module and map to code functions.
2. Mark covered vs missing. For missing, create code+test tasks.
3. Implement unit tests, integration tests, and CI gating per task.
4. Track progress per-module in TODOs and `WORKLOG.md`.

Next step: convert this mapping into per-module requirement checklists and tracked TODOs.
