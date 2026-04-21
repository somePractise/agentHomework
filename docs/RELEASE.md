# Release & Submission Dossier

Date: 2026-02-07

Purpose
Define how releases are built and how a TÜV submission dossier is assembled from this repository.

Release inputs
- Source code under `src/`, `mcal/`, `generated/`
- Documentation under `docs/`
- Evidence under `evidence/`

Release outputs (Gate 9)
- `evidence/05_Submission_Package/submission_package.zip`
- `evidence/05_Submission_Package/MANIFEST.sha256`

Release work products (process-required)
- Release readiness checklist: `evidence/02_Quality_CM/Checklist_Release_Readiness.md`
- Release notes: `evidence/02_Quality_CM/Release_Notes.md`

Process
1) Run CI (must be green): build, tests, coverage, static analysis, doc/traceability gates.
2) Generate submission package: `python3 tools/package_submission.py`.
3) Archive the zip and manifest together.
4) Record the release version and change summary (future: CHANGELOG).

Notes
- The submission package is designed to be deterministic and auditable via the manifest.

Revision history
| Date | Change | Author |
|---|---|---|
| 2026-02-07 | Added explicit release readiness checklist + release notes pointers. | GitHub Copilot |
