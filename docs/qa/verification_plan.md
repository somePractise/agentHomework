# Verification Plan and CI Checks

This document defines how to verify acceptance criteria for the project and reproduce CI checks locally.

## Goals
- Provide exact commands to run locally to reproduce CI.
- Define ctest test plan and expected output checks.
- Provide a gating checklist for PRs (formatting, compile, unit-tests).

## Prerequisites
- A POSIX shell environment (Linux, macOS, WSL, MSYS2, Git Bash).
- `cmake` (>= 3.15 recommended).
- A C/C++ compiler (gcc/clang/Visual Studio toolchain via MSYS/MinGW).
- `ctest` (comes with CMake).
- Optional but recommended: `clang-format` for formatting checks.

When running on Windows prefer WSL2 or MSYS2 for best compatibility with the provided scripts.

## 1) Exact commands to reproduce CI locally

Simple one-shot (recommended):

```sh
# run from repository root
./tools/run_checks.sh
```

If you want to run the CI stages manually:

```sh
# create an out-of-source build
cmake -S . -B build_ci -DCMAKE_BUILD_TYPE=Release

# build
cmake --build build_ci -- -j$(nproc || echo 1)

# run tests
ctest --test-dir build_ci --output-on-failure --parallel $(nproc || echo 1)
```

On Windows (PowerShell) using MSYS2/Git-Bash/WSL, run the same commands in a bash shell. In PowerShell native you can use the same CMake steps but replace `$(nproc)` with the appropriate cpu count or omit `-- -j`.

## 2) `ctest` test plan and expected output checks

ctest invocation used by CI and by `tools/run_checks.sh`:

```sh
ctest --test-dir <build-dir> --output-on-failure --parallel <jobs>
```

Test plan:
- Run all tests discovered by CMake in the configured build directory.
- Show test output only for failing tests (`--output-on-failure`).
- Run tests in parallel using `--parallel` set to CPU count.

Expected outputs and checks:
- Success: `100% tests passed, 0 tests failed out of N` and ctest exit code `0`.
- Failure: ctest prints failing test names and returns non-zero exit code. The script treats any non-zero exit as a test failure.

Quick checks after ctest:

```sh
# summary line
ctest --test-dir build_ci -N
# to rerun a single failing test by name
ctest --test-dir build_ci -R "<TestName>" -V
```

Automated grep checks (examples used in CI to detect failures):

```sh
# detect any failures in the ctest output
ctest --test-dir build_ci --output-on-failure --parallel 1 | tee ctest.out
if grep -q "[0-9]\+% tests passed" ctest.out; then
  echo "tests passed summary present"
fi
if grep -q "FAILED" ctest.out; then
  echo "there are failing tests"
fi
```

## 3) PR gating checklist (must pass before merge)

- Formatting: Code must pass the formatting check. If `clang-format` is used in the project, files must not be reformatted by the check. The CI exit code for formatting failures is `10`.
- Configure: `cmake -S . -B build_ci` must succeed. Configure failure exit code is `20`.
- Build: `cmake --build build_ci` must succeed. Build failure exit code is `30`.
- Unit tests: `ctest` must complete and return exit code `0`. Test failure exit code is `40`.
- PR must include updated tests or verify that existing tests still pass when touching behavior-affecting code.

Optional gating items (project-specific):
- Static analysis (clang-tidy, cppcheck) — recommended, not required by default.
- Coverage threshold check — if enabled in CI, PR must keep coverage from decreasing beyond a set delta.

## Definition Of Done
- `docs/qa/verification_plan.md` exists (this file).
- `tools/run_checks.sh` exists and returns:
  - `0` when all checks pass.
  - `10` when formatting check fails.
  - `20` when CMake configure fails.
  - `30` when build fails.
  - `40` when ctest reports failures.

## Troubleshooting and developer tips
- If formatting fails and you do have `clang-format`, run:

```sh
clang-format -i $(git ls-files '*.c' '*.h' '*.cpp' '*.hpp' '*.cc')
git add -A
git commit -m "Apply clang-format"
```

- If build fails, inspect the build log in `build_ci/CMakeFiles/CMakeError.log` and the full build output from the `cmake --build` command.
- To debug a failing test, re-run it verbosely:

```sh
ctest --test-dir build_ci -R "<TestName>" -V
```

## CI integration notes
- The CI should run `tools/run_checks.sh` in a clean container/VM. Ensure the environment provides the prerequisites listed above.
- Use artifact upload for `build_ci/Testing` logs when tests fail for post-mortem.

---
Last updated: February 6, 2026
