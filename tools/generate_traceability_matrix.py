import argparse
import csv
import os
import re
from typing import Iterable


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


def find_req_ids(text: str, token: str) -> list[str]:
    req_re = re.compile(rf"\bREQ-{re.escape(token)}-\d{{3}}\b")
    return sorted(set(req_re.findall(text)))


def find_tc_ids(text: str, token: str) -> list[str]:
    tc_re = re.compile(rf"\bTC-{re.escape(token)}-\d{{3}}\b")
    return sorted(set(tc_re.findall(text)))


def find_tc_ids_for_requirement(swut_text: str, token: str, req_id: str) -> list[str]:
    """Return TC IDs that reference a given requirement ID on the same line.

    This matches the convention enforced by tools/traceability_lint.py:
    `TC-<TOKEN>-NNN ... REQ-<TOKEN>-MMM`.
    """
    if not swut_text:
        return []

    tc_line_re = re.compile(
        rf"\b(TC-{re.escape(token)}-\d{{3}})\b[^\n]*\b{re.escape(req_id)}\b"
    )
    return sorted(set(m.group(1) for m in tc_line_re.finditer(swut_text)))


def safe_read(path: str) -> str:
    if not os.path.exists(path):
        return ""
    return read_text(path)


def write_csv(path: str, rows: Iterable[dict]) -> None:
    os.makedirs(os.path.dirname(path), exist_ok=True)
    fieldnames = [
        "Module",
        "SWRS_ID",
        "Requirement",
        "Verification_Method",
        "SWS_Ref",
        "SWAD_Ref",
        "SWDD_Ref",
        "SWUT_ID",
        "Code_Ref",
        "Test_Ref",
        "Status",
        "Notes",
    ]

    with open(path, "w", encoding="utf-8", newline="\n") as handle:
        writer = csv.DictWriter(handle, fieldnames=fieldnames)
        writer.writeheader()
        for row in rows:
            writer.writerow({k: row.get(k, "") for k in fieldnames})


def posix_path(*parts: str) -> str:
    return "/".join(p.strip("/\\") for p in parts if p)


def main() -> int:
    parser = argparse.ArgumentParser(description="Generate traceability matrix from doc pack")
    parser.add_argument("--product-scope", default="docs/PRODUCT_SCOPE.md")
    parser.add_argument(
        "--out",
        default=os.path.join("evidence", "03_Requirements_Architecture", "TRACEABILITY_MATRIX.csv"),
    )
    args = parser.parse_args()

    modules = parse_scope_modules(args.product_scope)

    rows: list[dict] = []
    for module in modules:
        token = module_token(module)

        srs_path = os.path.join("docs", "SRS", f"{module}.md")
        swad_ref = posix_path("docs", "SWAD", f"{module}.md")
        swdd_ref = posix_path("docs", "SWDD", f"{module}.md")
        swut_path = os.path.join("docs", "SWUT", f"{module}.md")

        srs_text = safe_read(srs_path)
        swut_text = safe_read(swut_path)

        req_ids = find_req_ids(srs_text, token)
        module_tc_ids = find_tc_ids(swut_text, token)

        # Create at least one row per requirement.
        for rid in req_ids:
            tc_ids_for_req = find_tc_ids_for_requirement(swut_text, token, rid)
            rows.append(
                {
                    "Module": module,
                    "SWRS_ID": "",
                    "Requirement": rid,
                    "Verification_Method": "Unit Test (host)" if os.path.exists(swut_path) else "",
                    "SWS_Ref": "",
                    "SWAD_Ref": swad_ref,
                    "SWDD_Ref": swdd_ref,
                    "SWUT_ID": ";".join(tc_ids_for_req) if tc_ids_for_req else "",
                    "Code_Ref": posix_path("src", module),
                    "Test_Ref": "tests",
                    "Status": "DRAFT",
                    "Notes": "",
                }
            )

        # If SWUT exists but doesn't contain any recognizable TC IDs, still emit a hint row.
        if req_ids and os.path.exists(swut_path) and not module_tc_ids:
            rows.append(
                {
                    "Module": module,
                    "SWRS_ID": "",
                    "Requirement": "",
                    "Verification_Method": "Unit Test (host)",
                    "SWS_Ref": "",
                    "SWAD_Ref": swad_ref,
                    "SWDD_Ref": swdd_ref,
                    "SWUT_ID": "",
                    "Code_Ref": posix_path("src", module),
                    "Test_Ref": "tests",
                    "Status": "DRAFT",
                    "Notes": "SWUT exists but no TC-<TOKEN>-NNN identifiers found",
                }
            )

    write_csv(args.out, rows)
    print(f"TRACEABILITY GENERATED: {args.out} rows={len(rows)}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
