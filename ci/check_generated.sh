#!/usr/bin/env bash
set -euo pipefail

# Generate config into a temporary directory and compare with committed `generated/`.
TMP_OUT=$(mktemp -d)
python3 tools/generate_config.py --input-dir config/modules --output "$TMP_OUT"

if ! diff -r generated "$TMP_OUT" >/dev/null 2>&1; then
  echo "generated/ is out of date with tools/generate_config.py"
  echo "Run: python3 tools/generate_config.py --input-dir config/modules --output generated"
  exit 2
fi

echo "generated/ is up-to-date"
