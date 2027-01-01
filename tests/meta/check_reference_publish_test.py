#!/usr/bin/env python3
# FROZEN — DO NOT MODIFY (tests/FROZEN_MANIFEST.sha256). T-META-007, adopted by amendment D-050 (moved from scripts/).
# SPDX-License-Identifier: Apache-2.0
"""Rule 14 test for scripts/check_reference_publish.py (plan D-043 (4)).

Builds a throwaway repository with one private (non-redistributable) reference, one CC0 reference and a manifest-listed
pair, and requires the check to REFUSE an exact copy and a trimmed copy of the private reference, a manifest-less
pair, a link record without the flag and an unknown audio file, and to ACCEPT the CC0 file, the manifest-listed pair
and the demo WAVs. Run: python3 tests/meta/check_reference_publish_test.py
"""
import hashlib
import importlib.util
import json
import pathlib
import random
import struct
import subprocess
import sys
import tempfile

HERE = pathlib.Path(__file__).resolve().parent
SCRIPT = HERE.parents[1] / "scripts" / "check_reference_publish.py"


def wav(samples):
    data = b"".join(struct.pack("<h", s) for s in samples)
    return b"RIFF" + struct.pack("<I", 36 + len(data)) + b"WAVEfmt " + struct.pack("<IHHIIHH", 16, 1, 1, 44100, 88200, 2, 16) \
        + b"data" + struct.pack("<I", len(data)) + data


def noise(seed, n):
    rng = random.Random(seed)
    return [rng.randint(-20000, 20000) for _ in range(n)]


def sha(b):
    return hashlib.sha256(b).hexdigest()


def run(root, *args):
    r = subprocess.run([sys.executable, "-I", str(SCRIPT), "--root", str(root), *args], capture_output=True, text=True)
    return r.returncode, r.stderr


def record(rid, data, redistributable):
    return {"id": rid, "url": "https://example.invalid/" + rid, "author": "a", "licence": "CC0-1.0" if redistributable else "none",
            "licence_read": "2026-01-01", "sha256": sha(data), "redistributable": redistributable}


def main():
    failures = []

    def expect(name, got, want):
        ok = got == want
        print(("PASS " if ok else "FAIL ") + name)
        if not ok:
            failures.append(name)

    with tempfile.TemporaryDirectory() as t:
        root = pathlib.Path(t) / "repo"
        (root / "demos").mkdir(parents=True)
        (root / "references").mkdir()
        (root / ".refs").mkdir()
        (root / "demos" / "demo-01.events").write_text("on 60 1.0\n")
        private = wav(noise(1, 60000))
        cc0 = wav(noise(2, 60000))
        (root / ".refs" / "PRIV").write_bytes(private)
        links = [record("REF-P/PRIV", private, False), record("REF-C/CC0", cc0, True)]
        (root / "references" / "LINKS.json").write_text(json.dumps(links))
        subprocess.run(["git", "init", "-q"], cwd=root, check=True)
        subprocess.run(["git", "add", "-A"], cwd=root, check=True)
        subprocess.run(["git", "-c", "user.name=t", "-c", "user.email=t@t", "commit", "-q", "-m", "t"], cwd=root, check=True)

        def bundle(name, files):
            d = pathlib.Path(t) / name
            d.mkdir()
            for rel, data in files.items():
                p = d / rel
                p.parent.mkdir(parents=True, exist_ok=True)
                p.write_bytes(data if isinstance(data, bytes) else data.encode())
            return d

        demo = wav(noise(3, 5000))
        pair = wav(noise(4, 5000))
        manifest = {"files": {"pair-01/A.wav": {"sha256": sha(pair), "sources": ["REF-C/CC0"]}}}
        base = {"demo-01.wav": demo, "README.md": "x", "SHA256SUMS": "x"}
        rc, err = run(root, str(bundle("ok", {**base, "REF-C-copy.wav": cc0, "pairs/MANIFEST.json": json.dumps(manifest),
                                              "pairs/pair-01/A.wav": pair})))
        expect("accepts demos, a CC0 reference file and a manifest-listed pair", rc, 0)
        rc, err = run(root, str(bundle("exact", {**base, "x.wav": private})))
        expect("refuses an exact copy of a private reference", (rc, "PRIV" in err), (1, True))
        pcm = private[44:]
        trimmed = wav([struct.unpack("<h", pcm[i:i + 2])[0] for i in range(2 * 7001, 2 * 30001, 2)])
        rc, err = run(root, str(bundle("trim", {**base, "y.wav": trimmed})))
        expect("refuses a trimmed copy of a private reference", (rc, "stretch of the private reference REF-P/PRIV" in err), (1, True))
        shifted = wav([0] + [struct.unpack("<h", pcm[i:i + 2])[0] for i in range(0, len(pcm), 2)])
        rc, err = run(root, str(bundle("shift", {**base, "z.wav": shifted})))
        expect("refuses a copy shifted by one sample", (rc, "stretch of the private reference" in err), (1, True))
        rc, err = run(root, str(bundle("unknown", {**base, "other.wav": wav(noise(9, 5000))})))
        expect("refuses an audio file that is not on the allowlist", rc, 1)
        rc, err = run(root, str(bundle("nomanifest", {**base, "pairs/pair-01/A.wav": pair})))
        expect("refuses a pair that is not in the manifest", rc, 1)
        bad = {"files": {"pair-01/A.wav": {"sha256": sha(pair), "sources": ["REF-P/PRIV"]}}}
        rc, err = run(root, str(bundle("privpair", {**base, "pairs/MANIFEST.json": json.dumps(bad), "pairs/pair-01/A.wav": pair})))
        expect("refuses a pair derived from a private reference", rc, 1)
        rc, err = run(root, str(bundle("stray", {**base, "notes.bin": "q"})))
        expect("refuses a stray untracked file", rc, 1)
        (root / "references" / "LINKS.json").write_text(json.dumps([{k: v for k, v in links[1].items() if k != "redistributable"}]))
        rc, err = run(root, str(bundle("noflag", dict(base))))
        expect("refuses a link record without the redistributable flag", rc, 1)
        (root / "references" / "LINKS.json").write_text(json.dumps(links))
        # tree mode: a tracked private copy must fail, a tracked CC0 file must pass
        (root / "ref").mkdir()
        (root / "ref" / "c.wav").write_bytes(cc0)
        subprocess.run(["git", "add", "ref/c.wav"], cwd=root, check=True)
        subprocess.run(["git", "-c", "user.name=t", "-c", "user.email=t@t", "commit", "-q", "-m", "c"], cwd=root, check=True)
        rc, err = run(root, "--tree")
        expect("tree mode accepts a tracked CC0 reference", rc, 0)
        (root / "ref" / "p.wav").write_bytes(private)
        subprocess.run(["git", "add", "ref/p.wav"], cwd=root, check=True)
        subprocess.run(["git", "-c", "user.name=t", "-c", "user.email=t@t", "commit", "-q", "-m", "p"], cwd=root, check=True)
        rc, err = run(root, "--tree")
        expect("tree mode refuses a tracked private reference", rc, 1)
    print("FAILED: " + ", ".join(failures) if failures else "all checks passed")
    return 1 if failures else 0


if __name__ == "__main__":
    sys.exit(main())
