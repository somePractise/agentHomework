# Activity Dependencies & Flow (How activities impact each other)

## Purpose
Make the integrated lifecycle executable by explicitly defining upstream/downstream dependencies for the core activity chain.

## Core chain (canonical)
Stakeholder needs → System requirements → SW/HW requirements → Architectures/design → Implementation → Unit verification → Integration verification → System verification → Release readiness → Operation/maintenance

---

## Phase 0: Initiation
Activities
1) Create Tailoring Record
- Upstream inputs: customer request / business need
- Downstream impacts: defines required gates, required work products, and which annex deliverables apply
- If wrong/absent: later reviews fail due to missing evidence

2) Create Evidence Pack Index (skeleton)
- Upstream inputs: tailoring record
- Downstream impacts: forces naming/locations early so evidence is not lost

3) Establish roles and review cadence
- Upstream inputs: project plan draft
- Downstream impacts: defines who is accountable at each gate

---

## Phase 1: Requirements
1) Capture System Requirements (SYS.1)
- Upstream inputs: stakeholder needs
- Downstream impacts: allocation seeds SWE.1/HWE.1 and architecture decisions; verification planning depends on acceptance criteria

2) Allocate/derive SW and HW Requirements (SWE.1/HWE.1)
- Upstream inputs: baselined system requirements
- Downstream impacts: SW/HW architecture must satisfy allocated requirements; traceability must connect allocations

3) Requirements Review + Baselining
- Upstream inputs: draft requirements specs
- Downstream impacts: architecture can only be baselined against stable requirements; change control is enforced after baseline

---

## Phase 2: Architecture & Design
1) System Architecture (SYS.2)
- Upstream: requirements baseline
- Downstream: defines integration strategy and verification approach; allocates to SW/HW designs

2) SW Architecture & Design (SWE.2)
- Upstream: SW requirements baseline
- Downstream: implementation tasks and unit tests are derived from design; integration plan depends on interfaces

3) HW Architecture/Design (HWE.2)
- Upstream: HW requirements baseline
- Downstream: HW verification strategy; system integration constraints

4) Architecture Review + Baselining
- Impact: locks interfaces; prevents uncontrolled integration failures

---

## Phase 3: Implementation & Unit Verification
1) Implement (SWE.3)
- Upstream: design baseline
- Downstream: unit verification must reflect code changes; integration depends on buildable increments

2) Unit Verification (SWE.4)
- Upstream: implemented units
- Downstream: integration starts only when unit verification exit criteria met (tailored exceptions recorded)

---

## Phase 4: Integration & Verification
1) SW Integration & Integration Verification (SWE.5)
- Upstream: unit-verified units + architecture
- Downstream: provides integrated SW item for system integration; defect backlog stabilization

2) System Integration & Verification (SYS.3)
- Upstream: integrated SW/HW + system architecture
- Downstream: release readiness uses system verification evidence; residual risk must be documented

---

## Phase 5: Qualification & Release
1) Qualification (tailored) (SWE.6 + project)
- Upstream: integration verification evidence
- Downstream: final release decision and delivery package

2) Release Readiness & Baselining
- Upstream: completed verification reports, open defect disposition
- Downstream: operations/maintenance uses the baseline tag and release notes

---

## Phase 6: Operation & Maintenance
1) Incident/Defect handling (SUP.9 + cyber/ISMS)
- Upstream: field reports/logs
- Downstream: change requests and patch release records

2) Secure update/patch management (cyber)
- Upstream: fix verified
- Downstream: updated baselines and updated evidence packs

---

## Change impact rule
Any change to a baselined artifact must trigger an impact assessment across:
- Requirements, architecture/design, code, tests, safety/cyber annex artifacts, baselines.
