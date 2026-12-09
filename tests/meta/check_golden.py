"""FROZEN — DO NOT MODIFY. T-META-002: regenerate the golden fixtures and compare them with the frozen copy\n(identical text, numbers equal to 1e-12 relative).
Usage: python tests/meta/check_golden.py  (from the repository root, with the pinned numpy/scipy)."""
import pathlib, subprocess, sys, tempfile
root = pathlib.Path(__file__).resolve().parents[2]
with tempfile.TemporaryDirectory() as d:
    out = pathlib.Path(d) / "golden_data.inc"
    r = subprocess.run([sys.executable, "tools/oracle/make_golden.py", str(out)], cwd=root)
    if r.returncode != 0:
        print("generator failed"); sys.exit(1)
    new, old = out.read_text(), (root / "tests/golden/golden_data.inc").read_text()
# Compare text with numbers masked, then numbers to 1e-12 relative: numpy's results differ in the last digit
# between CPUs with and without AVX-512 (pre-mortem R-002), which the C++ tests' 1e-10 tolerances absorb.
import re
num = re.compile(r"-?\d+\.\d*(?:e[-+]?\d+)?|-?\d+e[-+]?\d+")
same = num.sub("#", new) == num.sub("#", old)
if same:
    a, b = [float(x) for x in num.findall(new)], [float(x) for x in num.findall(old)]
    same = len(a) == len(b) and all(abs(x - y) <= 1e-12 * max(abs(x), abs(y)) or abs(x - y) <= 1e-300 for x, y in zip(a, b))
print("golden fixtures reproduce (to 1e-12 relative)" if same else "golden fixtures differ from the generator output")
sys.exit(0 if same else 1)
