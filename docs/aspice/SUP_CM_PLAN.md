# Configuration Management Plan (SUP.8)

## Scope
- Source code in src/, mcal/, generated/
- Documentation in docs/, docs/aspice/
- Tests in tests/
- Tooling in tools/

## Versioning
- Semantic versioning for releases (major.minor.patch)
- Tag each milestone release with vX.Y.Z

## Baselines
- Baseline-0: Initial slim profile definition
- Baseline-1: MVP communication stack
- Baseline-2: MCAL demos and CAN-FD
- Baseline-3: Multicore OS + RTE MVP

## Change Control
- All changes recorded in CHANGE_LOG.md
- Review required for changes to public APIs or configuration models

## Build Artifacts
- Build outputs stored in build_* directories
- Generated files stored under generated/ with traceable inputs
