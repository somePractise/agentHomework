# Roles & Competence Definitions (Integrated)

## Purpose
Define standard roles used across the integrated lifecycle, including responsibilities, required competence, and typical handoffs.

## Scope
Applies to all projects and evidence packs; tailored roles are permitted but must map back to these baseline roles.

## Role catalog rules
- Every person on a project must be assigned to one or more roles below.
- Tailored or project-specific titles (e.g., "Feature Owner") must map to these roles for audit navigation.
- Where independence is required, the independent reviewer/assessor must not be the author/implementer of the work product being evaluated.

---

## Role: Project Manager (PM)
Responsibilities
- Accountable for delivery governance: scope, schedule, resources, risks, customer communication.
- Ensures tailoring is completed and gates are planned/executed.
- Ensures evidence pack index exists and is kept current.
Competence
- Planning, risk management, stakeholder management, audit-aware delivery.
Key handoffs
- Receives engineering estimates/risks; provides commitments and review cadence.

## Role: Systems Engineer (SE)
Responsibilities
- Accountable for system requirements integrity, allocation, system architecture coherence.
- Maintains end-to-end traceability at system level.
Competence
- Requirements engineering, architecture, interface definition, verification strategy.
Key handoffs
- Allocates requirements to SW/HW leads; provides verification intents to V&V.

## Role: Software Lead (SW Lead)
Responsibilities
- Accountable for SWE.1–SWE.6 execution and software work products.
- Ensures coding, reviews, unit/integration verification evidence.
Competence
- SW architecture/design, implementation practices, test strategy.
Key handoffs
- Receives allocated requirements; delivers integrated SW items and verification evidence.

## Role: Hardware Lead (HW Lead)
Responsibilities
- Accountable for HW requirements, design, and verification evidence where HW scope exists.
Competence
- HW requirements/design, verification methods, integration constraints.
Key handoffs
- Receives allocations from system architecture; delivers HW verification evidence to SYS integration.

## Role: Verification & Validation Lead (V&V)
Responsibilities
- Accountable for integration/verification planning and reporting across SW and system levels.
- Ensures tests demonstrate requirement satisfaction.
Competence
- Test planning, traceability-based coverage, reporting, defect triage.
Key handoffs
- Receives architectures and requirements; returns test evidence and residual risk status.

## Role: Quality Assurance (QA)
Responsibilities
- Accountable for process compliance checks and library QA checks.
- Owns internal audit readiness and nonconformity handling process governance.
Competence
- Process auditing, compliance evidence, CAPA workflows.
Key handoffs
- Receives gate packages; produces findings and verifies closure.

## Role: Configuration Manager (CM)
Responsibilities
- Accountable for configuration identification, baseline records, status accounting.
- Ensures releases are reproducible and evidence is versioned.
Competence
- Version control, baselining, release management discipline.
Key handoffs
- Receives baseline candidates; issues baseline records/tags.

## Role: Safety Manager (FuSa) (if applicable)
Responsibilities
- Accountable for safety planning, safety work products, and confirmation measures.
- Ensures safety requirements integrate into engineering artifacts.
Competence
- ISO 26262 lifecycle knowledge, hazard analysis, independence/confirmation concepts.
Key handoffs
- Provides safety constraints and approvals at gates for safety-relevant projects.

## Role: Cybersecurity Manager (Cyber) (if applicable)
Responsibilities
- Accountable for cybersecurity planning, TARA, CSRs, cybersecurity case and ops evidence.
- Ensures cyber requirements integrate into engineering artifacts.
Competence
- ISO/SAE 21434 lifecycle knowledge, risk assessment, controls and evidence.
Key handoffs
- Provides cybersecurity constraints and approvals at gates for cyber-relevant projects.

## Role: ISMS Owner (ISO 27001)
Responsibilities
- Accountable for organization security evidence processes (risk/asset/supplier/incident).
Competence
- ISO 27001 controls/evidence orientation.
Key handoffs
- Provides security evidence expectations and verifies required records exist.

## Role: Customer Representative / Product Owner (Cust)
Responsibilities
- Provides requirements, acceptance criteria, and final acceptance decisions.
Competence
- Product domain knowledge, acceptance judgment.
Key handoffs
- Reviews requirements and release readiness where contractually required.

---

## Role: Software Developer / Engineer (SW Dev)
Responsibilities
- Implements software changes in line with baselined requirements/design.
- Produces unit-level verification evidence and maintains trace links to changes.
Competence
- Implementation, unit testing, secure/safe coding practices as applicable, tool usage.
Key handoffs
- Receives tasks/changes from SW Lead; provides reviewed code + unit evidence to V&V/SW Lead.

## Role: Test Engineer / Integration Engineer (Test)
Responsibilities
- Executes integration/system test procedures as assigned; ensures results are recorded and reproducible.
- Maintains traceability from tests to requirements and defects.
Competence
- Test execution discipline, environment control, defect reporting, evidence retention.
Key handoffs
- Receives plans from V&V Lead; returns results, logs, and defect reports.

## Role: Release Manager (RM) (may be performed by SW Lead or CM)
Responsibilities
- Coordinates release readiness activities and ensures required approvals are obtained.
- Ensures release notes and release evidence references are complete.
Competence
- Release planning, checklist discipline, cross-team coordination.
Key handoffs
- Receives readiness inputs from Leads/QA/FuSa/Cyber; coordinates CM baselines and publication.

## Role: Independent Reviewer (IR)
Responsibilities
- Performs independent reviews (requirements/architecture/safety/cyber confirmation) per plan and checklists.
- Records findings with evidence references and verifies closure.
Competence
- Review method competence; domain knowledge appropriate to the artifact.
Key handoffs
- Provides review records to QA/FuSa/Cyber/PM for gate decisions.

## Role: Independent Assessor (IA) (e.g., for Functional Safety Assessment)
Responsibilities
- Performs an independent assessment of the defined scope and issues a conclusion and findings.
Competence
- Assessment competence; applicable standard knowledge (e.g., ISO 26262 for FSA).
Key handoffs
- Provides assessment report to FuSa/PM/QA for release decision support.

## Role mapping guidance
- SW Lead and SW Dev map to the "SW" role in RACI matrices.
- V&V Lead and Test Engineer map to the "V&V" role in RACI matrices.
- Release Manager maps to PM/CM/SW depending on who performs the responsibilities.
- Independent Reviewer/Assessor are reviewers and do not replace accountability of the artifact owner.

## Minimum independence rules (tailored)
- Requirements and architecture reviews must include at least one independent reviewer (not the author).
- Safety confirmation measures and cybersecurity case approval follow tailoring and applicable annex rules.

Additional guidance (typical)
- For ASIL C/D projects, confirmation reviews and FSA independence expectations must be explicitly stated in the safety plan.
- For cybersecurity case approval, independence expectations must be explicitly stated in the cybersecurity plan.
