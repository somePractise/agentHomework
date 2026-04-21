#!/usr/bin/env bash
set -euo pipefail

# tools/run_checks.sh
# Run formatting check (optional), cmake configure, build and ctest.
# Exit codes:
#   0  - all checks passed
#  10  - formatting failed
#  20  - cmake configure failed
#  30  - build failed
#  40  - tests failed

BUILD_DIR=build_ci
NPROC=$(nproc 2>/dev/null || echo 1)

echo "[run_checks] Starting checks (build dir: ${BUILD_DIR}, jobs: ${NPROC})"

# 1) Formatting check (optional)
format_status=0
if command -v clang-format >/dev/null 2>&1 && git rev-parse --is-inside-work-tree >/dev/null 2>&1; then
  echo "[run_checks] Running clang-format check..."
  bad=0
  files=$(git ls-files '*.c' '*.h' '*.cpp' '*.hpp' '*.cc' 2>/dev/null || true)
  for f in $files; do
    if [ -f "$f" ]; then
      if ! cmp -s <(clang-format "$f") "$f"; then
        echo "[run_checks] Formatting issue: $f"
        bad=1
      fi
    fi
  done
  if [ $bad -ne 0 ]; then
    echo "[run_checks] Formatting check failed"
    format_status=1
  else
    echo "[run_checks] Formatting OK"
  fi
else
  echo "[run_checks] clang-format not found or not a git repo; skipping formatting check"
fi

if [ $format_status -ne 0 ]; then
  exit 10
fi

# 2) CMake configure
echo "[run_checks] Configuring with CMake..."
if ! cmake -S . -B "${BUILD_DIR}" -DCMAKE_BUILD_TYPE=Release; then
  echo "[run_checks] CMake configure failed"
  exit 20
fi

# 3) Build
echo "[run_checks] Building project..."
if ! cmake --build "${BUILD_DIR}" -- -j${NPROC}; then
  echo "[run_checks] Build failed"
  exit 30
fi

# 4) Tests
echo "[run_checks] Running tests (ctest)..."
if ! ctest --test-dir "${BUILD_DIR}" --output-on-failure --parallel ${NPROC}; then
  echo "[run_checks] Tests failed"
  exit 40
fi

echo "[run_checks] All checks passed"
exit 0
