# Process: SWE.5 Software Integration & Integration Verification

## Purpose
Integrate software units and verify integration against architecture and requirements.

## Roles
- Accountable: V&V Lead
- Responsible: Integration team
- Consulted: SW Lead, SE

## Entry criteria
- Unit verification complete (tailored exceptions documented).

## Inputs
- SW architecture
- Integrated components

## Activities
1. Plan integration increments
	 - Responsible / Accountable: Integration team with V&V / V&V Lead
	 - Steps (how to)
		 - Create `Template_SW_Integration_Test_Plan.md` including increments, environment, entry/exit criteria.
		 - Ensure baselines/tags for components are defined.
	 - Inputs: SW architecture/interfaces, unit verification status
	 - Outputs: integration test plan
	 - Verification: plan completeness review
	 - Evidence: plan + review record
	 - Decision points: V&V Lead approves plan

2. Define integration test cases
	 - Responsible / Accountable: V&V / V&V Lead
	 - Steps (how to)
		 - Define tests to verify interfaces, data/control flow, and requirements coverage.
		 - Identify regression scope for changes.
	 - Inputs: architecture/interfaces, requirements
	 - Outputs: integration test case set
	 - Verification: coverage check and feasibility check
	 - Evidence: referenced test cases and mapping
	 - Decision points: V&V Lead resolves gaps/waivers with SW Lead

3. Execute integration tests and log results
	 - Responsible / Accountable: Integration team / V&V Lead
	 - Steps (how to)
		 - Execute tests against baselined configuration; capture logs and anomalies.
		 - Record defects and deviations.
	 - Inputs: baselined build/config, test cases
	 - Outputs: execution results and defect records
	 - Verification: repeatability check; smoke/regression criteria met
	 - Evidence: execution logs + defect records
	 - Decision points: stop/go for further integration based on failures and severity

4. Manage defects and regression evidence
	 - Responsible / Accountable: SW Lead + V&V / SW Lead
	 - Steps (how to)
		 - Ensure defects are triaged and fixed under change control.
		 - Re-run impacted tests and record regression evidence.
		 - Produce `Template_SW_Integration_Test_Report.md` with evidence references.
	 - Inputs: defect status, retest results
	 - Outputs: integration test report and dispositions
	 - Verification: report completeness and traceability to baselines
	 - Evidence: `Template_SW_Integration_Test_Report.md`
	 - Decision points: SW Lead decides readiness to proceed to system integration

## Outputs
- SW Integration Test Plan
- SW Integration Test Report

## Evidence
- `Template_SW_Integration_Test_Plan.md`
- `Template_SW_Integration_Test_Report.md`

## When to perform
- During Phase 4 (Gate 4), after unit verification and when integrating SW components.

## Upstream / downstream dependencies (impact)
Upstream
- SWE.4 unit verification evidence; SWE.2 interface definitions.

Downstream
- SYS.3 system integration consumes integrated SW item and test evidence.
- Release readiness uses defect disposition and integration evidence.

## Exit criteria
- Integration test report completed and reviewed.
- Defect disposition and regression evidence available.
