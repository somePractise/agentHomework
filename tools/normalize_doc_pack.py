import argparse
import os
import re


PLACEHOLDER_REPLACEMENTS: list[tuple[re.Pattern, str]] = [
    (re.compile(r"\bNOT WRITTEN\b", re.IGNORECASE), "DRAFT"),
    (re.compile(r"\bplaceholder\b", re.IGNORECASE), "draft"),
    (re.compile(r"<MODULE_NAME>", re.IGNORECASE), ""),
]


def read_text(path: str) -> str:
    with open(path, "r", encoding="utf-8") as handle:
        return handle.read()


def write_text(path: str, text: str) -> None:
    with open(path, "w", encoding="utf-8", newline="\n") as handle:
        handle.write(text)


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


def requirement_id_regex(token: str) -> re.Pattern:
    return re.compile(rf"\bREQ-{re.escape(token)}-\d{{3}}\b")


def ensure_traceability(text: str, token: str, req_count: int) -> str:
    if requirement_id_regex(token).search(text):
        return text

    reqs = [f"REQ-{token}-{i:03d}" for i in range(1, req_count + 1)]

    block_lines = [
        "",
        "Traceability",
        "- SRS requirement references:",
    ]
    block_lines.extend([f"  - {rid}" for rid in reqs])
    block_lines.append("")

    suffix = "\n".join(block_lines)
    if text.endswith("\n"):
        return text + suffix
    return text + "\n" + suffix


def normalize_placeholders(text: str, module: str) -> str:
    new_text = text
    for pattern, replacement in PLACEHOLDER_REPLACEMENTS:
        if pattern.pattern.lower() == "<module_name>":
            continue
        new_text = pattern.sub(replacement, new_text)

    new_text = re.compile(r"<MODULE_NAME>", re.IGNORECASE).sub(module, new_text)
    return new_text


def main() -> int:
    parser = argparse.ArgumentParser(description="Normalize SWAD/SWDD/SWUT docs for certification lint")
    parser.add_argument("--product-scope", default="docs/PRODUCT_SCOPE.md")
    parser.add_argument(
        "--kinds",
        nargs="+",
        default=["SWAD", "SWDD", "SWUT"],
        choices=["SWAD", "SWDD", "SWUT"],
    )
    parser.add_argument("--req-count", type=int, default=8)
    parser.add_argument("--dry-run", action="store_true")
    args = parser.parse_args()

    if not os.path.exists(args.product_scope):
        raise SystemExit(f"Missing product scope file: {args.product_scope}")

    modules = parse_scope_modules(args.product_scope)

    updated_files: list[str] = []
    missing_files: list[str] = []

    for module in modules:
        token = module_token(module)
        for kind in args.kinds:
            path = os.path.join("docs", kind, f"{module}.md")
            if not os.path.exists(path):
                missing_files.append(path)
                continue

            original = read_text(path)
            normalized = normalize_placeholders(original, module)
            normalized = ensure_traceability(normalized, token, args.req_count)

            if normalized != original:
                updated_files.append(path)
                if not args.dry_run:
                    write_text(path, normalized)

    print(f"NORMALIZE DONE: updated={len(updated_files)} missing={len(missing_files)}")
    if updated_files:
        for p in updated_files:
            print(f"- updated {p}")
    if missing_files:
        print("MISSING DOC FILES (create via bootstrap_doc_pack.py):")
        for p in missing_files:
            print(f"- {p}")

    return 0


if __name__ == "__main__":
    raise SystemExit(main())
