# Process: Tool Qualification / SEooC / ASIL Decomposition (Tailored)

## Purpose
Provide a lightweight, tailorable record for tool qualification and reuse concepts where applicable.

## Roles
- Accountable: FuSa
- Responsible: Tool owner / QA / engineering lead (tailored)

## Entry criteria
- Tool identified as potentially impacting safety-related development/verification outcomes, or reuse/SEooC/ASIL decomposition is claimed.

## Inputs
- Safety plan and tool inventory
- Tool usage context (development/verification activities)

## Outputs
- Tool qualification record (when required)

## Evidence
- `Template_Tool_Qualification_Record.md`

## When to perform
- When tooling influences safety-related development/verification results.
- When reuse/SEooC or ASIL decomposition is claimed in tailoring or safety plan.

## Activities
1. Identify qualification / reuse triggers
	 - Responsible / Accountable: FuSa / FuSa
	 - Steps (how to)
		 - Determine if the tool can introduce or fail to detect errors affecting safety.
		 - Identify whether SEooC reuse or ASIL decomposition claims apply.
	 - Inputs: tool inventory, safety plan
	 - Outputs: trigger decision and rationale
	 - Verification: QA sanity-check
	 - Evidence: recorded decision in the qualification record
	 - Decision points: qualify / justify not required

2. Define scope and justification
	 - Responsible / Accountable: Tool owner with FuSa/QA / FuSa
	 - Steps (how to)
		 - Record tool purpose, usage, configuration, constraints, and intended confidence.
	 - Inputs: tool documentation and configuration
	 - Outputs: scoped qualification record (draft)
	 - Verification: completeness check against usage context
	 - Evidence: `Template_Tool_Qualification_Record.md`
	 - Decision points: confirm scope is sufficient

3. Define confidence / validation activities
	 - Responsible / Accountable: Tool owner / Tool owner
	 - Steps (how to)
		 - Define validation approach, test cases, and acceptance criteria.
		 - Define what constitutes adequate evidence.
	 - Inputs: scope/justification
	 - Outputs: planned validation activities
	 - Verification: FuSa checks criteria align with risk
	 - Evidence: qualification record sections
	 - Decision points: approve plan

4. Execute and record results
	 - Responsible / Accountable: Tool owner / Tool owner
	 - Steps (how to)
		 - Execute validation and record results with traceable evidence references.
	 - Inputs: validation plan
	 - Outputs: results and conclusions
	 - Verification: repeatability spot-check
	 - Evidence: completed record with evidence references
	 - Decision points: pass / fail / restrict usage

5. Review and baseline
	 - Responsible / Accountable: FuSa + CM / FuSa
	 - Steps (how to)
		 - Review record completeness and conclusions; disposition findings.
		 - Baseline under CM and reference in evidence pack index.
	 - Inputs: completed record
	 - Outputs: baselined qualification/reuse record
	 - Verification: QA confirms baselining and index reference
	 - Evidence: baseline record/tag/reference
	 - Decision points: accept / request rework

## Upstream / downstream dependencies (impact)
Upstream
- Safety plan and tool inventory.

Downstream
- Safety assurance depends on qualified tools where required.

## Exit criteria
- Qualification/reuse record is complete, reviewed, and baselined (or justified as not required).
