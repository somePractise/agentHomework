# Process: SWE.6 Software Qualification & Release

## Purpose
Provide qualification evidence and release readiness, including delivery package and baselines.

## Roles
- Accountable: PM
- Responsible: SW Lead / Release manager
- Consulted: QA, CM, V&V

## Entry criteria
- Integration verification complete.

## Inputs
- SW integration results
- Open defect list

## Activities
1. Conduct qualification testing (tailored)
	 - Responsible / Accountable: V&V with SW Lead / PM
	 - Steps (how to)
		 - Confirm qualification scope per tailoring (what must be demonstrated for release).
		 - Ensure system-level evidence (SYS.3) and SW integration evidence (SWE.5) are available.
	 - Inputs: integration/system verification evidence, open defects
	 - Outputs: qualification evidence set (referenced)
	 - Verification: coverage and readiness check against gate criteria
	 - Evidence: referenced verification reports and logs
	 - Decision points: PM confirms qualification scope completion

2. Complete release readiness checklist
	 - Responsible / Accountable: QA / PM
	 - Steps (how to)
		 - Run `Checklist_Release_Readiness.md`.
		 - Confirm evidence pack index completeness and required approvals.
	 - Inputs: gate package evidence
	 - Outputs: release readiness record
	 - Verification: checklist completion + approvals
	 - Evidence: completed checklist and approvals
	 - Decision points: QA may block release if criteria unmet

3. Prepare release notes and delivery package
	 - Responsible / Accountable: SW Lead / PM
	 - Steps (how to)
		 - Create `Template_Release_Notes.md` summarizing scope, known limitations, and verification summary.
		 - Ensure delivery package references the correct baselines/tags.
	 - Inputs: baselines, verification summary
	 - Outputs: release notes and delivery package references
	 - Verification: peer review for correctness
	 - Evidence: release notes under CM control
	 - Decision points: PM approves external communication content

4. Baseline release and archive evidence
	 - Responsible / Accountable: CM / CM
	 - Steps (how to)
		 - Create baseline record and tag/reference the release.
		 - Ensure evidence pack index points to all required artifacts.
	 - Inputs: approved readiness + release content
	 - Outputs: baselined release + evidence index
	 - Verification: baseline reproducibility spot-check
	 - Evidence: baseline record + tag/reference + updated evidence index
	 - Decision points: CM publishes once completeness criteria are met

## Outputs
- Release readiness record
- Release notes
- Baseline record

## Evidence
- `Checklist_Release_Readiness.md`
- `Template_Release_Notes.md`
- Baseline record

## When to perform
- During Phase 5 (Gate 5) after integration and system verification evidence is available.

## Upstream / downstream dependencies (impact)
Upstream
- SWE.5 integration evidence and SYS.3 verification evidence.

Downstream
- Operations/maintenance uses baseline tags, release notes, and patch/update processes.

## Exit criteria
- Release readiness approved.
- Baseline record + tag/reference created.
- Release notes published.
- Evidence pack index complete.
