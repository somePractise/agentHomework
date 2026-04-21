# Product Scope (Certification Baseline)

Date: 2026-02-07

Purpose
This document defines the **certification baseline scope** for this product. It is the single source of truth for:
- which modules are *in-scope* for TÜV submission;
- which variants are supported (target TriCore vs host/SIL);
- which work products must be complete (SRS/SWAD/SWDD/SWUT + evidence).

Declared baselines
- AUTOSAR Classic Platform: R24-11 (repo target)
- Process work-products: Automotive SPICE (see `docs/aspice/`)
- Safety standard: TBD by program (if ISO 26262 applies, record ASIL and safety goals here)

Variants
- Target: Infineon TriCore TC377
- Host/SIL: Linux/Windows build using host mocks where required

Scope table

Legend
- In Scope: YES means the module must be complete and evidenced for TÜV submission.
- Variant: TARGET, HOST, or BOTH.

| Module | In Scope | Variant | Owner (agent) | Primary code location | Notes |
|---|---|---|---|---|---|
| Adc | YES | BOTH | Agent-ReqLead | src/Adc, mcal/TC3xx/Adc | Host uses mocks for unit tests. |
| App | YES | TARGET | Agent-ArchLead | src/App | Demo app behavior must match SYS requirements. |
| Board | YES | TARGET | Agent-DesignLead | src/Board, target/ | Board bring-up evidence required. |
| BswM | YES | BOTH | Agent-ReqLead | src/BswM | Mode arbitration requirements must be defined. |
| Can | YES | BOTH | Agent-DesignLead | src/Can, mcal/TC3xx/Can | MCAL + BSW wrapper responsibilities clarified in SWDD. |
| CanIf | YES | BOTH | Agent-ReqLead | src/CanIf | Interfaces to Can, PduR, Det, CanTrcv. |
| CanNm | YES | BOTH | Agent-ReqLead | src/CanNm | State machine completeness required for scope claim. |
| CanSM | YES | BOTH | Agent-ReqLead | src/CanSM | Bus-off + timers + ComM/Nm integration. |
| CanTp | YES | BOTH | Agent-ReqLead | src/CanTp | ISO-TP behavior fully specified and verified for chosen options. |
| CanTrcv | YES | BOTH | Agent-ReqLead | src/CanTrcv | Wakeup validation and mode control required. |
| Com | YES | BOTH | Agent-ReqLead | src/Com | Signal packing/unpacking + timing requirements. |
| ComM | YES | BOTH | Agent-ReqLead | src/ComM | User/channel arbitration per chosen profile. |
| CryIf | YES | HOST | Agent-SafetyCompliance | src/CryIf | If included, must not remain stub-only. If excluded, change In Scope=NO. |
| Crypto | YES | HOST | Agent-SafetyCompliance | src/Crypto | Same rule as above. |
| Csm | YES | HOST | Agent-SafetyCompliance | src/Csm | Same rule as above. |
| Dem | YES | BOTH | Agent-ReqLead | src/Dem | DTC/event memory scope must be explicit. |
| Det | YES | BOTH | Agent-ReqLead | src/Det | Error reporting policy and hooks. |
| Dio | YES | BOTH | Agent-ReqLead | src/Dio, mcal/TC3xx/Dio | Channel/port/group scope defined. |
| Dma | YES | BOTH | Agent-ReqLead | src/Dma, mcal/TC3xx/Dma | DMA channel behavior and fallbacks. |
| EcuM | YES | BOTH | Agent-ArchLead | src/EcuM | Startup/shutdown/wakeup sequences. |
| KeyM | YES | HOST | Agent-SafetyCompliance | src/KeyM | If included, must be complete; otherwise exclude. |
| Mcu | YES | BOTH | Agent-ReqLead | src/Mcu, mcal/TC3xx/Mcu | Clock/mode/reset and safety constraints. |
| Nm | YES | BOTH | Agent-ReqLead | src/Nm | Nm↔CanNm coordination defined for profile. |
| Os | YES | BOTH | Agent-ArchLead | src/Os, src/SchM | Scheduling model, ISR model, protection scope. |
| PduR | YES | BOTH | Agent-ArchLead | src/PduR | Routing groups and TP/IF behavior specified. |
| Port | YES | BOTH | Agent-ReqLead | src/Port, mcal/TC3xx/Port | Pin init + runtime set scope. |
| Pwm | YES | BOTH | Agent-ReqLead | src/Pwm, mcal/TC3xx/Pwm | Channel behavior, notifications. |
| Rte | YES | BOTH | Agent-ArchLead | src/Rte | RTE generation/handwritten policy defined. |
| SchM | YES | BOTH | Agent-DesignLead | src/SchM | Exclusive area strategy defined for HOST/TARGET. |
| SecOC | YES | HOST | Agent-SafetyCompliance | src/SecOC | If included, must be complete; otherwise exclude. |
| StbM | YES | HOST | Agent-SafetyCompliance | src/StbM | Time base + sync scope. |
| Std_Types | YES | BOTH | Agent-CM_QA | src/Std_Types | Types + compiler abstraction policy. |
| WdgIf | YES | BOTH | Agent-ReqLead | src/WdgIf | Hardware vs stub scope must be explicit. |
| WdgM | YES | BOTH | Agent-ReqLead | src/WdgM | Supervision graphs and reactions in scope. |
| Xcp | YES | HOST | Agent-ReqLead | src/Xcp | If included, must not remain stub-only. |

Completion rules
- Any module marked In Scope=YES must have:
  - `docs/SRS/<Module>.md`
  - `docs/SWAD/<Module>.md`
  - `docs/SWDD/<Module>.md`
  - `docs/SWUT/<Module>.md`
  - trace entries in the product traceability matrix under `evidence/03_Requirements_Architecture/`.
