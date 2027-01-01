"""FROZEN — DO NOT MODIFY. T-META-001: every path in tests/FROZEN_MANIFEST.sha256 exists and matches its hash,
and every file under tests/ (except the manifest, README.md and caches) is listed. Exit 0 = pass.
Lines are compared after reading bytes; .gitattributes pins tests/** to LF so hashes agree on Windows."""
import hashlib, pathlib, sys
root = pathlib.Path(__file__).resolve().parents[2]
man = root / "tests" / "FROZEN_MANIFEST.sha256"
listed, bad = set(), []
for line in man.read_text(encoding="utf-8").splitlines():
    if not line.strip():
        continue
    digest, rel = line.split(None, 1)
    rel = rel.strip().lstrip("*")
    listed.add(rel)
    p = root / rel
    if not p.is_file():
        bad.append(f"missing: {rel}")
    elif hashlib.sha256(p.read_bytes()).hexdigest() != digest:
        bad.append(f"hash mismatch: {rel}")
for p in (root / "tests").rglob("*"):
    if p.is_file() and "__pycache__" not in p.parts:
        rel = p.relative_to(root).as_posix()
        if rel not in listed and rel not in ("tests/FROZEN_MANIFEST.sha256", "tests/README.md"):
            bad.append(f"unlisted file under tests/: {rel}")
print("\n".join(bad) or "freeze manifest OK")
sys.exit(1 if bad else 0)
