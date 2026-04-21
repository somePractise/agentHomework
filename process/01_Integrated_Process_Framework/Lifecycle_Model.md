# Lifecycle Model (Integrated)

## Purpose
Define the company lifecycle model used for planning, execution, reviews, evidence capture, and auditability across ASPICE, Functional Safety, Cybersecurity, and QMS.

## Scope
Applies to all projects and changes (new development, feature updates, maintenance, defect fixes). Tailoring is governed by `Tailoring_Model.md`.

## Lifecycle Phases
### 0. Initiation (Gate 0)
- Define project context, stakeholders, scope, constraints.
- Establish tailoring decision, roles, tooling baseline, and evidence pack structure.

### 1. Requirements (Gate 1)
- System requirements (and allocated SW/HW requirements).
- Safety and cybersecurity requirement hooks where applicable.

### 2. Architecture & Design (Gate 2)
- System architecture, SW architecture, HW architecture/design.
- Ensure traceability from requirements to architecture.

### 3. Implementation & Unit Verification (Gate 3)
- Implementation with code review evidence.
- Unit verification evidence per unit test strategy.

### 4. Integration & Verification (Gate 4)
- SW integration and integration verification.
- System integration and system verification.

### 5. Qualification, Release & Acceptance (Gate 5)
- Qualification testing (project-tailored).
- Release readiness and delivery package.

### 6. Operation & Maintenance (Gate 6, as applicable)
- Incidents, vulnerabilities, problem resolution, patch/update management.

## Common Requirements (All Phases)
- Configuration management and baselining
- Change control with impact assessment
- Problem resolution, RCA/CAPA linkage
- Measurement and reporting
- Quality assurance checks and library QA

## Entry/Exit Criteria
Entry/exit criteria are defined per gate in `Gate_Model.md`.

## Evidence
Evidence expectations are defined in `Evidence_Model.md`.
