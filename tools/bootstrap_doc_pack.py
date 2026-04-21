import argparse
import os
import re


PLACEHOLDER_PATTERNS = [
    re.compile(r"\bNOT WRITTEN\b", re.IGNORECASE),
    re.compile(r"\bplaceholder\b", re.IGNORECASE),
    re.compile(r"<MODULE_NAME>", re.IGNORECASE),
]


def read_text(path: str) -> str:
    with open(path, "r", encoding="utf-8") as handle:
        return handle.read()


def parse_scope_modules(product_scope_path: str):
    text = read_text(product_scope_path)
    in_scope = []
    in_table = False
    for line in text.splitlines():
        if line.strip().startswith("| Module |"):
            in_table = True
            continue
        if in_table:
            if not line.strip().startswith("|"):
                break
            parts = [p.strip() for p in line.strip().strip("|").split("|")]
            if len(parts) < 3:
                continue
            module, in_scope_flag = parts[0], parts[1]
            if module.lower() == "module":
                continue
            if in_scope_flag.upper() == "YES":
                in_scope.append(module)
    if not in_scope:
        raise ValueError("No in-scope modules parsed from PRODUCT_SCOPE.md")
    return in_scope


def module_token(module_name: str) -> str:
    return re.sub(r"[^A-Za-z0-9]", "", module_name).upper()


def ensure_dir(path: str) -> None:
    os.makedirs(path, exist_ok=True)


def doc_path(kind: str, module: str) -> str:
    return os.path.join("docs", kind, f"{module}.md")


def make_req_ids(token: str, count: int) -> list[str]:
    return [f"REQ-{token}-{i:03d}" for i in range(1, count + 1)]


def template_swad(module: str, token: str, req_ids: list[str]) -> str:
    lines = [
        f"# SWAD — {module}",
        "",
        f"Module: {module}",
        f"Source: src/{module}/",
        "Related: docs/SWS_COMPLIANCE_MATRIX.md",
        "",
        "Purpose",
        "- Describe the module responsibilities, context, and external interfaces.",
        "",
        "Responsibilities",
        "- Define the responsibilities that this module owns in the product scope.",
        "",
        "Interfaces and Dependencies",
        "- List provided and required interfaces, including BSW and MCAL dependencies.",
        "",
        "Runtime View",
        "- Describe call sequences, main functions, and callback interactions.",
        "",
        "Configuration",
        "- Describe generated configuration inputs and how they affect behavior.",
        "",
        "Traceability",
        "- The following SRS requirement IDs are in scope for this module:",
    ]
    lines.extend([f"  - {rid}" for rid in req_ids])
    lines.append("")
    return "\n".join(lines)


def template_swdd(module: str, token: str, req_ids: list[str]) -> str:
    lines = [
        f"# SWDD — {module}",
        "",
        f"Module: {module}",
        f"Source: src/{module}/",
        "Related: docs/SWS_COMPLIANCE_MATRIX.md",
        "",
        "Design Overview",
        "- Describe internal design elements, data flow, and state machines.",
        "",
        "Public APIs",
        "- List key APIs and their responsibilities, including error returns.",
        "",
        "Data Structures",
        "- Describe key structs, buffers, and configuration objects.",
        "",
        "Control Flow",
        "- Describe init, main functions, callbacks, and critical sections.",
        "",
        "Error Handling",
        "- Describe Det/Dem integration and error paths.",
        "",
        "Concurrency",
        "- Define reentrancy and concurrency rules for all entry points.",
        "",
        "Traceability",
        "- The design shall provide elements covering the following SRS requirement IDs:",
    ]
    lines.extend([f"  - {rid}" for rid in req_ids])
    lines.append("")
    return "\n".join(lines)


def template_swut(module: str, token: str, req_ids: list[str]) -> str:
    lines = [
        f"# SWUT — {module}",
        "",
        f"Module: {module}",
        f"Source: src/{module}/",
        "Related: docs/SWS_COMPLIANCE_MATRIX.md",
        "",
        "Test Strategy",
        "- Describe unit test approach, stubs/mocks, and host execution constraints.",
        "",
        "Test Cases",
        "- Each test case references at least one SRS requirement ID.",
        "",
    ]
    for i, rid in enumerate(req_ids, start=1):
        lines.append(f"- TC-{token}-{i:03d}: Verify {rid} behavior.")
    lines.append("")
    lines.append("Traceability")
    lines.append("- Requirement coverage:")
    lines.extend([f"  - {rid}" for rid in req_ids])
    lines.append("")
    return "\n".join(lines)


def has_placeholders(text: str) -> bool:
    return any(p.search(text) for p in PLACEHOLDER_PATTERNS)


def write_new_file(path: str, content: str) -> None:
    ensure_dir(os.path.dirname(path))
    with open(path, "w", encoding="utf-8", newline="\n") as handle:
        handle.write(content)


def main() -> int:
    parser = argparse.ArgumentParser(description="Bootstrap per-module doc-pack files for in-scope modules")
    parser.add_argument("--product-scope", default="docs/PRODUCT_SCOPE.md")
    parser.add_argument(
        "--kinds",
        nargs="+",
        default=["SWAD", "SWDD", "SWUT"],
        choices=["SRS", "SWAD", "SWDD", "SWUT"],
        help="Doc kinds to create when missing (default: SWAD SWDD SWUT)",
    )
    parser.add_argument("--req-count", type=int, default=8, help="Number of REQ IDs to reference in templates")
    parser.add_argument("--dry-run", action="store_true")
    args = parser.parse_args()

    if not os.path.exists(args.product_scope):
        raise SystemExit(f"Missing product scope file: {args.product_scope}")

    modules = parse_scope_modules(args.product_scope)

    created = []
    skipped_existing = []
    flagged_placeholders = []

    for module in modules:
        token = module_token(module)
        req_ids = make_req_ids(token, args.req_count)

        for kind in args.kinds:
            path = doc_path(kind, module)
            if os.path.exists(path):
                skipped_existing.append(path)
                try:
                    text = read_text(path)
                except Exception:
                    continue
                if has_placeholders(text):
                    flagged_placeholders.append(path)
                continue

            if kind == "SWAD":
                content = template_swad(module, token, req_ids)
            elif kind == "SWDD":
                content = template_swdd(module, token, req_ids)
            elif kind == "SWUT":
                content = template_swut(module, token, req_ids)
            else:
                continue

            created.append(path)
            if not args.dry_run:
                write_new_file(path, content)

    print(f"BOOTSTRAP DONE: created={len(created)} existing={len(skipped_existing)} placeholders={len(flagged_placeholders)}")
    if created:
        for p in created:
            print(f"- created {p}")
    if flagged_placeholders:
        print("FILES WITH PLACEHOLDER PATTERNS (manual update recommended):")
        for p in flagged_placeholders:
            print(f"- {p}")

    return 0


if __name__ == "__main__":
    raise SystemExit(main())
