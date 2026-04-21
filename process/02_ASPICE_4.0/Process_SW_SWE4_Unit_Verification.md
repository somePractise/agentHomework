# Process: SWE.4 Unit Verification

## Purpose
Plan and execute unit verification to provide evidence that units meet their design and requirements.

## Roles
- Accountable: SW Lead
- Responsible: Developers / test engineers
- Consulted: QA

## Entry criteria
- Implemented units available.

## Inputs
- SW detailed design
- Unit test strategy (project-defined)

## Activities
1. Define unit test cases and expected results
	 - Responsible / Accountable: Developers/Test engineers / SW Lead
	 - Steps (how to)
		 - Identify units in scope (new/changed/critical) per tailoring.
		 - Define test cases linked to design/requirements; define expected results.
		 - Record coverage intent and any justified exclusions.
	 - Inputs: detailed design, change scope, tailoring
	 - Outputs: unit test specification
	 - Verification: SW Lead spot-checks coverage intent for changed/critical units
	 - Evidence: `Template_Unit_Test_Spec.md`
	 - Decision points: SW Lead approves exceptions to coverage intent

2. Execute unit tests (automated where possible)
	 - Responsible / Accountable: Developers/Test engineers / SW Lead
	 - Steps (how to)
		 - Implement automated tests where practical.
		 - Execute tests in a reproducible environment (local and/or CI).
	 - Inputs: code changes, test spec
	 - Outputs: raw test results/logs
	 - Verification: test execution repeatability check
	 - Evidence: referenced CI logs/test outputs
	 - Decision points: none

3. Record results and coverage rationale
	 - Responsible / Accountable: Developers/Test engineers / SW Lead
	 - Steps (how to)
		 - Complete `Template_Unit_Test_Report.md` with pass/fail and references to logs.
		 - Record coverage rationale/exceptions and link to defects where applicable.
	 - Inputs: raw results
	 - Outputs: unit test report
	 - Verification: report completeness check
	 - Evidence: `Template_Unit_Test_Report.md`
	 - Decision points: SW Lead decides if results are sufficient for integration entry

4. Address defects and re-test
	 - Responsible / Accountable: Developers / SW Lead
	 - Steps (how to)
		 - Create defect records for failures; implement fixes under change control.
		 - Re-run impacted unit tests and update the report.
	 - Inputs: failing tests/defects
	 - Outputs: updated code + retest evidence
	 - Verification: retest passes; defect disposition recorded
	 - Evidence: defect record + updated unit test report references
	 - Decision points: SW Lead accepts residual issues only with documented rationale

## Outputs
- Unit Test Specification
- Unit Test Report

## Evidence
- `Template_Unit_Test_Spec.md`
- `Template_Unit_Test_Report.md`

## When to perform
- During Phase 3 (Gate 3) for each implemented/changed unit.

## Upstream / downstream dependencies (impact)
Upstream
- SWE.3 implemented code; SWE.2 design.

Downstream
- SWE.5 integration depends on unit verification exit criteria (or documented exceptions).

## Exit criteria
- Unit test report completed with pass/fail and evidence references.
- Defects recorded and dispositioned.
