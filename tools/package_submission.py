import argparse
import hashlib
import os
import traceback
import zipfile
from pathlib import Path


DEFAULT_INCLUDE_DIRS = [
    "docs",
    "evidence",
    "generated",
]

DEFAULT_INCLUDE_FILES = [
    "README.md",
    "BUILD_INSTRUCTIONS.md",
    "BUILD_STATUS.md",
    "COMPILATION_STATUS.md",
    "CERTIFICATION_READINESS.md",
    "docs/QUALITY_GATES.md",
    "docs/TOOL_CONFIDENCE.md",
    "docs/RELEASE.md",
    "NEXT.md",
    "WORKLOG.md",
    "ASSUMPTIONS.md",
    "LICENSE",
    "CONTRIBUTING.md",
]


def sha256_file(path: Path) -> str:
    h = hashlib.sha256()
    with path.open("rb") as handle:
        for chunk in iter(lambda: handle.read(1024 * 1024), b""):
            h.update(chunk)
    return h.hexdigest()


def iter_files(root: Path) -> list[Path]:
    files: list[Path] = []
    for p in root.rglob("*"):
        if p.is_file():
            files.append(p)
    return sorted(files)


def add_tree(zipf: zipfile.ZipFile, base: Path, rel_root: str) -> list[Path]:
    added: list[Path] = []
    src = base / rel_root
    if not src.exists():
        return added
    for file_path in iter_files(src):
        arcname = str(file_path.relative_to(base)).replace("\\", "/")
        zipf.write(file_path, arcname)
        added.append(file_path)
    return added


def main() -> int:
    parser = argparse.ArgumentParser(description="Build deterministic submission package zip + SHA256 manifest")
    parser.add_argument(
        "--out-dir",
        default=os.path.join("evidence", "05_Submission_Package"),
        help="Output directory for submission package",
    )
    args = parser.parse_args()

    repo_root = Path(".").resolve()
    out_dir = Path(args.out_dir)
    out_dir.mkdir(parents=True, exist_ok=True)

    log_path = out_dir / "package_log.txt"
    def log(line: str) -> None:
        with log_path.open("a", encoding="utf-8", newline="\n") as handle:
            handle.write(line + "\n")

    zip_path = out_dir / "submission_package.zip"
    manifest_path = out_dir / "MANIFEST.sha256"

    # Fresh log per run for clean audit trail
    log_path.write_text("", encoding="utf-8")
    log("START packaging")
    log(f"repo_root={repo_root}")
    log(f"out_dir={out_dir}")

    included: list[Path] = []

    # Build zip
    try:
        with zipfile.ZipFile(zip_path, mode="w", compression=zipfile.ZIP_DEFLATED, compresslevel=9) as zipf:
            for d in DEFAULT_INCLUDE_DIRS:
                log(f"include_dir={d}")
                included.extend(add_tree(zipf, repo_root, d))

            for f in DEFAULT_INCLUDE_FILES:
                fp = repo_root / f
                if fp.exists() and fp.is_file():
                    arcname = str(fp.relative_to(repo_root)).replace("\\", "/")
                    zipf.write(fp, arcname)
                    included.append(fp)
                else:
                    log(f"missing_optional_file={f}")
    except Exception:
        log("ERROR creating zip")
        log(traceback.format_exc())
        return 2

    # Write manifest (sha256sum-like, sorted by path)
    try:
        manifest_lines: list[str] = []
        for fp in sorted(set(included), key=lambda p: str(p).lower()):
            rel = str(fp.relative_to(repo_root)).replace("\\", "/")
            manifest_lines.append(f"{sha256_file(fp)}  {rel}")

        manifest_path.write_text("\n".join(manifest_lines) + "\n", encoding="utf-8")
    except Exception:
        log("ERROR creating manifest")
        log(traceback.format_exc())
        return 2

    log(f"WROTE zip={zip_path}")
    log(f"WROTE manifest={manifest_path}")
    log("DONE")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
