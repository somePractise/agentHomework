# ASPICE 4.0 Project Process Definition

## Purpose
Define and apply an ASPICE 4.0 aligned process for this AUTOSAR Classic Platform project. This process targets work products and evidence for all modules.

## Reference Model
- Automotive SPICE 4.0 (Process Reference Model and Process Assessment Model)
- Scope: SYS.2, SYS.3, SWE.1, SWE.2, SWE.3, SWE.4, SWE.5, SWE.6, SUP.1, SUP.8, SUP.9, MAN.3, MAN.5

## Roles
- Process Owner: defines and maintains process compliance
- Architect: system and software architecture
- Module Owner: requirements, design, implementation per module
- Verifier: unit and integration test design and execution
- QA: audits, review records, and compliance tracking

## Process Steps (Applied)
1. Requirements (SYS.2, SWE.1)
   - Capture module requirements in docs/aspice/modules/*.md
   - Ensure requirement IDs and trace links to system requirements
2. Architecture (SYS.3, SWE.2)
   - Define interfaces and dependencies in module evidence files
3. Detailed Design (SWE.3)
   - Document major algorithms and data flows in module evidence files
4. Implementation and Unit Verification (SWE.4, TIC)
   - Implement modules in src/ and mcal/
   - Provide unit test cases and code in tests/unit/
   - Record evidence in evidence/04_Implementation_Verification/TIC-WP-440_UTS.md and TIC-WP-445_UTR.md
5. Integration Verification (SWE.5)
   - Define integration scenarios in evidence/04_Implementation_Verification/TIC-WP-450_ITP.md
   - Record evidence in evidence/04_Implementation_Verification/TIC-WP-452_SITR.md
6. Qualification Verification (SWE.6)
   - Define qualification scenarios in evidence/04_Implementation_Verification/TIC-WP-460_SQTP.md
   - Record evidence in evidence/04_Implementation_Verification/TIC-WP-462_SQTR.md
7. Support Processes (SUP.1/8/9)
   - QA plan, CM plan, and problem resolution plan in docs/aspice/

## Entry/Exit Criteria
- Entry: Feasibility and module list approved; configuration model defined
- Exit: All modules have evidence docs, unit tests defined, integration tests defined, and change log updated

## Evidence and Traceability Rules
- Every module must have a module evidence file in docs/aspice/modules/
- Requirements must be traceable to design, implementation, and tests
- Tests must have IDs and expected results

## Review Records
- Capture review status in docs/aspice/CHANGE_LOG.md
