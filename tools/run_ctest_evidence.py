import argparse
import os
import subprocess
from pathlib import Path


def run(cmd: list[str], cwd: str | None = None) -> subprocess.CompletedProcess:
    return subprocess.run(cmd, cwd=cwd, text=True, capture_output=True)


def ctest_supports_output_junit(ctest_exe: str = "ctest") -> bool:
    help_proc = run([ctest_exe, "--help"])
    if help_proc.returncode != 0:
        return False
    return "--output-junit" in (help_proc.stdout or "")


def write_text(path: Path, text: str) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(text, encoding="utf-8")


def main() -> int:
    parser = argparse.ArgumentParser(description="Run CTest and capture evidence artifacts")
    parser.add_argument("--build-dir", default="build", help="CMake build directory containing CTestTestfile.cmake")
    parser.add_argument(
        "--out-dir",
        default=os.path.join("evidence", "04_Implementation_Verification", "ctest"),
        help="Output directory for evidence artifacts",
    )
    parser.add_argument("--ctest", default="ctest", help="ctest executable")
    args = parser.parse_args()

    build_dir = Path(args.build_dir)
    out_dir = Path(args.out_dir)

    if not build_dir.exists():
        raise SystemExit(f"Build dir does not exist: {build_dir}")

    junit_path = out_dir / "ctest_junit.xml"
    output_path = out_dir / "ctest_output.txt"

    cmd = [args.ctest, "--output-on-failure"]
    if ctest_supports_output_junit(args.ctest):
        cmd += ["--output-junit", str(junit_path)]

    proc = run(cmd, cwd=str(build_dir))

    combined = (proc.stdout or "") + ("\n" if proc.stdout else "") + (proc.stderr or "")
    write_text(output_path, combined)

    # If junit output isn't supported, still create an empty placeholder so CI artifact paths are stable.
    if not junit_path.exists():
        write_text(junit_path, "")

    if proc.returncode != 0:
        print("CTEST FAILED")
        return proc.returncode

    print("CTEST OK")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
