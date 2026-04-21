# Process: SWE.1 Software Requirements

## Purpose
Define and baseline software requirements allocated from system requirements and derived SW requirements.

## Roles
- Accountable: SW Lead
- Responsible: SW Lead / SW engineers
- Consulted: SE, Safety, Cyber, V&V
- Informed: QA, CM

## Entry criteria
- System requirements baseline exists (or change request defines scope).

## Inputs
- Allocated system requirements
- Safety/cyber requirements (as applicable)

## Activities
1. Derive SW requirements with clear acceptance criteria
	 - Responsible / Accountable: SW engineers / SW Lead
	 - Steps (how to)
		 - Start from allocated SYS requirements and applicable safety/cyber constraints.
		 - Write SW requirements as testable statements with acceptance criteria and verification method.
		 - Record rationale for derived SW requirements.
	 - Inputs: allocated SYS requirements, constraints
	 - Outputs: SRS draft requirements set
	 - Verification: self-check for clarity/testability
	 - Evidence: `Template_Software_Requirements_Spec.md` draft
	 - Decision points: SW Lead confirms scope coverage

2. Ensure consistency and feasibility
	 - Responsible / Accountable: SW Lead / SW Lead
	 - Steps (how to)
		 - Check for conflicts, ambiguous statements, and infeasible constraints.
		 - Resolve conflicts with SE and architecture owners; update assumptions.
	 - Inputs: SRS draft, system constraints
	 - Outputs: updated SRS with resolved conflicts
	 - Verification: feasibility review notes captured
	 - Evidence: review notes/PR comments where applicable
	 - Decision points: SW Lead decides final wording/feasibility resolution

3. Establish traceability (SYS req ↔ SW req)
	 - Responsible / Accountable: SW Lead / SW Lead
	 - Steps (how to)
		 - Link each SW requirement to its parent SYS requirement(s).
		 - Ensure bidirectional trace and record derived requirement rationale.
	 - Inputs: SyRS allocation, SRS
	 - Outputs: trace links SYS ↔ SW
	 - Verification: traceability coverage spot-check
	 - Evidence: trace links (tool references or documented mapping)
	 - Decision points: none

4. Review and baseline under CM
	 - Responsible / Accountable: SW Lead + QA / SW Lead
	 - Steps (how to)
		 - Review using `Checklist_Software_Requirements_Review.md`.
		 - Disposition findings; baseline under CM control.
	 - Inputs: SRS draft + trace links
	 - Outputs: baselined SRS + review record
	 - Verification: checklist completed; baseline reproducibility
	 - Evidence: completed checklist + baseline record/tag/reference
	 - Decision points: SW Lead approves baseline; QA may block if criteria unmet

## Outputs
- SW Requirements Specification (baseline)
- SW requirements review record

## Evidence
- `Template_Software_Requirements_Spec.md`
- `Checklist_Software_Requirements_Review.md`

## When to perform
- After system requirements allocation is available (Gate 1) and before SW architecture baseline (Gate 2).

## Upstream / downstream dependencies (impact)
Upstream
- SYS.1 SyRS baseline and allocation.

Downstream
- SWE.2 architecture/design must satisfy SRS.
- Verification planning uses verification method and acceptance criteria fields.

## Exit criteria
- SRS reviewed and baselined.
- Traceability to SYS requirements is complete.
