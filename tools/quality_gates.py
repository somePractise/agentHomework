import argparse
import json
import os
import re
from dataclasses import dataclass


@dataclass
class CoverageThresholds:
    line_min_pct: float
    branch_min_pct: float


def read_text(path: str) -> str:
    with open(path, "r", encoding="utf-8") as handle:
        return handle.read()


def parse_quality_gates(path: str) -> CoverageThresholds:
    text = read_text(path)

    def find_number(key: str, default: float) -> float:
        m = re.search(rf"^\s*-\s*{re.escape(key)}\s*:\s*([0-9]+(?:\.[0-9]+)?)\s*$", text, re.MULTILINE)
        if not m:
            return default
        return float(m.group(1))

    return CoverageThresholds(
        line_min_pct=find_number("LINE_COVERAGE_MIN_PCT", 0.0),
        branch_min_pct=find_number("BRANCH_COVERAGE_MIN_PCT", 0.0),
    )


def load_gcovr_json_summary(path: str) -> dict:
    with open(path, "r", encoding="utf-8") as handle:
        return json.load(handle)


def pct(value: float) -> float:
    return float(value)


def main() -> int:
    parser = argparse.ArgumentParser(description="Enforce quality gates (coverage thresholds)")
    parser.add_argument("--quality-gates", default=os.path.join("docs", "QUALITY_GATES.md"))
    parser.add_argument(
        "--gcovr-summary",
        default=os.path.join("evidence", "04_Implementation_Verification", "coverage", "summary.json"),
        help="gcovr --json-summary output",
    )
    args = parser.parse_args()

    if not os.path.exists(args.quality_gates):
        print(f"ERROR: missing quality gates doc: {args.quality_gates}")
        return 2

    if not os.path.exists(args.gcovr_summary):
        print(f"ERROR: missing gcovr summary: {args.gcovr_summary}")
        return 2

    thresholds = parse_quality_gates(args.quality_gates)
    summary = load_gcovr_json_summary(args.gcovr_summary)

    # gcovr json-summary format provides line/branch covered/total and percent.
    line_pct = pct(summary.get("line_percent", 0.0))
    branch_pct = pct(summary.get("branch_percent", 0.0))

    errors: list[str] = []
    if line_pct < thresholds.line_min_pct:
        errors.append(f"Line coverage {line_pct:.2f}% < minimum {thresholds.line_min_pct:.2f}%")
    if branch_pct < thresholds.branch_min_pct:
        errors.append(f"Branch coverage {branch_pct:.2f}% < minimum {thresholds.branch_min_pct:.2f}%")

    if errors:
        print("QUALITY GATES FAILED")
        for e in errors:
            print(f"- {e}")
        return 2

    print("QUALITY GATES OK")
    print(f"- Line coverage: {line_pct:.2f}% (min {thresholds.line_min_pct:.2f}%)")
    print(f"- Branch coverage: {branch_pct:.2f}% (min {thresholds.branch_min_pct:.2f}%)")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
