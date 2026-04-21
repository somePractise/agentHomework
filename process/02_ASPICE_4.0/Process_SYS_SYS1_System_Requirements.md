# Process: SYS.1 System Requirements

## Purpose
Define how system requirements are elicited, analyzed, documented, reviewed, baselined, and maintained.

## Scope & boundaries
- Covers system-level requirements and their traceability to stakeholder needs.
- Excludes SW/HW detailed requirements authoring (handled by SWE.1 / HWE.1), but includes allocation.

## Roles
- Accountable: Systems Engineer (SE)
- Responsible: SE
- Consulted: PM, SW Lead, HW Lead, Safety, Cyber
- Informed: QA, CM

## Entry criteria
- Gate 0 completed with tailoring record.
- Stakeholder needs and constraints available.

## Inputs
- Stakeholder needs / customer requirements
- Applicable constraints (safety, cybersecurity, regulatory)
- Prior baselines and change requests

## Activities
1. Capture and structure requirements (functional + non-functional)
	 - Responsible / Accountable: SE / SE
	 - Steps (how to)
		 - Create/extend the SyRS using `Template_System_Requirements_Spec.md`.
		 - Convert stakeholder needs into clear, testable system requirements.
		 - Record assumptions, constraints, and rationale for derived requirements.
	 - Inputs: stakeholder needs, constraints, prior baselines
	 - Outputs: SyRS draft requirements set
	 - Verification: author self-check for clarity/testability
	 - Evidence: SyRS working draft (version-controlled)
	 - Decision points: none (drafting iteration as needed)

2. Classify, prioritize, and define acceptance criteria
	 - Responsible / Accountable: SE / SE
	 - Steps (how to)
		 - Assign unique identifiers and classify by type (functional, performance, safety, cyber, regulatory).
		 - Define acceptance criteria and the intended verification method for each requirement.
		 - Prioritize for release planning (in coordination with PM where needed).
	 - Inputs: SyRS draft
	 - Outputs: classified/prioritized requirements with acceptance criteria
	 - Verification: spot-check for measurability and verification method completeness
	 - Evidence: updated SyRS fields populated
	 - Decision points: PM/SE agree priority and release relevance where contested

3. Allocate requirements to SW/HW (where applicable)
	 - Responsible / Accountable: SE with SW/HW leads / SE
	 - Steps (how to)
		 - Identify which requirements are implemented in SW, HW, or both.
		 - Record allocation, interfaces, and assumptions (including supplier interfaces if applicable).
		 - Confirm ownership for downstream derivation (SWE.1/HWE.1).
	 - Inputs: classified requirements, system architecture constraints (if available)
	 - Outputs: allocation entries in SyRS (and/or allocation table)
	 - Verification: allocation coverage check (no unowned implementable requirement)
	 - Evidence: allocation record embedded in SyRS
	 - Decision points: SE resolves allocation conflicts with SW/HW leads

4. Establish traceability to stakeholder needs
	 - Responsible / Accountable: SE / SE
	 - Steps (how to)
		 - Link each system requirement to one or more stakeholder needs.
		 - Confirm bidirectional trace (needs ↔ requirements) and identify gaps.
	 - Inputs: stakeholder needs, SyRS
	 - Outputs: trace links (needs ↔ requirements)
	 - Verification: traceability completeness check
	 - Evidence: trace links in the chosen trace mechanism (tool link or recorded references)
	 - Decision points: none

5. Review and resolve findings
	 - Responsible / Accountable: SE / SE
	 - Steps (how to)
		 - Conduct a requirements review using `Checklist_Requirements_Review.md`.
		 - Record findings, owners, and due dates; resolve or formally accept deviations.
	 - Inputs: SyRS draft, trace links
	 - Outputs: reviewed SyRS; findings disposition
	 - Verification: checklist completed; findings dispositioned
	 - Evidence: completed checklist + review record/PR approvals
	 - Decision points: SE accepts/defers findings; QA may escalate systemic issues

6. Baseline requirements under configuration control
	 - Responsible / Accountable: CM / CM
	 - Steps (how to)
		 - Create a baseline record using `Template_Baseline_Record.md`.
		 - Tag/reference the baseline and ensure it is reproducible.
	 - Inputs: reviewed SyRS
	 - Outputs: baselined SyRS reference (tag/baseline record)
	 - Verification: baseline reproducibility spot-check
	 - Evidence: baseline record + tag/reference
	 - Decision points: CM confirms baseline completeness before publishing

7. Manage changes via change request and impact assessment
	 - Responsible / Accountable: PM/SE (change owner varies) / PM
	 - Steps (how to)
		 - Record the change request/work item and perform impact assessment (scope, safety/cyber, verification).
		 - Update SyRS, re-run review as needed, and re-baseline.
	 - Inputs: change request, prior baseline
	 - Outputs: updated requirements baseline (or documented no-change decision)
	 - Verification: impacted trace links updated; required re-reviews completed
	 - Evidence: change record + updated baseline record
	 - Decision points: PM approves scope/schedule impact; SE approves technical content

## Outputs
- System Requirements Specification (baseline)
- Requirements review record
- Traceability links (needs ↔ requirements)

## Verification
- Requirements review checklist completed.
- QA spot-check for completeness and traceability.

## Evidence
- `Template_System_Requirements_Spec.md`
- `Checklist_Requirements_Review.md`
- Baseline record + tag

## When to perform
- New project or major change: during Phase 1 (Gate 1).
- Minor change: when a change request indicates requirements impact; otherwise record rationale in impact assessment.

## Upstream / downstream dependencies (impact)
Upstream inputs
- Tailoring record and project scope (Gate 0 output)
- Stakeholder needs and constraints

Downstream consumers
- SWE.1/HWE.1 derive SW/HW requirements from allocation.
- SYS.2 architecture uses stable requirements to decompose and define interfaces.
- Verification planning uses acceptance criteria and verification method fields.

## Exit criteria (done means)
- SyRS reviewed with findings dispositioned.
- Requirements are uniquely identified, testable, and include acceptance criteria.
- Allocation to SW/HW captured where applicable.
- Traceability (needs ↔ requirements) established.
- Baseline record + tag/reference created.
