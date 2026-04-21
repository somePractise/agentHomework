# Process: Safety Plan & Tailoring

## Purpose
Define safety management planning, tailoring of safety activities, and required evidence.

## Roles
- Accountable: Safety Manager (FuSa)
- Responsible: FuSa
- Consulted: PM, SE, SW/HW leads, QA

## Entry criteria
- Tailoring indicates ISO 26262 applicability.

## Inputs
- Tailoring record
- Project plan
- Applicable safety goals/assumptions (if known)

## Activities
1. Define safety lifecycle scope and interfaces
	 - Responsible / Accountable: FuSa / FuSa
	 - Steps (how to)
		 - Confirm item/system boundary, interfaces, and applicability/tailoring.
		 - Define interfaces to SYS/SW/HW processes and evidence pack structure.
	 - Inputs: tailoring record, project plan
	 - Outputs: scope/interface definitions in safety plan
	 - Verification: review with PM/SE leads
	 - Evidence: safety plan section references + review notes
	 - Decision points: confirm scope and interface ownership

2. Define safety work products and milestones
	 - Responsible / Accountable: FuSa / FuSa
	 - Steps (how to)
		 - Map ISO 26262 work products to gates/milestones (Item Def, HARA, FSC, SSR, TSC, safety reqs/arch, verification, safety case inputs).
		 - Define required reviews and baselines.
	 - Inputs: project plan, gate model
	 - Outputs: milestone/work product schedule in safety plan
	 - Verification: consistency check vs. integrated gate expectations
	 - Evidence: safety plan schedule section
	 - Decision points: confirm feasibility vs. project plan

3. Define confirmation measures and independence requirements
	 - Responsible / Accountable: FuSa + QA / FuSa
	 - Steps (how to)
		 - Identify required confirmation reviews and independence levels per tailoring.
		 - Define triggers (gates, major changes) and required records.
	 - Inputs: tailoring record, org/roles
	 - Outputs: confirmation measures plan content
	 - Verification: QA check for auditability (who/when/record)
	 - Evidence: confirmation measures plan section
	 - Decision points: confirm independent reviewer assignment approach

4. Define tool qualification approach (if needed)
	 - Responsible / Accountable: FuSa with QA / FuSa
	 - Steps (how to)
		 - Identify tools that can impact safety outcomes.
		 - Decide qualification need and approach; reference tool qualification record template.
	 - Inputs: tool inventory, planned lifecycle activities
	 - Outputs: tool qualification approach section
	 - Verification: spot-check tool list against planned safety activities
	 - Evidence: safety plan references
	 - Decision points: qualify / justify not required

5. Baseline safety plan
	 - Responsible / Accountable: CM with FuSa / FuSa
	 - Steps (how to)
		 - Review the plan for completeness and consistency; disposition findings.
		 - Baseline under CM and reference in evidence pack index.
	 - Inputs: safety plan draft
	 - Outputs: baselined safety plan
	 - Verification: QA confirms baselining + index reference
	 - Evidence: baseline record/tag/reference
	 - Decision points: FuSa approves baseline; QA may block if incomplete

## Outputs
- Safety Plan (baseline)
- Confirmation measures plan

## Evidence
- `Template_Safety_Plan.md`

## When to perform
- As soon as tailoring indicates ISO 26262 applicability (before safety analyses begin).
- Revisit on major scope/architecture changes and at each safety-relevant gate.

## Upstream / downstream dependencies (impact)
Upstream
- Integrated tailoring record and project plan.

Downstream
- Item Definition and HARA execution rely on the planned scope and interfaces.
- Confirmation reviews and audits use the plan as the reference for completeness.

## Exit criteria
- Safety plan baselined with milestones, work products, roles, and review requirements.
- Evidence pack index references the plan and planned safety work products.
