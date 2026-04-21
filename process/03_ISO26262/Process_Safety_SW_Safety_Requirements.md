# Process: Software Safety Requirements (S-SRS)

## Purpose
Derive software safety requirements and link to SW requirements and safety goals.

## Roles
- Accountable: FuSa
- Responsible: SW Lead with FuSa

## Entry criteria
- TSC allocation to software exists.

## Inputs
- TSC software allocations and constraints
- SSR acceptance criteria and assumptions
- Baselined SW requirements context (non-safety)

## Activities
1. Confirm TSC SW allocation and constraints
	 - Responsible / Accountable: SW Lead with FuSa / FuSa
	 - Steps (how to)
		 - Confirm allocated technical safety requirements to SW and constraints.
		 - Identify interface dependencies and assumptions.
	 - Inputs: TSC baseline
	 - Outputs: confirmed input set
	 - Verification: none (readiness check)
	 - Evidence: referenced baseline
	 - Decision points: proceed / request update

2. Derive SW safety requirements
	 - Responsible / Accountable: SW Lead / SW Lead
	 - Steps (how to)
		 - Define SW safety requirements with acceptance criteria and verification method.
		 - Ensure implementability within the SW architecture constraints.
	 - Inputs: TSC allocations, SSR constraints
	 - Outputs: S-SRS draft
	 - Verification: requirement quality check
	 - Evidence: `Template_SW_Safety_Requirements.md`
	 - Decision points: accept derived set vs. iterate

3. Link to non-safety SW requirements
	 - Responsible / Accountable: SW Lead / SW Lead
	 - Steps (how to)
		 - Identify overlaps/conflicts with SW requirements.
		 - Ensure consistent intent and change control linkages.
	 - Inputs: SW requirements baseline, S-SRS draft
	 - Outputs: linkage notes/links
	 - Verification: consistency check
	 - Evidence: cross-references/trace links
	 - Decision points: resolve conflicts (SW Lead)

4. Establish traceability
	 - Responsible / Accountable: FuSa / FuSa
	 - Steps (how to)
		 - Link safety goals/SSR/TSC ↔ SW safety requirements.
	 - Inputs: safety artifacts, S-SRS
	 - Outputs: trace links
	 - Verification: coverage spot-check
	 - Evidence: trace links (tool refs or mapping)
	 - Decision points: none

5. Review and baseline
	 - Responsible / Accountable: FuSa + CM / FuSa
	 - Steps (how to)
		 - Review S-SRS for completeness and consistency; disposition findings.
		 - Baseline under CM.
	 - Inputs: S-SRS draft
	 - Outputs: baselined S-SRS
	 - Verification: QA confirms baselining
	 - Evidence: baseline record/tag/reference
	 - Decision points: baseline approved / blocked

## Outputs
- SW safety requirements spec

## Evidence
- `Template_SW_Safety_Requirements.md`

## When to perform
- After TSC SW allocation exists and before SW safety architecture is baselined.

## Upstream / downstream dependencies (impact)
Upstream
- TSC allocations and SSR acceptance criteria.

Downstream
- SW safety architecture and mechanisms must satisfy SW safety requirements.
- SW verification evidence must reference these requirements.

## Exit criteria
- SW safety requirements spec reviewed and baselined.
- Traceability complete to upstream safety artifacts.
