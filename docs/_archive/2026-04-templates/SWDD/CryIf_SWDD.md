<!-- Software Design Description (SWDD) for CryIf -->
# CryIf — Crypto Interface SWDD

## Purpose
Provide a concise software design description for the CryIf module. This document is a lightweight placeholder to track design, public APIs and responsibilities.

## Responsibilities
- Provide a simple crypto interface used by higher-level modules to request crypto jobs.
- Expose initialization and job processing APIs.

## Public API
- `CryIf_Init(const void* ConfigPtr)` — initialize the module.
- `CryIf_ProcessJob(uint32 jobId)` — request a crypto job; returns `CRYIF_OK` / `CRYIF_NOT_OK`.

## Files
- Source: `src/CryIf/CryIf.c`
- Internal header: `src/CryIf/CryIf.h`
- Public header: `autosar_vs/include/CryIf.h`

## Notes
This SWDD is intentionally minimal to allow unit test scaffolding and incremental implementation. Extend with sequence diagrams and data models as needed.
