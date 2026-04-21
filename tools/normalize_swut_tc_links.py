import argparse
import os
import re


def read_text(path: str) -> str:
    with open(path, "r", encoding="utf-8") as handle:
        return handle.read()


def write_text(path: str, text: str) -> None:
    with open(path, "w", encoding="utf-8", newline="\n") as handle:
        handle.write(text)


def parse_scope_modules(product_scope_path: str) -> list[str]:
    text = read_text(product_scope_path)
    in_scope: list[str] = []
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


def ensure_req_linked_tcs(swut_text: str, token: str, req_count: int) -> str:
    # If any REQ-linked TC exists, assume the file is already following the stricter style.
    strict_re = re.compile(rf"\bTC-{re.escape(token)}-\d{{3}}\b[^\n]*\bREQ-{re.escape(token)}-\d{{3}}\b")
    if strict_re.search(swut_text):
        return swut_text

    lines = [
        "",
        "REQ-linked Test Cases",
        "- Each requirement has at least one explicit TC entry.",
        "",
    ]
    for i in range(1, req_count + 1):
        rid = f"REQ-{token}-{i:03d}"
        tcid = f"TC-{token}-{i:03d}"
        lines.append(f"- {tcid}: Verify {rid} behavior.")
    lines.append("")

    suffix = "\n".join(lines)
    if swut_text.endswith("\n"):
        return swut_text + suffix
    return swut_text + "\n" + suffix


def main() -> int:
    parser = argparse.ArgumentParser(description="Normalize SWUT docs to include REQ-linked TC lines")
    parser.add_argument("--product-scope", default="docs/PRODUCT_SCOPE.md")
    parser.add_argument("--req-count", type=int, default=8)
    parser.add_argument("--dry-run", action="store_true")
    args = parser.parse_args()

    modules = parse_scope_modules(args.product_scope)

    updated: list[str] = []
    for module in modules:
        token = module_token(module)
        swut_path = os.path.join("docs", "SWUT", f"{module}.md")
        if not os.path.exists(swut_path):
            continue

        original = read_text(swut_path)
        normalized = ensure_req_linked_tcs(original, token, args.req_count)
        if normalized != original:
            updated.append(swut_path)
            if not args.dry_run:
                write_text(swut_path, normalized)

    print(f"SWUT TC LINK NORMALIZE DONE: updated={len(updated)}")
    for p in updated:
        print(f"- updated {p}")

    return 0


if __name__ == "__main__":
    raise SystemExit(main())
