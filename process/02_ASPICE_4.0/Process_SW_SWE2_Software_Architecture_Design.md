# Process: SWE.2 Software Architecture & Design

## Purpose
Develop SW architecture and detailed design that realize SW requirements.

## Roles
- Accountable: SW Lead
- Responsible: SW architects/designers
- Consulted: SE, Cyber, FuSa (if applicable), V&V
- Informed: QA, CM

## Entry criteria
- SW requirements baseline exists.

## Inputs
- SW requirements spec
- System architecture allocations

## Activities
1. Define SW architectural drivers and decomposition
	 - Responsible / Accountable: SW Architect / SW Lead
	 - Steps (how to)
		 - Identify architectural drivers (performance, safety/cyber constraints, portability, testability).
		 - Decompose the SW into components and define responsibilities.
		 - Capture key constraints and assumptions.
	 - Inputs: baselined SRS, system allocations
	 - Outputs: architecture decomposition, drivers list
	 - Verification: internal consistency check against SRS constraints
	 - Evidence: `Template_Software_Architecture.md` draft sections
	 - Decision points: SW Lead approves major partitioning decisions

2. Define interfaces and data/control flow
	 - Responsible / Accountable: SW Architect / SW Lead
	 - Steps (how to)
		 - Define component interfaces (APIs, signals, data structures) and contracts.
		 - Define data flow, control flow, states, and error handling expectations.
		 - Identify integration assumptions and external dependencies.
	 - Inputs: architecture decomposition
	 - Outputs: interface definitions and flow descriptions
	 - Verification: interface completeness check for integration planning
	 - Evidence: architecture interface sections and diagrams
	 - Decision points: SW Lead resolves interface ownership disputes

3. Define detailed design sufficient for implementation
	 - Responsible / Accountable: SW Designers / SW Lead
	 - Steps (how to)
		 - For each component, document behavior, algorithms, state machines, and key data structures.
		 - Define design-level constraints needed for unit testing and integration.
	 - Inputs: architecture and interfaces
	 - Outputs: detailed design content
	 - Verification: design is sufficiently detailed to implement and test
	 - Evidence: `Template_Software_Detailed_Design.md`
	 - Decision points: SW Lead approves “design complete” for implementation start

4. Establish traceability (requirements → design)
	 - Responsible / Accountable: SW Lead / SW Lead
	 - Steps (how to)
		 - Link requirements to architecture components and design elements.
		 - Record rationale for derived design elements that impact requirements.
	 - Inputs: SRS, architecture/design
	 - Outputs: trace links requirements ↔ architecture/design
	 - Verification: traceability completeness spot-check (coverage and bidirectionality)
	 - Evidence: trace links (tool references or recorded mapping)
	 - Decision points: none

5. Review and baseline architecture/design
	 - Responsible / Accountable: SW Lead + QA / SW Lead
	 - Steps (how to)
		 - Conduct architecture/design review using `Checklist_Architecture_Review.md`.
		 - Record findings and decisions; ensure findings are dispositioned.
		 - Baseline reviewed outputs under CM.
	 - Inputs: architecture/design drafts, trace links
	 - Outputs: baselined architecture and design
	 - Verification: completed checklist; baseline reproducibility
	 - Evidence: completed checklist + baseline record/tag/reference
	 - Decision points: SW Lead approves baseline; QA may block if criteria unmet

## Outputs
- SW Architecture
- SW Detailed Design
- Review record

## Evidence
- `Template_Software_Architecture.md`
- `Template_Software_Detailed_Design.md`
- `Checklist_Architecture_Review.md`

## When to perform
- After SWE.1 baseline (Gate 1/2 boundary) and before SWE.3 implementation proceeds at scale (Gate 2).

## Upstream / downstream dependencies (impact)
Upstream
- SWE.1 SRS baseline and SYS architecture allocations.

Downstream
- SWE.3 implementation must reference the baselined design.
- SWE.4 unit tests derive from detailed design and requirements.
- SWE.5 integration plan depends on interfaces.

## Exit criteria
- Architecture/design reviewed and baselined.
- Interfaces and assumptions are documented.
- Traceability updated.
