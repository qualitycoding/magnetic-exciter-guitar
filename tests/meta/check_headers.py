"""FROZEN — DO NOT MODIFY. T-META-003: every frozen test source carries the FROZEN header and names at least one
decision or assumption it enforces (D-### or A-###), and every T-ID appears in plan/TRACEABILITY.md."""
import pathlib, re, sys
root = pathlib.Path(__file__).resolve().parents[2]
trace = (root / "plan" / "TRACEABILITY.md").read_text(encoding="utf-8")
bad = []
for p in sorted([*root.glob("tests/**/*.cpp"), *root.glob("tests/meta/*.py")]):
    head = p.read_text(encoding="utf-8")[:1500]
    rel = p.relative_to(root).as_posix()
    if "FROZEN — DO NOT MODIFY" not in head:
        bad.append(f"{rel}: no FROZEN header")
    if p.suffix == ".cpp" and not re.search(r"\b[DA]-\d{3}\b", head):
        bad.append(f"{rel}: header names no D-### or A-###")
    for tid in set(re.findall(r"T-[A-Z]+-\d{3}", p.read_text(encoding="utf-8"))):
        if tid not in trace:
            bad.append(f"{rel}: {tid} missing from plan/TRACEABILITY.md")
print("\n".join(bad) or "test headers OK")
sys.exit(1 if bad else 0)
