# Process: Item Definition

## Purpose
Create the item definition to describe the functionality, boundaries, and environment for safety analysis.

## Roles
- Accountable: FuSa
- Responsible: SE with FuSa

## Entry criteria
- Project initiated and scope agreed.

## Inputs
- Project scope and high-level requirements
- Known constraints, assumptions, and external interfaces

## Activities
1. Define item scope and boundaries
	 - Responsible / Accountable: SE with FuSa / FuSa
	 - Steps (how to)
		 - Describe intended functionality and what is explicitly out of scope.
		 - Define item boundary and key interfaces.
	 - Inputs: project scope, initial requirements
	 - Outputs: scope/boundary definitions
	 - Verification: review with FuSa for safety relevance
	 - Evidence: `Template_Item_Definition.md`
	 - Decision points: confirm boundary and scope assumptions

2. Describe operational situations and environment
	 - Responsible / Accountable: SE / FuSa
	 - Steps (how to)
		 - Document use cases, operating modes, and environmental assumptions.
	 - Inputs: domain knowledge, customer inputs
	 - Outputs: operational situation set
	 - Verification: scenario completeness review with stakeholders
	 - Evidence: item definition content
	 - Decision points: accept assumptions or create actions to clarify

3. Identify interfaces and dependencies
	 - Responsible / Accountable: SE / FuSa
	 - Steps (how to)
		 - Capture external systems, human interactions, services, and tool assumptions.
	 - Inputs: system context
	 - Outputs: interface/dependency list
	 - Verification: interface review with impacted teams/suppliers
	 - Evidence: item definition content
	 - Decision points: confirm interface ownership and constraints

4. Capture known limitations and assumptions
	 - Responsible / Accountable: SE with FuSa / FuSa
	 - Steps (how to)
		 - Record constraints that affect hazard identification and safety concept.
	 - Inputs: stakeholder inputs, constraints
	 - Outputs: assumptions/limitations list
	 - Verification: consistency check against scope and interfaces
	 - Evidence: item definition content
	 - Decision points: accept / escalate unresolved assumptions

5. Review and baseline
	 - Responsible / Accountable: FuSa + CM / FuSa
	 - Steps (how to)
		 - Review for clarity and usability for HARA; disposition findings.
		 - Baseline under CM.
	 - Inputs: item definition draft
	 - Outputs: baselined item definition
	 - Verification: QA confirms baselining and review record exists (as applicable)
	 - Evidence: baseline record/tag/reference
	 - Decision points: baseline approved / blocked

## Outputs
- Item Definition (baseline)

## Evidence
- `Template_Item_Definition.md`

## When to perform
- Early, before HARA (typically Gate 1).
- Update when item boundary, environment, or interfaces change materially.

## Upstream / downstream dependencies (impact)
Upstream
- Project scope and high-level requirements.

Downstream
- HARA depends directly on item boundary and operational situations.
- FSC and SSR allocation depend on the defined item interfaces.

## Exit criteria
- Item definition reviewed and baselined.
- Assumptions and interfaces are explicit and usable for HARA.
