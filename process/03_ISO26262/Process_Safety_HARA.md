# Process: Hazard Analysis and Risk Assessment (HARA)

## Purpose
Identify hazards, hazardous events, and derive safety goals with ASIL assignments.

## Roles
- Accountable: FuSa
- Responsible: FuSa with SE
- Consulted: Customer, domain experts

## Entry criteria
- Item definition complete.

## Inputs
- Baselined item definition
- Operating situations, use cases, and assumptions
- Applicable hazard classification criteria (severity/exposure/controllability)

## Activities
1. Prepare HARA scope and team
	 - Responsible / Accountable: FuSa / FuSa
	 - Steps (how to)
		 - Confirm item definition baseline and scope boundaries.
		 - Identify required domain experts and align on classification criteria.
	 - Inputs: item definition baseline
	 - Outputs: agreed HARA scope and participant list
	 - Verification: scope check with SE
	 - Evidence: meeting notes / participant list reference
	 - Decision points: confirm HARA scope and assumptions

2. Identify hazards and hazardous events
	 - Responsible / Accountable: FuSa with SE / FuSa
	 - Steps (how to)
		 - Enumerate hazards and hazardous events by combining operating situations with malfunctioning behaviors.
		 - Capture assumptions and boundaries for each event.
	 - Inputs: item definition scenarios, expert input
	 - Outputs: hazard/event list
	 - Verification: coverage review against item scenarios
	 - Evidence: HARA record entries
	 - Decision points: include/exclude events based on scope

3. Classify hazardous events
	 - Responsible / Accountable: FuSa / FuSa
	 - Steps (how to)
		 - Assign severity, exposure, controllability with rationale.
	 - Inputs: hazard/event list, classification criteria
	 - Outputs: S/E/C ratings with rationale
	 - Verification: rationale completeness spot-check
	 - Evidence: HARA record entries
	 - Decision points: resolve rating disagreements (FuSa decision)

4. Determine ASIL and derive safety goals
	 - Responsible / Accountable: FuSa / FuSa
	 - Steps (how to)
		 - Derive ASIL per the agreed method; record rationale.
		 - Define safety goals that are clear, uniquely identified, and testable at a concept level.
	 - Inputs: S/E/C ratings
	 - Outputs: ASIL assignment + safety goals
	 - Verification: goal quality check (clarity/uniqueness/testability)
	 - Evidence: `Template_HARA.md`
	 - Decision points: accept ASIL and finalize safety goals

5. Check consistency and completeness
	 - Responsible / Accountable: FuSa / FuSa
	 - Steps (how to)
		 - Confirm traceability to item definition assumptions and scenarios.
		 - Check for missing operating situations/interfaces.
	 - Inputs: HARA record draft
	 - Outputs: updated HARA with gaps closed
	 - Verification: peer review (SE or domain expert)
	 - Evidence: review notes
	 - Decision points: accept completeness or plan follow-up actions

6. Review and baseline
	 - Responsible / Accountable: FuSa + CM / FuSa
	 - Steps (how to)
		 - Review the record; disposition findings.
		 - Baseline under CM and communicate safety goals downstream.
	 - Inputs: HARA record draft
	 - Outputs: baselined HARA + published safety goals
	 - Verification: QA/peer confirms baselining and communication
	 - Evidence: baseline record/tag/reference
	 - Decision points: baseline approved / blocked

## Outputs
- HARA record (baseline)
- Safety goals

## Evidence
- `Template_HARA.md`

## When to perform
- After item definition baseline and before FSC (typically Gate 1/2).
- Re-run/extend when new operating scenarios, architecture changes, or field feedback introduce new hazards.

## Upstream / downstream dependencies (impact)
Upstream
- Item definition scenarios, interfaces, and assumptions.

Downstream
- FSC derives functional safety requirements to satisfy safety goals.
- System/SW/HW safety requirements and architecture must trace to safety goals.

## Exit criteria
- HARA baselined with complete hazard/event set for the defined scope.
- Safety goals identified with ASIL and rationale.
- Safety goals communicated and traceable into FSC.
