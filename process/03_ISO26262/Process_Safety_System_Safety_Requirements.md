# Process: System Safety Requirements

## Purpose
Derive and baseline system safety requirements and allocate them to system elements.

## Roles
- Accountable: FuSa
- Responsible: SE with FuSa

## Entry criteria
- FSC available.

## Inputs
- Baselined FSC (functional safety requirements + allocations)
- Applicable system architecture constraints and interfaces

## Activities
1. Confirm FSC baseline and assumptions
	 - Responsible / Accountable: FuSa / FuSa
	 - Steps (how to)
		 - Confirm FSC baseline and capture assumptions/dependencies to carry forward.
	 - Inputs: FSC baseline
	 - Outputs: confirmed input set
	 - Verification: none (readiness check)
	 - Evidence: referenced baseline
	 - Decision points: proceed / request update

2. Derive system safety requirements
	 - Responsible / Accountable: SE with FuSa / FuSa
	 - Steps (how to)
		 - Translate functional safety requirements into system-level safety requirements.
		 - Define acceptance criteria and verification method where feasible.
	 - Inputs: FSC baseline
	 - Outputs: SSR entries (draft)
	 - Verification: requirement quality check
	 - Evidence: `Template_System_Safety_Requirements.md`
	 - Decision points: accept derived set vs. iterate

3. Allocate and decompose
	 - Responsible / Accountable: SE / FuSa
	 - Steps (how to)
		 - Allocate requirements to system elements/interfaces.
		 - Define constraints, timing, and required diagnostics where relevant.
	 - Inputs: SSR draft, system architecture context
	 - Outputs: allocated SSR entries
	 - Verification: allocation review with architects/leads
	 - Evidence: SSR allocation content/links
	 - Decision points: confirm allocation feasibility

4. Establish traceability
	 - Responsible / Accountable: FuSa / FuSa
	 - Steps (how to)
		 - Link safety goals ↔ FSC ↔ SSR.
	 - Inputs: safety goals/FSC/SSR
	 - Outputs: trace links
	 - Verification: coverage spot-check
	 - Evidence: trace links (tool refs or mapping)
	 - Decision points: none

5. Review and baseline
	 - Responsible / Accountable: FuSa + CM / FuSa
	 - Steps (how to)
		 - Review completeness/consistency; disposition findings.
		 - Baseline the SSR specification under CM.
	 - Inputs: SSR draft
	 - Outputs: baselined SSR spec
	 - Verification: QA confirms baselining and review record exists (as applicable)
	 - Evidence: baseline record/tag/reference
	 - Decision points: baseline approved / blocked

## Outputs
- System safety requirements spec

## Evidence
- `Template_System_Safety_Requirements.md`

## When to perform
- After FSC baseline and before TSC allocation and detailed SW/HW safety work (typically Gate 2).
- Update when safety goals/FSC change or when architecture changes impact allocations.

## Upstream / downstream dependencies (impact)
Upstream
- FSC allocations and safety goals.

Downstream
- TSC derives technical allocations to SW/HW.
- Verification planning and safety case depend on SSR acceptance criteria.

## Exit criteria
- SSR spec reviewed and baselined.
- Traceability to FSC/safety goals is complete.
