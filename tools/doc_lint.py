import argparse
import os
import re
import sys


PLACEHOLDER_PATTERNS = [
    re.compile(r"\bNOT WRITTEN\b", re.IGNORECASE),
    re.compile(r"\bplaceholder\b", re.IGNORECASE),
    re.compile(r"<MODULE_NAME>", re.IGNORECASE),
]


DOC_KINDS = ("SRS", "SWAD", "SWDD", "SWUT")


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


def lint_text_for_placeholders(text: str, path: str):
    errors = []
    for pat in PLACEHOLDER_PATTERNS:
        if pat.search(text):
            errors.append(f"Placeholder content detected in {path} (pattern: {pat.pattern})")
    return errors


def requirement_id_regex(token: str) -> re.Pattern:
    return re.compile(rf"\bREQ-{re.escape(token)}-\d{{3}}\b")


def lint_srs(srs_path: str, token: str, min_reqs: int):
    errors = []
    if not os.path.exists(srs_path):
        return [f"Missing SRS file: {srs_path}"]
    text = read_text(srs_path)
    errors.extend(lint_text_for_placeholders(text, srs_path))

    req_re = requirement_id_regex(token)
    reqs = sorted(set(req_re.findall(text)))
    if len(reqs) < min_reqs:
        errors.append(
            f"Too few requirement IDs in {srs_path}: found {len(reqs)}, need >= {min_reqs} (token REQ-{token}-NNN)"
        )
    return errors


def lint_doc_reference(doc_path: str, kind: str, token: str):
    if not os.path.exists(doc_path):
        return [f"Missing {kind} file: {doc_path}"]

    text = read_text(doc_path)
    errors = lint_text_for_placeholders(text, doc_path)

    req_re = requirement_id_regex(token)
    if not req_re.search(text):
        errors.append(f"No requirement references found in {doc_path} (expected REQ-{token}-NNN)")

    return errors


def main():
    parser = argparse.ArgumentParser(description="Documentation lint for certification gates")
    parser.add_argument("--product-scope", default="docs/PRODUCT_SCOPE.md")
    parser.add_argument("--min-reqs", type=int, default=8)
    parser.add_argument(
        "--require",
        action="append",
        choices=list(DOC_KINDS),
        help="Document kinds required per in-scope module. Repeatable. Default: SRS",
    )
    args = parser.parse_args()

    required = args.require or ["SRS"]

    if not os.path.exists(args.product_scope):
        print(f"ERROR: missing {args.product_scope}")
        return 2

    try:
        modules = parse_scope_modules(args.product_scope)
    except Exception as exc:
        print(f"ERROR: failed to parse scope: {exc}")
        return 2

    all_errors = []
    for module in modules:
        token = module_token(module)
        if "SRS" in required:
            srs_path = os.path.join("docs", "SRS", f"{module}.md")
            all_errors.extend(lint_srs(srs_path, token, args.min_reqs))

        for kind in ("SWAD", "SWDD", "SWUT"):
            if kind in required:
                doc_path = os.path.join("docs", kind, f"{module}.md")
                all_errors.extend(lint_doc_reference(doc_path, kind, token))

    if all_errors:
        print("DOC LINT FAILED")
        for err in all_errors:
            print(f"- {err}")
        return 2

    print("DOC LINT OK")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
