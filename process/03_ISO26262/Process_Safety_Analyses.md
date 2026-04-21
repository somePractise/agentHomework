# Process: Safety Analyses (FTA / FMEDA / DFA) (ISO 26262)

## Purpose
Plan, perform, and maintain safety analyses to support ASIL-relevant architectural decisions and to provide evidence for the Safety Case and Functional Safety Assessment.

## Roles
- Accountable: FuSa
- Responsible: SE Lead / HW Lead (tailored)
- Consulted: SW Lead, V&V Lead, QA

## Entry criteria
- Item definition and HARA exist.
- Safety concept(s) and relevant architecture baselines exist for the analysis scope.

## Inputs
- Item definition
- HARA (safety goals and operational situations)
- FSC / SSR / TSC
- System/HW/SW architectures and interfaces
- Safety requirements and safety mechanisms
- Evidence pack index

## Activities
1. Select required analyses and scope (tailored)
	 - Responsible / Accountable: FuSa with Leads / FuSa
	 - Steps (how to)
		 - Determine which analyses are required based on ASIL, architecture type, and risks.
		 - Define scope boundaries (system/subsystem/component) and baseline IDs.
		 - Define objectives and acceptance criteria for the analysis outputs.
	 - Inputs: safety plan, tailoring, HARA, architectures
	 - Outputs: analysis plan notes (scope/objectives)
	 - Verification: QA checks scope and baselines are clearly stated
	 - Evidence: analysis header sections populated
	 - Decision points: confirm analysis set vs. revise

2. Perform the analyses and record results
	 - Responsible / Accountable: Assigned analyst / Responsible lead
	 - Steps (how to)
		 - Execute the analysis using the selected method (FTA/FMEDA/DFA).
		 - Record assumptions, data sources, and intermediate results so the analysis is repeatable.
		 - Identify findings and required actions.
	 - Inputs: architectures, requirements, failure data sources
	 - Outputs: analysis report(s)
	 - Verification: peer review for method correctness and traceability
	 - Evidence: `Template_Safety_Analysis_FTA.md`, `Template_Safety_Analysis_FMEDA.md`, `Template_Safety_Analysis_DFA.md`
	 - Decision points: accept results vs. rework

3. Derive improvements and maintain traceability
	 - Responsible / Accountable: Leads with FuSa / FuSa
	 - Steps (how to)
		 - Create change requests for required architecture/requirements updates.
		 - Maintain traceability from safety goals to analysis scenarios/findings to changes.
		 - Ensure safety requirements/mechanisms reflect analysis outcomes.
	 - Inputs: analysis findings
	 - Outputs: change requests and updated requirements/architecture
	 - Verification: change impact assessed; updates reviewed and baselined
	 - Evidence: change requests + review records + updated baselines
	 - Decision points: accept updates vs. additional analysis

4. Baseline analyses and reference in Safety Case
	 - Responsible / Accountable: FuSa with CM / FuSa
	 - Steps (how to)
		 - Baseline the analysis reports and ensure they are referenced in the evidence pack index.
		 - Update the Safety Case evidence mapping to include the analyses.
	 - Inputs: approved analysis reports, Safety Case draft
	 - Outputs: baselined analysis evidence and updated Safety Case references
	 - Verification: QA confirms evidence references are stable and complete
	 - Evidence: baseline record + evidence pack index updates
	 - Decision points: evidence adequate for FSA/release vs. hold

## Outputs
- Safety analysis reports (as tailored): FTA, FMEDA, DFA

## Evidence
- `Template_Safety_Analysis_FTA.md`
- `Template_Safety_Analysis_FMEDA.md`
- `Template_Safety_Analysis_DFA.md`

## When to perform
- At architecture definition and when changes introduce new dependencies or alter safety mechanisms.
- Revisit when HARA, FSC/TSC, or safety requirements change.

## Upstream / downstream dependencies (impact)
Upstream
- Stable architecture baseline and safety requirements.

Downstream
- Safety Case, verification/validation strategy, and Functional Safety Assessment.

## Exit criteria
- Analysis reports are complete with assumptions and data sources.
- Findings are dispositioned with changes tracked.
- Reports are baselined and referenced in the evidence pack index.
