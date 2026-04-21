import argparse
from pathlib import Path


REQUIRED_QUALITY_CM_FILES = [
    "evidence/02_Quality_CM/TIC-WP-323_Evidence_Index.md",
    "evidence/02_Quality_CM/Tailoring_Record.md",
    "evidence/02_Quality_CM/Configuration_Item_List.md",
    "evidence/02_Quality_CM/Baseline_Records.md",
    "evidence/02_Quality_CM/Change_Requests.md",
    "evidence/02_Quality_CM/Change_Impact_Assessments.md",
    "evidence/02_Quality_CM/Defect_RCA_CAPA_Log.md",
    "evidence/02_Quality_CM/Checklist_Release_Readiness.md",
    "evidence/02_Quality_CM/Release_Notes.md",
]

REQUIRED_INDEX_STRINGS = [
    "## Identification",
    "## Contents (evidence pointers)",
    "| Work product | Location/reference | Owner | Status |",
    "Tailoring Record",
    "CI List",
    "Baseline Record",
    "Change Requests",
    "Change Impact Assessments",
    "Defect",
    "Release Readiness",
]


def main() -> int:
    parser = argparse.ArgumentParser(description="Lint evidence pack minimum contents and index structure")
    parser.add_argument(
        "--repo-root",
        default=".",
        help="Repository root (default: current directory)",
    )
    args = parser.parse_args()

    repo_root = Path(args.repo_root).resolve()

    failures: list[str] = []

    # Required files exist
    for rel in REQUIRED_QUALITY_CM_FILES:
        p = repo_root / rel
        if not p.exists():
            failures.append(f"missing_required_file: {rel}")

    # Evidence index content structure
    index_path = repo_root / "evidence/02_Quality_CM/TIC-WP-323_Evidence_Index.md"
    if index_path.exists():
        text = index_path.read_text(encoding="utf-8")
        for s in REQUIRED_INDEX_STRINGS:
            if s not in text:
                failures.append(f"evidence_index_missing: {s}")

    if failures:
        print("Evidence pack lint FAILED")
        for f in failures:
            print(f"- {f}")
        return 2

    print("Evidence pack lint OK")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
