"""FROZEN — DO NOT MODIFY. T-META-002: regenerate the golden fixtures and compare bytes with the frozen copy.
Usage: python tests/meta/check_golden.py  (from the repository root, with the pinned numpy/scipy)."""
import pathlib, subprocess, sys, tempfile
root = pathlib.Path(__file__).resolve().parents[2]
with tempfile.TemporaryDirectory() as d:
    out = pathlib.Path(d) / "golden_data.inc"
    r = subprocess.run([sys.executable, "tools/oracle/make_golden.py", str(out)], cwd=root)
    if r.returncode != 0:
        print("generator failed"); sys.exit(1)
    same = out.read_bytes() == (root / "tests/golden/golden_data.inc").read_bytes()
print("golden fixtures reproduce" if same else "golden fixtures differ from the generator output")
sys.exit(0 if same else 1)
