# Process: Technical Safety Concept (TSC)

## Purpose
Define the technical safety concept and allocation to hardware/software elements.

## Roles
- Accountable: FuSa
- Responsible: SE, SW/HW leads

## Entry criteria
- System safety requirements available.

## Inputs
- Baselined system safety requirements (SSR) and allocations
- System architecture constraints and interfaces

## Activities
1. Confirm SSR baseline
	 - Responsible / Accountable: FuSa / FuSa
	 - Steps (how to)
		 - Confirm SSR baseline and capture key constraints/assumptions.
	 - Inputs: SSR baseline
	 - Outputs: confirmed input set
	 - Verification: none (readiness check)
	 - Evidence: referenced baseline
	 - Decision points: proceed / request update

2. Define technical safety concept
	 - Responsible / Accountable: SE with SW/HW leads + FuSa / FuSa
	 - Steps (how to)
		 - Define technical measures, partitioning, interfaces, and assumptions.
		 - Identify key safety mechanisms and dependencies.
	 - Inputs: SSR baseline, architecture constraints
	 - Outputs: TSC content (draft)
	 - Verification: consistency check vs. SSR acceptance criteria
	 - Evidence: `Template_TSC.md`
	 - Decision points: accept key trade-offs and assumptions

3. Allocate to HW/SW elements
	 - Responsible / Accountable: SE with SW/HW leads / FuSa
	 - Steps (how to)
		 - Allocate technical safety requirements to HW and SW.
		 - Identify shared responsibilities and interface constraints.
	 - Inputs: TSC draft
	 - Outputs: allocation entries
	 - Verification: allocation review with SW/HW leads
	 - Evidence: allocation content/links
	 - Decision points: confirm ownership and feasibility

4. Define verification approach at concept level
	 - Responsible / Accountable: V&V with FuSa / V&V Lead
	 - Steps (how to)
		 - Ensure each technical safety requirement has a verification method/strategy.
		 - Identify required evidence at gates.
	 - Inputs: TSC draft, verification strategy
	 - Outputs: verification approach notes/links
	 - Verification: review with FuSa for adequacy
	 - Evidence: references in TSC and verification planning artifacts
	 - Decision points: accept verification approach

5. Review and baseline TSC
	 - Responsible / Accountable: FuSa + CM / FuSa
	 - Steps (how to)
		 - Review TSC for completeness and consistency; disposition findings.
		 - Baseline under CM.
	 - Inputs: TSC draft
	 - Outputs: baselined TSC
	 - Verification: QA confirms baselining
	 - Evidence: baseline record/tag/reference
	 - Decision points: baseline approved / blocked

## Outputs
- TSC (baseline)

## Evidence
- `Template_TSC.md`

## When to perform
- After system safety requirements baseline and before SW/HW safety design begins in detail (Gate 2/3).

## Upstream / downstream dependencies (impact)
Upstream
- SSR and system architecture constraints.

Downstream
- SW safety requirements and SW safety architecture derive from SW allocations.
- HW safety requirements and HW architecture derive from HW allocations.

## Exit criteria
- TSC baselined with explicit allocation to SW/HW.
- Assumptions and interfaces documented.
