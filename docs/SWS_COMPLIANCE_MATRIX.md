# SWS Compliance Matrix (R24-11, Repo Scope)

Scope: all AUTOSAR modules present under `src/` and `mcal/TC3xx/`.
Profile assumptions: single CAN network, CAN FD capable MCAL, no LIN/Ethernet/DoIP,
no NVM stack, no security stack beyond stubs, cooperative OS with basic timing protection hooks.

Legend:
- Implemented: behavior present and used in demo profile.
- Partial: behavior exists but incomplete or not fully SWS-aligned.
- Missing: required SWS behavior not present.

Note: This matrix groups SWS requirements by feature area (not requirement IDs).

## System Services and OS

### EcuM

| Requirement / feature | Status | Current implementation | Gap / next step |
|---|---|---|---|
| EcuM_Init and state tracking | Implemented | `src/EcuM/EcuM.c` basic state and config pointer | None for demo profile. |
| StartupOne/Two/Three sequencing | Partial | Fixed init list | Make init lists config-driven; add post-build hooks. |
| RUN/POST_RUN requests | Partial | Simple BswM request | Add requester tracking and state validation. |
| Shutdown and go-down | Partial | Basic shutdown sequence | Add OS shutdown coordination and NVM hooks. |
| Wakeup handling | Partial | CanSM/CanTrcv polling + flags | Add validation/expiry and interrupt-driven wakeup. |
| Sleep modes | Partial | `Mcu_SetMode` only | Add wakeup ISR path and validation sequence. |

### BswM

| Requirement / feature | Status | Current implementation | Gap / next step |
|---|---|---|---|
| Init/config | Implemented | Config pointer + network count | None for demo profile. |
| Mode arbitration / rules | Partial | Basic rule evaluation | Add rule priorities, more conditions. |
| Action lists | Partial | CanSM/ComM actions | Add more action types and errors. |

### Det

| Requirement / feature | Status | Current implementation | Gap / next step |
|---|---|---|---|
| Buffer + report error | Partial | Ring buffer only | Add filtering and callbacks/trace. |
| Version info | Implemented | `Det_GetVersionInfo` | None. |

### Dem

| Requirement / feature | Status | Current implementation | Gap / next step |
|---|---|---|---|
| Init and event status | Partial | Simple array of status | Add event memory, DTCs, aging, freeze frames. |
| API coverage | Missing | Only ReportErrorStatus/GetEventStatus | Add required UDS/Dcm-facing APIs. |

### SchM

| Requirement / feature | Status | Current implementation | Gap / next step |
|---|---|---|---|
| Exclusive areas | Partial | Empty macros only | Add OS integration or interrupt locking. |

### WdgIf

| Requirement / feature | Status | Current implementation | Gap / next step |
|---|---|---|---|
| Init/mode/get mode | Partial | Config-driven mode tracking | Add Wdg driver integration and device-specific mode handling. |
| Trigger condition | Partial | Timeout cached per device | Connect to watchdog hardware or Wdg driver. |
| Version info | Implemented | `WdgIf_GetVersionInfo` | None. |

### WdgM

| Requirement / feature | Status | Current implementation | Gap / next step |
|---|---|---|---|
| Mode management | Partial | Config-driven mode + WdgIf hook | Add mode rules and failure reactions. |
| Alive supervision | Partial | Min/max alive per entity | Add checkpoint graphs, deadline supervision, and transitions. |

### Os

| Requirement / feature | Status | Current implementation | Gap / next step |
| Task activation/termination | Partial | Cooperative scheduler | Add full preemption/context switch. |
| Events/extended tasks | Partial | Event APIs | Add full event model checks. |
| Alarms/counters | Partial | Tick loop + ISR stub | Add HW tick integration. |
| Schedule tables | Partial | Runtime + sync APIs | Add autostart + precision rules. |
| ISR categories | Partial | Cat2 dispatch + Cat1 call-level guard | Add Cat1 restrictions, nesting rules. |
| Protection | Partial | Timing budgets tracked | Add enforcement, memory protection. |

### Rte

| Requirement / feature | Status | Current implementation | Gap / next step |
|---|---|---|---|
| Rte_Init, read/write | Partial | Handwritten buffer | Add generator-driven ports/signals. |
| Client/server + timing | Missing | None | Add CS ports, runnable timing and events. |

## Communication Stack

### Com

| Requirement / feature | Status | Current implementation | Gap / next step |
|---|---|---|---|
| Signal send/receive | Partial | Basic buffers | Add endianness, update bits, types. |
| Tx/Rx main functions | Partial | Periodic Tx, Rx deadline | Add Tx timeout actions/callbacks. |
| Signal groups/IPDU groups | Missing | None | Add group definitions and APIs. |

### PduR

| Requirement / feature | Status | Current implementation | Gap / next step |
|---|---|---|---|
| IF routing | Partial | Static routing incl. Com/CanNm/CanTp dispatch | Add routing groups + enable/disable. |
| TP routing | Partial | CanTp indication/copy stubs | Add full TP routing, API IDs, and upper-layer callbacks. |

### CanIf

| Requirement / feature | Status | Current implementation | Gap / next step |
|---|---|---|---|
| Controller/PDU modes | Implemented | Set/Get + gating | Add metadata support. |
| Tx/Rx handling | Partial | Basic transmit/indication | Add filtering and FD checks. |
| Transceiver/wakeup | Partial | CanTrcv mode/wakeup APIs | Add wakeup validation + full indication coverage. |

### CanSM

| Requirement / feature | Status | Current implementation | Gap / next step |
|---|---|---|---|
| State machine | Partial | Simple state tracking | Add full CanSM states + timers. |
| Bus-off recovery | Partial | Timer recovery | Add strategy selection + notifications. |
| Transceiver/wakeup | Partial | CanTrcv integration | Add validation and wakeup indication handling. |

