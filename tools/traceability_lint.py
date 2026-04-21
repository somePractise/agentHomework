import argparse
import csv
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


def requirement_id_regex(token: str) -> re.Pattern:
    return re.compile(rf"\bREQ-{re.escape(token)}-\d{{3}}\b")


def tc_for_req_regex(token: str, req_id: str) -> re.Pattern:
    # Require TC line to mention the REQ explicitly.
    return re.compile(rf"\bTC-{re.escape(token)}-\d{{3}}\b[^\n]*\b{re.escape(req_id)}\b")


def has_placeholders(text: str) -> bool:
    return any(p.search(text) for p in PLACEHOLDER_PATTERNS)


def load_traceability_csv(path: str) -> set[str]:
    if not os.path.exists(path):
        return set()
    with open(path, "r", encoding="utf-8") as handle:
        reader = csv.DictReader(handle)
        reqs: set[str] = set()
        for row in reader:
            rid = (row.get("Requirement") or "").strip()
            if rid:
                reqs.add(rid)
        return reqs


def main() -> int:
    parser = argparse.ArgumentParser(description="Gate 3 traceability lint")
    parser.add_argument("--product-scope", default="docs/PRODUCT_SCOPE.md")
    parser.add_argument(
        "--trace",
        default=os.path.join("evidence", "03_Requirements_Architecture", "TRACEABILITY_MATRIX.csv"),
    )
    parser.add_argument("--min-reqs", type=int, default=8)
    args = parser.parse_args()

    modules = parse_scope_modules(args.product_scope)
    trace_reqs = load_traceability_csv(args.trace)

    all_errors: list[str] = []

    for module in modules:
        token = module_token(module)
        srs_path = os.path.join("docs", "SRS", f"{module}.md")
        swad_path = os.path.join("docs", "SWAD", f"{module}.md")
        swdd_path = os.path.join("docs", "SWDD", f"{module}.md")
        swut_path = os.path.join("docs", "SWUT", f"{module}.md")

        # Basic existence checks
        for kind, path in [("SRS", srs_path), ("SWAD", swad_path), ("SWDD", swdd_path), ("SWUT", swut_path)]:
            if not os.path.exists(path):
                all_errors.append(f"Missing {kind} file: {path}")
                continue
            text = read_text(path)
            if has_placeholders(text):
                all_errors.append(f"Placeholder content detected in {path}")

        if not os.path.exists(srs_path):
            continue

        srs_text = read_text(srs_path)
        req_re = requirement_id_regex(token)
        reqs = sorted(set(req_re.findall(srs_text)))
        if len(reqs) < args.min_reqs:
            all_errors.append(f"Too few SRS requirement IDs in {srs_path}: found {len(reqs)}, need >= {args.min_reqs}")
            continue

        swad_text = read_text(swad_path) if os.path.exists(swad_path) else ""
        swdd_text = read_text(swdd_path) if os.path.exists(swdd_path) else ""
        swut_text = read_text(swut_path) if os.path.exists(swut_path) else ""

        for rid in reqs:
            if rid not in trace_reqs:
                all_errors.append(f"Requirement missing in traceability matrix: {rid} ({module})")

            if rid not in swad_text:
                all_errors.append(f"Requirement not referenced in SWAD: {rid} ({swad_path})")
            if rid not in swdd_text:
                all_errors.append(f"Requirement not referenced in SWDD: {rid} ({swdd_path})")
            if rid not in swut_text:
                all_errors.append(f"Requirement not referenced in SWUT: {rid} ({swut_path})")

            # Enforce at least one TC for each REQ.
            if not tc_for_req_regex(token, rid).search(swut_text):
                all_errors.append(f"No TC references {rid} in {swut_path} (expected TC-{token}-NNN ... {rid})")

    if all_errors:
        print("TRACEABILITY LINT FAILED")
        for err in all_errors:
            print(f"- {err}")
        return 2

    print("TRACEABILITY LINT OK")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
