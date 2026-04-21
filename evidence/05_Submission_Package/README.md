# Submission Package (Gate 9)

This folder contains artifacts produced by `tools/package_submission.py`.

Outputs
- `submission_package.zip`: deterministic zip containing docs + evidence + selected top-level project files.
- `MANIFEST.sha256`: SHA256 manifest of included files (sha256sum-like format).
- `package_log.txt`: packaging log for audit trail (inputs + any missing optional files).

Use
- CI generates and uploads these as artifacts.
- For TÜV submission, archive the zip and keep the manifest alongside it.
