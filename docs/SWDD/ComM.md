# ComM Module — Software Design Description

Version: 0.1

Purpose
-------
This document describes the software design of the Communication Manager (`ComM`) module responsible for managing communication modes per network.

High-level responsibilities
--------------------------
- Initialize module state
- Accept and validate requests to change communication mode
- Coordinate with `CanSM` / `Nm` for network requests/releases

Public APIs
-----------
- `ComM_Init(const ComM_ConfigType* ConfigPtr)` — initialize the module
- `Std_ReturnType ComM_RequestComMode(NetworkHandleType network, ComM_ModeType mode)` — request a communication mode

Data and types
--------------
See `ComM_Types.h` and `ComM_Cfg.h` for concrete definitions. Key type: `ComM_ModeType`.

Init behaviour
--------------
`ComM_Init` configures internal arrays (`ComM_Mode[]`, `ComM_RequestedMode[]`) and sets the `ComM_Initialized` flag.

Runtime behaviour
-----------------
- Requests are validated for network index and mode range.
- Valid requests update `ComM_RequestedMode` and invoke `Nm` / `CanSM` operations.
- `ComM_MainFunction` polls and reconciles `CanSM` reported modes with internal state.

Error handling
--------------
Errors are reported using DET (`Det_ReportError`) where available and by returning `E_NOT_OK` for API callers.

Extendability / TODO
---------------------
- Add configurability for multiple behaviour policies (e.g., delayed release, partial wake-up)
- Add thread-safety primitives if module is invoked from concurrent contexts
- Integrate formal test vectors and coverage thresholds (see SWUT)
# ComM — Software Design Description (template)

Module: ComM

Purpose: Communication Mode Manager — coordinates network modes between BSW modules and NM.

Responsibilities:
- Manage network modes
- Interface with Nm and EcuM

Traceability
- SRS requirement references:
  - REQ-COMM-001
  - REQ-COMM-002
  - REQ-COMM-003
  - REQ-COMM-004
  - REQ-COMM-005
  - REQ-COMM-006
  - REQ-COMM-007
  - REQ-COMM-008
