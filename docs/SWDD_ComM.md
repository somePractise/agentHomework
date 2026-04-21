**Software Design Description - ComM Module**

- **Module:** ComM
- **Location:** src/ComM
- **Version:** 0.1 (initial)

- **Purpose:** Describe design, responsibilities, interfaces, data structures, timing, and error handling for the Communication Manager (ComM) module.

1. Overview
   - Responsibilities: Manage network communication modes per network (No/Full/Silent), arbitrate requests from upper/lower layers, notify BswM/CanSM/Nm of mode changes, handle mode requests and confirmations.

2. Architecture
   - Components: API layer, network mode state machine, request bookkeeping, timers, configuration access.
   - Interactions: `Nm`, `CanSM`, `PduR`, `BswM`, `Det`.

3. Public Interfaces (reference: src/ComM/ComM.h)
   - `void ComM_Init(const ComM_ConfigType* ConfigPtr)`
   - `Std_ReturnType ComM_RequestComMode(NetworkHandleType network, ComM_ModeType mode)`
   - `Std_ReturnType ComM_GetCurrentComMode(NetworkHandleType network, ComM_ModeType* mode)`
   - `void ComM_MainFunction(void)`
   - `void ComM_BusSm_ModeIndication(NetworkHandleType network, ComM_ModeType mode)`

4. Internal Data Structures
   - Per-network mode state, request counters, timers, config pointer.

5. Timing and Concurrency
   - `ComM_MainFunction` periodic invocation requirements.
   - Concurrency: define which APIs are callable from ISR and task contexts; TODO: add locking plan.

6. Error Handling
   - DET error IDs: `COMM_E_UNINIT`, `COMM_E_PARAM_POINTER`, `COMM_E_PARAM_NETWORK`, `COMM_E_PARAM_MODE`.

7. Requirements Traceability
   - Map to SWS requirements for ComM initialization, mode transitions, notifications to BswM/Nm.

8. Open TODOs
   - Finalize mode transition sequencing with `CanSM` and `Nm`.
   - Define reentrancy and locking for multi-context use.
   - Add unit test mapping and traceability to SWUT.
