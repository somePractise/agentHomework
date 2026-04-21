# AUTOSAR Coverage Tracker (R24-11, Repo Scope)

This file provides a coarse status summary. Detailed SWS-level gaps and
prioritization are tracked in `docs/SWS_COMPLIANCE_MATRIX.md`.

Definition:
- 0-20%: API stubs only; no meaningful behavior.
- 20-50%: Core API flows exist but major SWS behaviors missing.
- 50-80%: Most main flows implemented; gaps remain in error handling, timing, or optional APIs.
- 80-100%: Nearly complete for the configured profile; remaining gaps are minor or optional.

Current status (estimates):

## System Services and OS

| Module | Est. Coverage | Notes |
|---|---:|---|
| EcuM | 40% | Lifecycle skeleton, basic wakeup/shutdown handling. |
| BswM | 45% | Simple rule evaluation; limited actions. |
| Det | 50% | Ring buffer and basic reporting. |
| Dem | 15% | Event status only, no DTC memory. |
| SchM | 5% | Empty exclusive-area macros. |
| WdgIf | 35% | Config-driven mode/trigger caching; no hardware integration. |
| WdgM | 35% | Configured entities with alive supervision; no deadline/checkpoint graphs. |
| Os | 45% | Tasks/events/alarms/schedule tables; no preemption enforcement. |
| Rte | 35% | Handwritten buffers; no generator model. |

## Communication Stack

| Module | Est. Coverage | Notes |
|---|---:|---|
| Com | 50% | Signal packing, periodic Tx, Rx deadline. |
| PduR | 55% | IF routing with CanNm/CanTp dispatch; TP copy stubs. |
| CanIf | 55% | Tx/Rx + PDU modes + transceiver hooks. |
| CanSM | 45% | Basic state machine + bus-off recovery. |
| ComM | 35% | Requested/current tracking only. |
| Nm | 35% | Request/release + state mirroring + main function. |
| CanNm | 45% | State machine with timers + Tx/Rx indications. |
| CanTp | 40% | Segmentation with timeouts + PduR copy/indications. |
| CanTrcv | 30% | Mode + wakeup polling. |
| Xcp | 5% | Init stub only. |

## Security / Crypto / Time

| Module | Est. Coverage | Notes |
|---|---:|---|
| CryIf | 5% | Init + ProcessJob stub. |
| Csm | 5% | Init + single service stub. |
| Crypto | 5% | Init + ProcessJob stub. |
| KeyM | 5% | Init + LoadKey stub. |
| SecOC | 5% | Init stub only. |
| StbM | 5% | Init stub only. |

## MCAL

| Module | Est. Coverage | Notes |
|---|---:|---|
| Can | 55% | Basic controller/Tx/Rx; missing filters/interrupts. |
| Mcu | 45% | Basic clock/mode/reset only. |
| Port | 50% | Pin init + runtime set. |
| Dio | 45% | Channel/port read/write; no groups. |
| Adc | 45% | Basic group conversion + notification. |
| Pwm | 40% | Duty/period cache; limited channel behavior. |
| Dma | 30% | Memory copy fallback; minimal channel config. |
