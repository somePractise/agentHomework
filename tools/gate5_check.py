import argparse
import os
import sys


REQUIRED_FILES = [
    # Program definitions
    os.path.join("docs", "QUALITY_GATES.md"),
    os.path.join("docs", "TOOL_CONFIDENCE.md"),
    os.path.join("docs", "RELEASE.md"),
    "CERTIFICATION_READINESS.md",
    os.path.join("docs", "PRODUCT_SCOPE.md"),

    # ASPICE evidence index
    os.path.join("docs", "aspice", "EVIDENCE_INDEX.md"),
    os.path.join("evidence", "02_Quality_CM", "TIC-WP-323_Evidence_Index.md"),

    # Requirements and traceability
    os.path.join("evidence", "03_Requirements_Architecture", "TRACEABILITY_MATRIX.csv"),

    # Verification evidence baseline
    os.path.join("evidence", "04_Implementation_Verification", "README.md"),

    # Gate tooling
    os.path.join("tools", "doc_lint.py"),
    os.path.join("tools", "generate_traceability_matrix.py"),
    os.path.join("tools", "traceability_lint.py"),
    os.path.join("tools", "run_ctest_evidence.py"),
    os.path.join("tools", "quality_gates.py"),
    os.path.join("tools", "capture_tool_versions.py"),
    os.path.join("tools", "package_submission.py"),
]


def main() -> int:
    parser = argparse.ArgumentParser(description="Gate 5 readiness check (dossier completeness)")
    parser.add_argument(
        "--require-package",
        action="store_true",
        help="Also require Gate 9 submission package outputs to exist (zip + manifest + log)",
    )
    args = parser.parse_args()

    errors: list[str] = []

    for rel in REQUIRED_FILES:
        if not os.path.exists(rel):
            errors.append(f"Missing required file: {rel}")

    if args.require_package:
        pkg_dir = os.path.join("evidence", "05_Submission_Package")
        for rel in [
            os.path.join(pkg_dir, "submission_package.zip"),
            os.path.join(pkg_dir, "MANIFEST.sha256"),
            os.path.join(pkg_dir, "package_log.txt"),
        ]:
            if not os.path.exists(rel):
                errors.append(f"Missing submission package output: {rel}")

    if errors:
        print("GATE 5 CHECK FAILED")
        for e in errors:
            print(f"- {e}")
        return 2

    print("GATE 5 CHECK OK")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
