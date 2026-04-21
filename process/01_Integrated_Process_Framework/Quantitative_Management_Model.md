# Quantitative Management Model (ASPICE Capability Level 4 support)

## Purpose
Define a practical, auditable quantitative management approach to achieve predictable performance using statistically informed baselines and control, aligned with the integrated measurement process.

## Scope
Applies to projects tailored for high assurance and/or seeking ASPICE Capability Level 4 evidence for selected processes.

## Key concepts
- **Critical Process Set (CPS)**: the processes selected for quantitative control.
- **Process Performance Baseline (PPB)**: historical performance distribution for a measure under defined conditions.
- **Control limits**: statistically derived (or justified) limits to detect special-cause variation.
- **Quantitative Objectives**: measurable targets tied to business/project objectives.

## Inputs
- Tailoring record and project plan
- Measurement plan and KPI definitions
- Historical project datasets (normalized)

## Outputs / work products
- Quantitative Objectives Register
- Critical Process Set selection record
- Process Performance Baselines (PPBs)
- Control charts / control-limit definitions
- Quantitative Project Status Reports (periodic + gate)

## Roles
- Accountable: PM
- Responsible: PM/QA (analysis and reporting)
- Consulted: Process Owners, SE/SW/HW Leads

## How it runs (high level)
1. Select CPS and measures (what to control quantitatively)
2. Define quantitative objectives and operational definitions
3. Establish PPBs from historical data (or initial baseline with justified assumptions)
4. Define control limits and monitoring cadence
5. Act on out-of-control signals and objective misses (root cause + corrective actions)
6. Update baselines when process or context changes materially

## Integration points
- Measurement process: `02_ASPICE_4.0/Process_MAN_Measurement.md`
- Project management: `02_ASPICE_4.0/Process_MAN_Project_Management.md`
- QA: `02_ASPICE_4.0/Process_SUP_SUP1_QA.md`
- Gate model: `01_Integrated_Process_Framework/Gate_Model.md`

## Evidence expectations
- Measures have operational definitions and stable data sources.
- Baselines/control limits are reproducible (documented method + dataset reference).
- Reports show decisions/actions taken based on quantitative signals.
- Evidence pack index points to datasets, plots, and action records.
