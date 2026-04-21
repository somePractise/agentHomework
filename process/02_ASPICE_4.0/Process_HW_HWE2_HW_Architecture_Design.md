# Process: HWE.2 Hardware Architecture & Design (Tailored)

## Purpose
Develop HW architecture and design consistent with allocations and constraints.

## Roles
- Accountable: HW Lead

## Entry criteria
- HW requirements baseline.

## Outputs
- HW architecture/design description
- Review record

## Evidence
- Architecture review checklist

## When to perform
- After HWE.1 baseline and before HW verification execution.

## Activities
1. Confirm HW requirements baseline
	 - Responsible / Accountable: HW Lead / HW Lead
	 - Steps (how to)
		 - Confirm HWE.1 baseline and change control status.
		 - Confirm constraints and interfaces from SYS.2.
	 - Inputs: baselined HW requirements, SYS constraints
	 - Outputs: architecture scope confirmation
	 - Verification: none (pre-check)
	 - Evidence: baseline references
	 - Decision points: HW Lead decides readiness to proceed

2. Define HW architecture and interfaces
	 - Responsible / Accountable: HW Architect / HW Lead
	 - Steps (how to)
		 - Decompose HW into elements; define interfaces, constraints, and assumptions.
		 - Identify integration risks and design trade-offs.
	 - Inputs: HW requirements, SYS constraints
	 - Outputs: HW architecture draft
	 - Verification: consistency check against requirements and interfaces
	 - Evidence: architecture content (controlled document)
	 - Decision points: HW Lead approves key trade-offs

3. Allocate requirements
	 - Responsible / Accountable: HW Architect / HW Lead
	 - Steps (how to)
		 - Map requirements to HW elements and interfaces.
		 - Ensure each requirement has a planned verification method.
	 - Inputs: HW requirements, architecture draft
	 - Outputs: allocation/trace links
	 - Verification: allocation coverage check
	 - Evidence: allocation entries/links
	 - Decision points: none

4. Review and baseline
	 - Responsible / Accountable: HW Lead + QA / HW Lead
	 - Steps (how to)
		 - Review architecture using the architecture review checklist.
		 - Disposition findings; baseline under CM.
	 - Inputs: architecture draft + allocations
	 - Outputs: baselined HW architecture + review record
	 - Verification: checklist completed and findings dispositioned
	 - Evidence: completed checklist + baseline record/tag/reference
	 - Decision points: QA may block baseline if criteria unmet

## Upstream / downstream dependencies (impact)
Upstream
- HWE.1 HW requirements; SYS architecture constraints.

Downstream
- HWE.3 verification depends on architecture and interface definitions.

## Exit criteria
- Architecture reviewed and baselined.
- Interfaces/assumptions documented.
