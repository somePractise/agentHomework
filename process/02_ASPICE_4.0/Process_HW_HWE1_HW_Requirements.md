# Process: HWE.1 Hardware Requirements (Tailored)

## Purpose
Define hardware requirements allocated from system requirements and derived constraints.

## Roles
- Accountable: HW Lead
- Responsible: HW engineers

## Entry criteria
- System architecture and allocations exist.

## Outputs
- HW Requirements Spec
- Review record

## Evidence
- `Template_HW_Requirements_Spec.md`
- Requirements review checklist

## When to perform
- After SYS requirements allocation and before HW architecture baseline.

## Activities
1. Confirm allocated scope and constraints
	 - Responsible / Accountable: HW Lead / HW Lead
	 - Steps (how to)
		 - Collect allocated SYS requirements and constraints (safety/cyber/regulatory as applicable).
		 - Confirm HW boundary and interfaces from SYS.2.
	 - Inputs: SyRS allocation, system architecture constraints
	 - Outputs: HW scope statement and assumptions
	 - Verification: completeness check with SE
	 - Evidence: referenced allocation list/notes
	 - Decision points: HW Lead confirms scope and escalates gaps

2. Draft HW requirements
	 - Responsible / Accountable: HW engineers / HW Lead
	 - Steps (how to)
		 - Create/extend `Template_HW_Requirements_Spec.md`.
		 - Write requirements with acceptance criteria and verification method.
	 - Inputs: allocated requirements, constraints
	 - Outputs: HW requirements draft
	 - Verification: self-check for testability
	 - Evidence: HW requirements spec draft
	 - Decision points: HW Lead approves ready-for-review

3. Establish traceability (SYS ↔ HW)
	 - Responsible / Accountable: HW Lead / HW Lead
	 - Steps (how to)
		 - Link SYS requirements to HW requirements; record derived rationale.
	 - Inputs: SyRS and HW requirements
	 - Outputs: trace links
	 - Verification: trace coverage spot-check
	 - Evidence: trace links (tool refs or mapping)
	 - Decision points: none

4. Review and baseline
	 - Responsible / Accountable: HW Lead + QA / HW Lead
	 - Steps (how to)
		 - Perform requirements review using the requirements review checklist.
		 - Disposition findings and baseline under CM.
	 - Inputs: HW requirements draft + trace links
	 - Outputs: baselined HW requirements + review record
	 - Verification: checklist completed and findings dispositioned
	 - Evidence: completed checklist + baseline record/tag/reference
	 - Decision points: QA may block baseline if criteria unmet

## Upstream / downstream dependencies (impact)
Upstream
- SYS.1 and SYS.2 outputs (allocation/constraints).

Downstream
- HWE.2 architecture and HWE.3 verification derive from HW requirements.

## Exit criteria
- HW requirements reviewed and baselined.
- Traceability to SYS requirements is complete.
