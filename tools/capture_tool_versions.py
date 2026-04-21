import os
import subprocess
from pathlib import Path


def run(cmd: list[str]) -> tuple[int, str]:
    proc = subprocess.run(cmd, text=True, capture_output=True)
    out = (proc.stdout or "") + ("\n" if proc.stdout else "") + (proc.stderr or "")
    return proc.returncode, out.strip()


def write_text(path: Path, text: str) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(text + "\n", encoding="utf-8")


def main() -> int:
    out_path = Path(os.path.join("evidence", "02_Quality_CM", "TOOL_VERSIONS.txt"))

    probes: list[tuple[str, list[str]]] = [
        ("python", ["python3", "-V"]),
        ("cmake", ["cmake", "--version"]),
        ("ctest", ["ctest", "--version"]),
        ("cppcheck", ["cppcheck", "--version"]),
        ("gcovr", ["gcovr", "--version"]),
        ("gcc", ["gcc", "--version"]),
        ("clang", ["clang", "--version"]),
    ]

    lines: list[str] = ["Tool Versions (Gate 7)", ""]
    for name, cmd in probes:
        rc, out = run(cmd)
        lines.append(f"## {name}")
        lines.append(f"cmd: {' '.join(cmd)}")
        lines.append(f"rc: {rc}")
        lines.append(out if out else "(no output)")
        lines.append("")

    write_text(out_path, "\n".join(lines))
    print(f"WROTE: {out_path}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
