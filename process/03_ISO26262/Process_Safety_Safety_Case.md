# Process: Safety Case (ISO 26262)

## Purpose
Create and maintain a Safety Case that provides a structured argument, supported by evidence, that the item/system is acceptably safe for release within defined assumptions.

## Roles
- Accountable: FuSa
- Responsible: FuSa (with contributions from SE/SW/HW Leads, V&V, QA, CM)
- Consulted: PM, independent reviewers (as tailored)

## Entry criteria
- Safety plan and tailoring are baselined.
- Core safety work products are available at least in draft (HARA, FSC, SSR/TSC, safety requirements and architectures).

## Inputs
- Safety plan and tailoring record
- Item definition, HARA, FSC, SSR, TSC
- HW/SW safety requirements and architecture/mechanisms
- Verification/validation plans and reports
- Confirmation review records
- Tool qualification records (as applicable)
- Evidence pack index

## Activities
1. Define the Safety Case scope and top-level claims
	 - Responsible / Accountable: FuSa / FuSa
	 - Steps (how to)
		 - Confirm release scope (item/system version/baseline) and assumptions/constraints.
		 - Define top-level safety claim(s) aligned to safety goals and operating assumptions.
	 - Inputs: safety plan, item definition, HARA
	 - Outputs: Safety Case outline (claims and structure)
	 - Verification: sanity-check with SE/SW/HW Leads and QA
	 - Evidence: Safety Case outline captured in the Safety Case document
	 - Decision points: accept scope/claims for this release or re-scope

2. Establish evidence mapping (claims → evidence)
	 - Responsible / Accountable: FuSa / FuSa
	 - Steps (how to)
		 - For each claim/sub-claim, identify the required work products and records.
		 - Ensure each evidence item has a baseline/version and a storage reference.
		 - Ensure the evidence pack index points to every referenced artifact.
	 - Inputs: work product list, evidence pack index
	 - Outputs: evidence map inside Safety Case
	 - Verification: QA checks references are auditable (stable IDs, baselines)
	 - Evidence: evidence references in `Template_Safety_Case.md`
	 - Decision points: evidence gaps accepted as actions vs. gate hold

3. Build the argument and address safety analyses
	 - Responsible / Accountable: FuSa with Leads / FuSa
	 - Steps (how to)
		 - Populate lifecycle completeness, traceability, V&V, and analysis sections.
		 - Summarize key analysis outcomes (FTA/FMEDA/DFA as tailored) and link full reports.
		 - Identify residual risks and required acceptances.
	 - Inputs: safety work products, analysis reports, V&V evidence
	 - Outputs: Safety Case draft
	 - Verification: cross-check consistency vs. baselined artifacts
	 - Evidence: Safety Case draft under CM
	 - Decision points: draft acceptable for confirmation review

4. Perform Safety Case review (confirmation)
	 - Responsible / Accountable: Independent reviewer (as tailored) / FuSa
	 - Steps (how to)
		 - Conduct a confirmation review of the Safety Case for completeness, consistency, and evidence adequacy.
		 - Record findings with owners and due dates; ensure closure evidence is referenced.
	 - Inputs: Safety Case draft, evidence pack index
	 - Outputs: reviewed Safety Case and findings
	 - Verification: findings are traceable and actionable
	 - Evidence: `Template_Confirmation_Review_Record.md`
	 - Decision points: accept / rework / gate hold

5. Baseline and maintain the Safety Case
	 - Responsible / Accountable: FuSa with CM / FuSa
	 - Steps (how to)
		 - Baseline the Safety Case for the release and reference it in the evidence pack index.
		 - Update the Safety Case when changes impact assumptions, allocations, analyses, or V&V outcomes.
	 - Inputs: approved Safety Case, baseline records
	 - Outputs: baselined Safety Case
	 - Verification: CM confirms baseline integrity and traceability of referenced evidence
	 - Evidence: baseline record + evidence pack index reference
	 - Decision points: release recommendation supported (or not) by the Safety Case

## Outputs
- Safety Case (baselined per release)

## Evidence
- `Template_Safety_Case.md`
- `Template_Confirmation_Review_Record.md`

## When to perform
- Start at concept completion (initial structure), update at each major baseline, and finalize pre-release.
- Update upon safety-relevant change or new significant verification/analysis outcomes.

## Upstream / downstream dependencies (impact)
Upstream
- Safety work products and evidence availability.

Downstream
- Release readiness decisions and Functional Safety Assessment depend on Safety Case completeness.

## Exit criteria
- Safety Case is complete for the release scope with evidence references.
- Confirmation review findings are dispositioned.
- Evidence pack index links all Safety Case referenced artifacts.
