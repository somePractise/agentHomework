# Process: SUP.9 Problem Resolution

## Purpose
Ensure problems/defects are recorded, analyzed, resolved, and verified with appropriate root cause analysis and corrective actions.

## Roles
- Accountable: QA (process) / PM (delivery)
- Responsible: Engineers / QA

## Entry criteria
- Defect/problem reported.

## Inputs
- Defect reports
- Test results and logs

## Activities
1. Record problem with reproducible info
	 - Responsible / Accountable: Reporter / QA (process)
	 - Steps (how to)
		 - Create `Template_Defect_Report.md` with reproduction steps, environment, and observed/expected behavior.
		 - Tag affected baseline/version if known.
	 - Inputs: failure evidence/logs
	 - Outputs: defect/problem record
	 - Verification: QA checks required fields completeness
	 - Evidence: defect record
	 - Decision points: none

2. Triage severity and priority
	 - Responsible / Accountable: PM/QA / PM
	 - Steps (how to)
		 - Classify severity/priority and assign owner.
		 - Decide whether RCA/CAPA is required by tailoring and severity.
	 - Inputs: defect record
	 - Outputs: triage decision and assignment
	 - Verification: triage recorded and communicated
	 - Evidence: updated defect record fields
	 - Decision points: PM decides priority and release impact

3. Analyze root cause (tailored)
	 - Responsible / Accountable: Owner / QA (process)
	 - Steps (how to)
		 - Perform RCA for major/repeat/systemic issues using `Template_RCA.md`.
		 - Identify contributing factors (process, tool, requirements, design).
	 - Inputs: defect data, logs, change history
	 - Outputs: RCA record (when required)
	 - Verification: QA reviews RCA completeness
	 - Evidence: `Template_RCA.md`
	 - Decision points: QA decides if RCA is sufficient or requires deeper analysis

4. Implement fix via change control
	 - Responsible / Accountable: Owner / PM
	 - Steps (how to)
		 - Implement fix under change control; link to defect record.
		 - Ensure tests are updated and baselines are maintained.
	 - Inputs: defect + RCA (if any)
	 - Outputs: fix changes and references
	 - Verification: peer review + CI evidence per SWE.3/SUP.8
	 - Evidence: code review evidence + CI links + baseline references
	 - Decision points: PM approves scope/schedule impact

5. Verify fix and close
	 - Responsible / Accountable: V&V/QA / QA
	 - Steps (how to)
		 - Reproduce the issue on the baseline; verify fix on updated baseline.
		 - Record retest evidence and update disposition.
	 - Inputs: updated build/baseline
	 - Outputs: closure evidence and disposition
	 - Verification: retest evidence present and repeatable
	 - Evidence: referenced logs/reports and updated defect status
	 - Decision points: QA decides closure acceptance

6. Escalate CAPA when systemic (interface to ISO 9001/IATF)
	 - Responsible / Accountable: QA / QMS Owner
	 - Steps (how to)
		 - If systemic, create CAPA record and track effectiveness.
		 - Feed lessons learned into process updates and management review inputs.
	 - Inputs: trend data, repeated issues
	 - Outputs: CAPA actions and improvement records
	 - Verification: effectiveness check completed
	 - Evidence: CAPA record references
	 - Decision points: QMS Owner approves CAPA closure

## Outputs
- Defect/problem record
- RCA record (when required)
- Closure evidence

## Evidence
- `Template_Defect_Report.md`
- `Template_RCA.md`

## When to perform
- Any defect/problem/nonconformity found in development, verification, audit, or field.

## Upstream / downstream dependencies (impact)
Upstream
- Test logs/reports, audit findings, incident records (if applicable).

Downstream
- Release readiness depends on defect disposition.
- CAPA outputs drive continuous improvement.

## Exit criteria
- Each defect has disposition (fixed/accepted/deferred) with rationale.
- Verification/retest evidence is recorded.
