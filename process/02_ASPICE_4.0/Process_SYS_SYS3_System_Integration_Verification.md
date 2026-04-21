# Process: SYS.3 System Integration & Verification

## Purpose
Plan, execute, and document system integration and verification to demonstrate system requirements are satisfied.

## Roles
- Accountable: V&V Lead
- Responsible: V&V / integration team
- Consulted: SE, SW/HW leads, Safety, Cyber
- Informed: QA, CM

## Entry criteria
- Architecture baseline exists.
- Integration plan exists.

## Inputs
- System architecture
- Integrated SW/HW items
- Test environments and tools

## Activities
1. Plan system integration strategy and sequence
	 - Responsible / Accountable: V&V / V&V Lead
	 - Steps (how to)
		 - Create `Template_System_Integration_Plan.md` with increments, environment, entry/exit criteria.
		 - Define the integration sequence aligned to architecture interfaces and available SW/HW items.
	 - Inputs: SYS.2 baseline, SWE.5 and HW integration constraints
	 - Outputs: baselined (or controlled) integration plan
	 - Verification: plan review for completeness and feasibility
	 - Evidence: completed plan + review record
	 - Decision points: V&V Lead approves the plan

2. Define system verification approach and test cases
	 - Responsible / Accountable: V&V / V&V Lead
	 - Steps (how to)
		 - Map verification activities to system requirements (coverage).
		 - Define test cases/procedures and required test data.
	 - Inputs: SyRS acceptance criteria and verification methods, architecture interfaces
	 - Outputs: test case set and coverage mapping
	 - Verification: coverage check (each requirement has a verification method and planned evidence)
	 - Evidence: test case references and coverage mapping (tool export or documented mapping)
	 - Decision points: V&V Lead resolves gaps/waivers with PM/QA as needed

3. Execute integration, manage defects
	 - Responsible / Accountable: Integration team / V&V Lead
	 - Steps (how to)
		 - Integrate increments per plan; record deviations.
		 - Log defects/problems and assign owners; track retest requirements.
	 - Inputs: integrated items and baselines/tags
	 - Outputs: integrated build/configurations; defect records
	 - Verification: integration checks and smoke tests per plan
	 - Evidence: defect records + baseline references
	 - Decision points: V&V Lead decides if integration can proceed to verification

4. Execute verification, collect results
	 - Responsible / Accountable: V&V / V&V Lead
	 - Steps (how to)
		 - Execute verification; capture results and evidence references.
		 - Re-run impacted tests after fixes (regression).
	 - Inputs: test cases, integrated configuration
	 - Outputs: results set, logs, evidence references
	 - Verification: result completeness and repeatability check
	 - Evidence: test execution logs and referenced artifacts
	 - Decision points: stop/go for further integration based on failures and severity

5. Report status and residual issues
	 - Responsible / Accountable: V&V / V&V Lead
	 - Steps (how to)
		 - Summarize pass/fail, coverage, and residual issues.
		 - Identify open defects and recommended dispositions.
	 - Inputs: verification results and defect status
	 - Outputs: report draft and residual risk statement
	 - Verification: peer review of report for accuracy and traceability
	 - Evidence: review record/approvals
	 - Decision points: PM/QA decide on acceptance of residual issues (Gate 4/5)

6. Baseline verification report
	 - Responsible / Accountable: CM / CM
	 - Steps (how to)
		 - Store the final `Template_System_Verification_Report.md` under CM control.
		 - Ensure it references the tested baselines/tags and evidence locations.
	 - Inputs: final report
	 - Outputs: baselined verification report reference
	 - Verification: baseline completeness check
	 - Evidence: baselined report + tag/reference
	 - Decision points: CM publishes once completeness criteria are met

## Outputs
- System Integration Plan
- System Verification Report
- Defect/problem records

## Verification
- Report reviewed and approved per gate model.

## Evidence
- `Template_System_Integration_Plan.md`
- `Template_System_Verification_Report.md`

## When to perform
- During Phase 4 (Gate 4), after integrated SW/HW increments are available.

## Upstream / downstream dependencies (impact)
Upstream
- SYS.2 architecture baseline, SWE.5 integration evidence, HW verification evidence.

Downstream
- Gate 5 release readiness depends on the system verification report and defect disposition.

## Exit criteria
- System verification report reviewed and stored as evidence.
- Defect list has disposition and residual risk documented.
