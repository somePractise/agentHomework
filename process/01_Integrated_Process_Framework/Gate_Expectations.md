# Gate Expectations (What is expected at each gate)

## Purpose
Provide a single, auditable definition of what each lifecycle gate means, what must be presented, and what “pass” looks like.

How to use
- Use alongside: `01_Integrated_Process_Framework/Gate_Model.md` (entry/exit evidence)
- Use with: `11_Audit_Pack/Evidence_Pack_Index_Template.md` as the gate agenda
- Gate meeting script (agenda): `11_Audit_Pack/Gate_Package_Agenda.md`
- Use with role checklists in `00_Governance/Role_Playbooks/`

---

## Gate 0 — Initiation
Goal
- Start the work under control with tailoring, governance, and evidence structure.

Expected inputs
- Business need/customer request
- Named PM and core roles assigned

Expected outputs (minimum)
- Tailoring record approved
- Project plan draft with milestones and gate schedule
- Evidence pack index created (skeleton)

Pass criteria (typical)
- Tailoring identifies applicable annexes (Safety/Cyber/CL4) and independence approach
- Evidence pack index exists and is owned/maintained

---

## Gate 1 — Requirements Baseline
Goal
- Baseline requirements with review evidence and traceability.

Expected inputs
- Stakeholder needs and constraints
- Tailoring and gate schedule

Expected outputs (minimum)
- Baselined system requirements (and SW/HW requirements where applicable)
- Requirements review record(s)
- Traceability established (needs ↔ requirements)

Pass criteria (typical)
- Requirements are testable (acceptance criteria present)
- Review findings are dispositioned or planned with owners/dates

Safety/Cyber add-ons (if applicable)
- Safety requirements direction established (HARA/FSC path)
- Cyber requirements direction established (TARA/CSR path)

---

## Gate 2 — Architecture Baseline
Goal
- Baseline architecture/design that satisfies requirements and supports verification.

Expected inputs
- Baselined requirements

Expected outputs (minimum)
- Baselined system architecture (and SW/HW architecture/design as applicable)
- Architecture review record(s)
- Updated traceability (requirements ↔ architecture)

Pass criteria (typical)
- Interfaces and allocations are defined
- Verification strategy is feasible against the architecture

Safety/Cyber add-ons (if applicable)
- Safety mechanisms/constraints represented in architecture
- Cyber controls represented in architecture

---

## Gate 3 — Implementation Readiness / Unit Verification
Goal
- Demonstrate disciplined implementation with unit-level evidence and trace links.

Expected inputs
- Baselined design
- Controlled change requests/work items

Expected outputs (minimum)
- Code review evidence
- Unit test spec and unit test report
- Updated traceability (design ↔ code ↔ unit tests)

Pass criteria (typical)
- No unreviewed changes in the baseline
- Unit tests cover key behaviors and safety/cyber relevant code paths as applicable

---

## Gate 4 — Integration & Verification Completion
Goal
- Demonstrate integrated verification evidence and known residual risks.

Expected inputs
- Integrated builds and controlled environments

Expected outputs (minimum)
- Integration test plan and report(s)
- System verification report (as applicable)
- Defect status, disposition, and residual risk statement

Pass criteria (typical)
- Required verification evidence exists and is linked to requirements
- Known issues have documented dispositions/acceptances

Safety/Cyber add-ons (if applicable)
- Safety validation readiness or execution evidence as planned
- Cyber V&V evidence and case evidence updates as planned

---

## Gate 5 — Release Readiness
Goal
- Make a controlled release decision with complete evidence and reproducible baseline.

Expected inputs
- Verification evidence complete
- Release scope and constraints

Expected outputs (minimum)
- Completed release readiness checklist
- Release notes and delivery package references
- Baseline/tag record
- Evidence pack index complete

Pass criteria (typical)
- Approvals obtained (PM, QA, plus FuSa/Cyber as applicable)
- Evidence pack index points to all required artifacts for the release scope

Safety add-ons (if applicable)
- Safety Case baselined and referenced
- Safety validation report available (as planned)
- FSA report available where tailored/required

Cyber add-ons (if applicable)
- Cybersecurity case evidence complete and referenced

CL4 add-ons (if applicable)
- Quantitative status report demonstrates management by quantitative signals

---

## Gate 6 — Operations (if applicable)
Goal
- Maintain controlled changes, incident response, and continual improvement post-release.

Expected outputs (minimum)
- Incident/vulnerability records
- Patch/update release records
- CAPA evidence for systemic issues

Pass criteria (typical)
- Changes remain traceable and baselined
- Evidence is retained and linkable in the evidence pack index
