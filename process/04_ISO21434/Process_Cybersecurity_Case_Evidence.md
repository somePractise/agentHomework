# Process: Cybersecurity Case & Evidence

## Purpose
Provide a structured cybersecurity case that references evidence produced across the lifecycle.

## Roles
- Accountable: Cyber
- Responsible: Cyber with engineering leads

## Entry criteria
- TARA and/or CSRs exist for the item/system.

## Inputs
- Baselined TARA/CSRs
- Baselined architecture/controls and allocations
- V&V outputs and incident/vulnerability dispositions

## Outputs
- Cybersecurity case (argument + evidence pointers)

## Evidence
- `Template_Cybersecurity_Case.md`

## When to perform
- Start after TARA/CSRs exist and update continuously through architecture, V&V, and release.

## Activities
1. Define the cybersecurity argument
	 - Responsible / Accountable: Cyber / Cyber
	 - Steps (how to)
		 - Define claims and what evidence will support each claim.
		 - Align argument structure to lifecycle artifacts (TARA → CSRs → controls → V&V → operations).
	 - Inputs: compliance objectives and scope
	 - Outputs: case argument structure
	 - Verification: peer review with QA
	 - Evidence: `Template_Cybersecurity_Case.md`
	 - Decision points: accept structure

2. Populate with baselined artifacts
	 - Responsible / Accountable: Cyber with leads / Cyber
	 - Steps (how to)
		 - Reference TARA, CSRs, architecture/controls, supplier evidence, V&V evidence.
		 - Ensure references are to baselined versions.
	 - Inputs: baselined artifacts
	 - Outputs: populated case draft
	 - Verification: reference integrity check (baseline/version)
	 - Evidence: cybersecurity case content
	 - Decision points: accept completeness vs. request missing evidence

3. Track residual risks and acceptances
	 - Responsible / Accountable: Cyber + PM / PM
	 - Steps (how to)
		 - Record accepted risks, rationale, and conditions (monitoring/constraints).
	 - Inputs: risk dispositions
	 - Outputs: residual risk section
	 - Verification: approval where required by governance
	 - Evidence: acceptance records/references
	 - Decision points: accept / reject / require mitigation

4. Review for completeness
	 - Responsible / Accountable: Cyber + QA / Cyber
	 - Steps (how to)
		 - Ensure evidence pack index points to every referenced artifact.
		 - Ensure open findings are dispositioned or explicitly accepted.
	 - Inputs: case draft and evidence pack index
	 - Outputs: review findings and updates
	 - Verification: checklist-based review
	 - Evidence: review notes/record
	 - Decision points: approve for baseline

5. Baseline at release
	 - Responsible / Accountable: CM with Cyber / Cyber
	 - Steps (how to)
		 - Baseline the cybersecurity case for the released version.
		 - Ensure version references align to the released baseline.
	 - Inputs: final case draft
	 - Outputs: baselined cybersecurity case
	 - Verification: QA confirms baselining and version alignment
	 - Evidence: baseline record/tag/reference
	 - Decision points: baseline approved / blocked

## Upstream / downstream dependencies (impact)
Upstream
- TARA/CSRs, architecture/controls, V&V outputs, incident/vulnerability dispositions.

Downstream
- Release readiness and audits use the cybersecurity case as the narrative of compliance.

## Exit criteria
- Cybersecurity case references complete, baselined evidence.
- Residual risks and acceptances are documented.
