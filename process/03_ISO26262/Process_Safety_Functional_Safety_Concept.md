# Process: Functional Safety Concept (FSC)

## Purpose
Derive functional safety requirements and allocate them at a functional level to satisfy safety goals.

## Roles
- Accountable: FuSa
- Responsible: FuSa with SE

## Entry criteria
- Safety goals available from HARA.

## Inputs
- Baselined safety goals (from HARA)
- Item definition assumptions and interfaces

## Activities
1. Confirm safety goals baseline
	 - Responsible / Accountable: FuSa / FuSa
	 - Steps (how to)
		 - Confirm safety goals are baselined and in scope.
		 - Identify open assumptions that must be carried into FSC.
	 - Inputs: safety goals
	 - Outputs: confirmed input set and assumptions
	 - Verification: none (readiness check)
	 - Evidence: referenced baseline
	 - Decision points: proceed / request HARA update

2. Derive functional safety requirements
	 - Responsible / Accountable: FuSa with SE / FuSa
	 - Steps (how to)
		 - Create functional safety requirements satisfying each safety goal.
		 - Define safe states and functional reactions where relevant.
	 - Inputs: safety goals, item context
	 - Outputs: functional safety requirements
	 - Verification: requirement quality check (clarity, necessity, feasibility)
	 - Evidence: `Template_FSC.md`
	 - Decision points: accept derived set vs. iterate

3. Allocate functional requirements at functional level
	 - Responsible / Accountable: FuSa / FuSa
	 - Steps (how to)
		 - Allocate to system functions and interfaces.
		 - Document assumptions and dependencies for downstream SSR/TSC.
	 - Inputs: functional safety requirements
	 - Outputs: allocations and assumptions
	 - Verification: allocation review with SE
	 - Evidence: FSC allocation sections
	 - Decision points: confirm allocation feasibility

4. Establish traceability
	 - Responsible / Accountable: FuSa / FuSa
	 - Steps (how to)
		 - Link safety goals ↔ functional safety requirements.
	 - Inputs: safety goals and functional requirements
	 - Outputs: trace links
	 - Verification: coverage spot-check
	 - Evidence: trace links (tool refs or mapping)
	 - Decision points: none

5. Review and baseline FSC
	 - Responsible / Accountable: FuSa + CM / FuSa
	 - Steps (how to)
		 - Review FSC for completeness and consistency; disposition findings.
		 - Baseline under CM and publish to system engineering.
	 - Inputs: FSC draft
	 - Outputs: baselined FSC
	 - Verification: QA confirms baselining and dissemination
	 - Evidence: baseline record/tag/reference
	 - Decision points: baseline approved / blocked

## Outputs
- FSC (baseline)

## Evidence
- `Template_FSC.md`

## When to perform
- After HARA safety goals are baselined and before system safety requirements are finalized (typically Gate 2).

## Upstream / downstream dependencies (impact)
Upstream
- HARA safety goals and item definition assumptions.

Downstream
- System safety requirements and TSC depend on FSC allocations/assumptions.
- Safety case uses FSC as a core argument artifact.

## Exit criteria
- FSC baselined with complete traceability to safety goals.
- Allocations and assumptions are explicit for downstream engineering.