### ComM

| Requirement / feature | Status | Current implementation | Gap / next step |
|---|---|---|---|
| Mode arbitration | Partial | Requested/current tracking | Add users, inhibit, PNC handling. |
| Nm integration | Partial | Basic request/release | Add full coordination with Nm/CanNm. |

### Nm

| Requirement / feature | Status | Current implementation | Gap / next step |
|---|---|---|---|
| Network request/release | Partial | Requests mapped to CanNm + cached state | Add full NM coordination and passive startup. |
| State/mode tracking | Partial | CanNm state mirrored in Nm | Add indications and wakeup handling. |

### CanNm

| Requirement / feature | Status | Current implementation | Gap / next step |
|---|---|---|---|
| Init and state machine | Partial | Bus-sleep/repeat/normal/prepare + timers | Add ready-sleep state + full timeout handling. |
| NM message handling | Partial | Cyclic Tx + Rx refresh + Tx conf | Add full NM PDU format and PNI support. |

### CanTp

| Requirement / feature | Status | Current implementation | Gap / next step |
|---|---|---|---|
| Segmentation/flow control | Partial | Single-channel ISO-TP + timeouts | Add multi-channel, error recovery, and full flow-control options. |
| Rx/Tx APIs | Partial | Transmit/RxIndication + PduR copy/indications | Add upper-layer callbacks and full TP routing. |

### CanTrcv

| Requirement / feature | Status | Current implementation | Gap / next step |
|---|---|---|---|
| Mode control | Partial | Set/Get mode stub | Add hardware integration + validation. |
| Wakeup detection | Partial | Polling via Can_CheckWakeup | Add wakeup interrupt + validation. |

### Xcp

| Requirement / feature | Status | Current implementation | Gap / next step |
|---|---|---|---|
| Init + session | Missing | Init stub only | Add DAQ/DTO processing and transport. |

## Security / Crypto / Time

### CryIf

| Requirement / feature | Status | Current implementation | Gap / next step |
|---|---|---|---|
| Job routing | Missing | Init + ProcessJob stub | Add job queues and driver routing. |

### Csm

| Requirement / feature | Status | Current implementation | Gap / next step |
|---|---|---|---|
| Crypto services | Missing | Init + SignatureGenerate stub | Add service APIs and job handling. |

### Crypto

| Requirement / feature | Status | Current implementation | Gap / next step |
|---|---|---|---|
| Crypto driver | Missing | Init + ProcessJob stub | Add key storage, primitives, and async jobs. |

### KeyM

| Requirement / feature | Status | Current implementation | Gap / next step |
|---|---|---|---|
| Key management | Missing | Init + LoadKey stub | Add key lifecycle, storage, and callbacks. |

### SecOC

| Requirement / feature | Status | Current implementation | Gap / next step |
|---|---|---|---|
| Authenticity/confidentiality | Missing | Init stub only | Add secure PDU processing + freshness. |

### StbM

| Requirement / feature | Status | Current implementation | Gap / next step |
|---|---|---|---|
| Time base sync | Missing | Init stub only | Add time base and sync APIs. |

## MCAL

### Can (MCAL)

| Requirement / feature | Status | Current implementation | Gap / next step |
|---|---|---|---|
| Init/set mode/tx/rx | Partial | Basic controller and Mo handling | Add filtering, interrupts, multi-controller features. |
| FD/BRS timing | Partial | FD parameters parsed | Add full validation + error handling. |

### Mcu

| Requirement / feature | Status | Current implementation | Gap / next step |
|---|---|---|---|
| Clock/mode/reset | Partial | Basic init/mode/reset | Add PLL/clock switching and notifications. |

### Port

| Requirement / feature | Status | Current implementation | Gap / next step |
|---|---|---|---|
| Init/set mode/direction | Partial | Basic pin config | Add pin changeability checks + refresh rules. |

### Dio

| Requirement / feature | Status | Current implementation | Gap / next step |
|---|---|---|---|
| Channel/port APIs | Partial | Read/write/flip | Add channel groups and masked writes. |

### Adc

| Requirement / feature | Status | Current implementation | Gap / next step |
|---|---|---|---|
| Group conversion | Partial | Basic conversion + notification | Add streaming/buffered modes + triggers. |

### Pwm

| Requirement / feature | Status | Current implementation | Gap / next step |
|---|---|---|---|
| Duty/period | Partial | Cache-based + main function | Add notifications, channel class behavior. |

### Dma

| Requirement / feature | Status | Current implementation | Gap / next step |
|---|---|---|---|
| Transfer handling | Partial | Memory copy fallback | Add channel config, interrupts, hw support. |

## Prioritized Backlog

P0 (core missing behavior across repo modules):
- Complete CanTp timeouts/upper-layer integration and PduR TP routing.
- Complete WdgM checkpoint/deadline supervision and failure reactions; connect WdgIf to real driver.
- Expand Dem to full event memory + DTC handling + freeze frames.
- Implement CryIf/Csm/Crypto/KeyM/SecOC/StbM/Xcp minimal SWS APIs and job flows.
- Add Rte generator-driven config and runnable mapping.

P1 (critical coverage improvements):
- CanIf: acceptance filtering, metadata handling, wakeup validation.
- CanSM/ComM: full state machines and inhibition/PNC handling.
- Os: preemption, ISR nesting, protection enforcement.
- Com/PduR: group control, cancel routing, TP routing support.

P2 (completeness and optimizations):
- MCAL: expand error reporting, multi-controller features, notifications.
- EcuM/BswM: config-driven init/shutdown sequences and multi-requester arbitration.
