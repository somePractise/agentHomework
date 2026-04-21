# Process: HW Safety Requirements & Architecture

## Purpose
Define HW safety requirements and architecture to satisfy TSC allocations.

## Roles
- Accountable: HW Lead
- Responsible: HW engineer with FuSa

## Entry criteria
- TSC allocation to hardware exists.

## Inputs
- TSC hardware allocations and constraints
- SSR acceptance criteria and assumptions
- HW architecture context (integrated HWE.2)

## Activities
1. Confirm TSC HW allocation
	 - Responsible / Accountable: HW Lead with FuSa / FuSa
	 - Steps (how to)
		 - Confirm allocated technical safety requirements to HW and constraints.
	 - Inputs: TSC baseline
	 - Outputs: confirmed input set
	 - Verification: none (readiness check)
	 - Evidence: referenced baseline
	 - Decision points: proceed / request update

2. Define HW safety requirements
	 - Responsible / Accountable: HW Engineer / HW Lead
	 - Steps (how to)
		 - Translate allocations into HW safety requirements with acceptance criteria and verification method.
	 - Inputs: TSC allocations, constraints
	 - Outputs: HW safety requirements draft
	 - Verification: requirement quality check
	 - Evidence: `Template_HW_Safety_Requirements.md`
	 - Decision points: accept derived set vs. iterate

3. Define HW safety architecture measures
	 - Responsible / Accountable: HW Architect / HW Lead
	 - Steps (how to)
		 - Define partitioning, diagnostics, redundancy, safe states, and interfaces.
		 - Document assumptions and dependencies.
	 - Inputs: HW safety requirements draft, HW architecture constraints
	 - Outputs: HW safety architecture measures
	 - Verification: adequacy review with FuSa
	 - Evidence: HW safety requirements/architecture record
	 - Decision points: select measures and performance constraints

4. Establish traceability
	 - Responsible / Accountable: FuSa / FuSa
	 - Steps (how to)
		 - Link safety goals/SSR/TSC ↔ HW safety requirements/architecture.
	 - Inputs: safety artifacts and HW safety content
	 - Outputs: trace links
	 - Verification: coverage spot-check
	 - Evidence: trace links (tool refs or mapping)
	 - Decision points: none

5. Review and baseline
	 - Responsible / Accountable: FuSa + CM / FuSa
	 - Steps (how to)
		 - Review for completeness and consistency; disposition findings.
		 - Baseline under CM.
	 - Inputs: HW safety requirements/architecture draft
	 - Outputs: baselined HW safety requirements/architecture record
	 - Verification: QA confirms baselining
	 - Evidence: baseline record/tag/reference
	 - Decision points: baseline approved / blocked

## Outputs
- HW safety requirements and architecture record

## Evidence
- `Template_HW_Safety_Requirements.md`

## When to perform
- After TSC HW allocation exists and before HW detailed design/verification execution.

## Upstream / downstream dependencies (impact)
Upstream
- TSC allocations and SSR.

Downstream
- HW verification must demonstrate satisfaction of HW safety requirements.
- Safety case uses this as an argument/evidence artifact.

## Exit criteria
- HW safety requirements/architecture reviewed and baselined.
- Traceability complete.
