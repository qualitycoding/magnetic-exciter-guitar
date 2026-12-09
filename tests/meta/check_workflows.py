"""FROZEN — DO NOT MODIFY. T-META-004 (Rule 14, skill ci-gate-must-be-able-to-fail): no workflow under
.github/workflows uses a failure-swallowing idiom, and every job sets shell: bash defaults or every multi-line run
block with a pipe starts with 'set -euo pipefail'. Also rejects '-latest' runner labels (3.9)."""
import pathlib, re, sys
root = pathlib.Path(__file__).resolve().parents[2]
bad = []
for wf in sorted((root / ".github" / "workflows").glob("*.yml")):
    t = wf.read_text(encoding="utf-8")
    rel = wf.relative_to(root).as_posix()
    for pat in (r"\|\|\s*true", r"continue-on-error\s*:\s*true", r"\bset \+e\b", r"--allow-surviving"):
        if re.search(pat, t):
            bad.append(f"{rel}: forbidden idiom /{pat}/")
    if re.search(r"runs-on:\s*[\w-]*-latest", t) or re.search(r"-latest['\"]?\s*[,\]]", t):
        bad.append(f"{rel}: '-latest' runner label")
    for m in re.finditer(r"run:\s*\|\n((?:[ \t]+.*\n?)+)", t):
        block = m.group(1)
        if "|" in block.replace("||", "") and "set -euo pipefail" not in block and "shell: bash" not in t:
            bad.append(f"{rel}: run block with a pipe lacks 'set -euo pipefail'")
print("\n".join(bad) or "workflows OK")
sys.exit(1 if bad else 0)
