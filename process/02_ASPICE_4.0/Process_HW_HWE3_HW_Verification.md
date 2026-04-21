# Process: HWE.3 Hardware Verification (Tailored)

## Purpose
Verify HW against HW requirements and system allocations.

## Roles
- Accountable: V&V Lead / HW Lead

## Entry criteria
- HW design baseline.

## Outputs
- HW verification report

## Evidence
- `Template_HW_Verification_Report.md`

## When to perform
- As HW becomes available; complete before system integration/release gate.

## Activities
1. Plan verification
	 - Responsible / Accountable: V&V Lead / V&V Lead
	 - Steps (how to)
		 - Define tests mapped to HW requirements and allocations; define entry/exit criteria.
		 - Confirm environment needs, calibration, tooling, and data.
	 - Inputs: baselined HW requirements/architecture
	 - Outputs: verification plan (or plan notes)
	 - Verification: plan completeness review with HW Lead
	 - Evidence: plan references or documented mapping
	 - Decision points: V&V Lead approves plan

2. Prepare environment
	 - Responsible / Accountable: V&V / V&V Lead
	 - Steps (how to)
		 - Confirm test setup readiness and the tested baseline/tag.
		 - Confirm calibration/tool readiness where applicable.
	 - Inputs: environment/tooling, baseline references
	 - Outputs: ready-to-test environment
	 - Verification: readiness checklist (local) completed
	 - Evidence: environment readiness notes/references
	 - Decision points: V&V Lead decides go/no-go

3. Execute tests and record anomalies
	 - Responsible / Accountable: V&V / V&V Lead
	 - Steps (how to)
		 - Execute tests; record results and anomalies with reproducible details.
		 - Log defects where needed and link to baseline.
	 - Inputs: test cases, hardware under test
	 - Outputs: results and defect records
	 - Verification: repeatability check
	 - Evidence: logs/results references + defect records
	 - Decision points: stop/go based on failures and severity

4. Report results
	 - Responsible / Accountable: V&V / V&V Lead
	 - Steps (how to)
		 - Complete `Template_HW_Verification_Report.md` with pass/fail, deviations, and evidence references.
	 - Inputs: results
	 - Outputs: verification report
	 - Verification: peer review for completeness
	 - Evidence: completed report under CM
	 - Decision points: HW Lead/PM informed of residual issues

5. Defect handling and retest
	 - Responsible / Accountable: HW Lead + V&V / HW Lead
	 - Steps (how to)
		 - Ensure defects are triaged and fixed under change control.
		 - Re-run impacted tests and update report/disposition.
	 - Inputs: defect status
	 - Outputs: retest evidence and dispositions
	 - Verification: retest passes or residual risk accepted
	 - Evidence: updated report + defect records
	 - Decision points: HW Lead decides disposition; QA may require CAPA if systemic

## Upstream / downstream dependencies (impact)
Upstream
- HWE.1 requirements and HWE.2 architecture.

Downstream
- SYS.3 system integration consumes verified HW and evidence.

## Exit criteria
- Verification report completed and reviewed.
- Deviations/defects dispositioned with rationale.
