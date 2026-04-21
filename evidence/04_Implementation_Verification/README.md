# Implementation & Verification Evidence (Gate 4)

This folder is used to store **objective verification evidence artifacts** produced by automated runs.

Expected artifacts
- `ctest/`
  - `ctest_output.txt`: full CTest console output
  - `ctest_junit.xml`: JUnit test report (when supported by the installed CTest)
- `coverage/`
  - `coverage.xml`: Cobertura-style XML coverage report (gcovr)
  - `coverage.html`: HTML coverage report (gcovr)

Notes
- Artifacts are generated in CI and should be reproducible locally.
- For certification readiness, test failures must fail the pipeline; evidence is still uploaded for debugging.
