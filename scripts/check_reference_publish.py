#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0
"""Fail-closed publication check for listening references (plan D-043 (3), D-044).

  check_reference_publish.py [--root DIR] BUNDLE_DIR     an evidence bundle about to be pushed
  check_reference_publish.py [--root DIR] --tree [REV]   the audio files tracked in a git revision (default HEAD)

The allowlist. A publication may contain, besides the repository's own tracked source files, only:
  * the demo WAVs (a top-level <stem>.wav for every demos/<stem>.events), SHA256SUMS and README.md;
  * audio files whose sha256 matches a record of references/LINKS.json with "redistributable": true;
  * pair files listed in pairs/MANIFEST.json (listening/pairs/MANIFEST.json in a tree), with the sha256 listed there,
    all of whose source reference ids are redistributable.
Anything else that is audio fails, and so does a file whose sha256 equals a non-redistributable record, a file that
contains a stretch of a private reference (an exact or trimmed copy of its PCM data; the private files live in the
git-ignored .refs/ and are compared when present) and a link record without a boolean "redistributable" flag.
Lossy re-encodings and resampled copies are not detected: the owner keeps private references out of every command that
publishes (D-043 (2)). Standard library only.
"""
import argparse
import hashlib
import json
import pathlib
import struct
import subprocess
import sys

AUDIO = {".wav", ".flac", ".mp3", ".ogg", ".oga", ".opus", ".aif", ".aiff", ".m4a", ".aac", ".wma"}
REQUIRED = ("id", "url", "author", "licence", "licence_read", "sha256", "redistributable")
WINDOW = 4096  # bytes of PCM data that must match for a "trimmed copy" finding
HOP = 1024


def sha256_file(path):
    h = hashlib.sha256()
    with open(path, "rb") as f:
        for block in iter(lambda: f.read(1 << 20), b""):
            h.update(block)
    return h.hexdigest()


def sha256_bytes(b):
    return hashlib.sha256(b).hexdigest()


def pcm_data(raw):
    """The bytes of the 'data' chunk of a RIFF/WAVE file, or the whole file if it is not one."""
    if raw[:4] != b"RIFF" or raw[8:12] != b"WAVE":
        return raw
    i = 12
    while i + 8 <= len(raw):
        cid, size = raw[i:i + 4], struct.unpack("<I", raw[i + 4:i + 8])[0]
        if cid == b"data":
            return raw[i + 8:i + 8 + size]
        i += 8 + size + (size & 1)
    return raw


def fingerprints(data):
    """Hashes of every HOP-th window of WINDOW bytes of the data."""
    return {hash(data[i:i + WINDOW]) for i in range(0, max(len(data) - WINDOW, 0) + 1, HOP) if len(data) >= WINDOW}


def shares_stretch(candidate, prints):
    """True if any window of the candidate (at every byte offset) equals a fingerprinted window of the reference."""
    if len(candidate) < WINDOW:
        return False
    for i in range(0, len(candidate) - WINDOW + 1):
        if hash(candidate[i:i + WINDOW]) in prints:
            return True
    return False


class Check:
    def __init__(self, root):
        self.root = pathlib.Path(root)
        self.errors = []
        self.records = {}
        self.by_sha = {}
        self.load_links()
        self.private_prints = self.load_private()

    def fail(self, msg):
        self.errors.append(msg)

    def load_links(self):
        p = self.root / "references" / "LINKS.json"
        if not p.exists():
            return
        try:
            recs = json.loads(p.read_text(encoding="utf-8"))
        except ValueError as e:
            self.fail(f"references/LINKS.json is not valid JSON: {e}")
            return
        for r in recs if isinstance(recs, list) else []:
            rid = r.get("id", "<no id>") if isinstance(r, dict) else "<not an object>"
            if not isinstance(r, dict) or any(k not in r for k in REQUIRED) or not isinstance(r.get("redistributable"), bool):
                self.fail(f"link record {rid} lacks a field or its boolean redistributable flag")
                continue
            self.records[rid] = r
            self.by_sha.setdefault(r["sha256"], []).append(r)

    def load_private(self):
        prints = {}
        for rid, r in self.records.items():
            if r["redistributable"]:
                continue
            f = self.root / ".refs" / pathlib.PurePosixPath(rid).name
            if f.exists():
                prints[rid] = fingerprints(pcm_data(f.read_bytes()))
        return prints

    def redistributable_sha(self, sha):
        return any(r["redistributable"] for r in self.by_sha.get(sha, []))

    def manifest_ok(self, manifest_path, relname, sha):
        """relname is the pair file's path relative to the manifest's folder."""
        try:
            man = json.loads(pathlib.Path(manifest_path).read_text(encoding="utf-8"))
        except (OSError, ValueError):
            return False
        entry = (man.get("files") or {}).get(relname)
        if not isinstance(entry, dict) or entry.get("sha256") != sha:
            return False
        srcs = entry.get("sources") or []
        return bool(srcs) and all(s in self.records and self.records[s]["redistributable"] for s in srcs)

    def check_audio(self, label, data, sha, allowed_reason):
        if sha in self.by_sha and not self.redistributable_sha(sha):
            self.fail(f"{label}: sha256 equals the non-redistributable reference {self.by_sha[sha][0]['id']}")
            return
        pcm = pcm_data(data)
        for rid, prints in self.private_prints.items():
            if shares_stretch(pcm, prints):
                self.fail(f"{label}: contains a stretch of the private reference {rid}")
                return
        if not allowed_reason:
            self.fail(f"{label}: audio file that is not on the allowlist")

    def demo_stems(self):
        return {p.stem for p in (self.root / "demos").glob("*.events")}

    def tracked_hashes(self):
        out = subprocess.run(["git", "ls-files", "-z"], cwd=self.root, capture_output=True, check=True).stdout
        return {sha256_file(self.root / n.decode()) for n in out.split(b"\0") if n and (self.root / n.decode()).is_file()}

    def bundle(self, d):
        d = pathlib.Path(d)
        stems, tracked = self.demo_stems(), self.tracked_hashes()
        manifest = d / "pairs" / "MANIFEST.json"
        for f in sorted(p for p in d.rglob("*") if p.is_file() and ".git" not in p.relative_to(d).parts):
            rel = f.relative_to(d).as_posix()
            data = f.read_bytes()
            sha = sha256_bytes(data)
            if f.suffix.lower() in AUDIO:
                ok = (len(f.relative_to(d).parts) == 1 and f.suffix.lower() == ".wav" and f.stem in stems) \
                    or self.redistributable_sha(sha) \
                    or (f.parts and (d / "pairs") in f.parents and self.manifest_ok(manifest, f.relative_to(d / "pairs").as_posix(), sha))
                self.check_audio(rel, data, sha, ok)
            elif rel not in ("SHA256SUMS", "README.md", "pairs/MANIFEST.json") and sha not in tracked:
                if sha in self.by_sha and not self.redistributable_sha(sha):
                    self.fail(f"{rel}: sha256 equals the non-redistributable reference {self.by_sha[sha][0]['id']}")
                else:
                    self.fail(f"{rel}: file that is neither a tracked source file nor on the allowlist")

    def tree(self, rev):
        names = subprocess.run(["git", "ls-tree", "-r", "-z", "--name-only", rev], cwd=self.root, capture_output=True,
                               check=True).stdout.split(b"\0")
        manifest_rel = "listening/pairs/MANIFEST.json"
        blob = lambda n: subprocess.run(["git", "show", f"{rev}:{n}"], cwd=self.root, capture_output=True, check=True).stdout
        tmp_manifest = None
        if manifest_rel.encode() in names:
            tmp_manifest = self.root / ".manifest-check.tmp"
            tmp_manifest.write_bytes(blob(manifest_rel))
        try:
            for n in sorted(x.decode() for x in names if x):
                if pathlib.PurePosixPath(n).suffix.lower() not in AUDIO:
                    continue
                data = blob(n)
                sha = sha256_bytes(data)
                ok = self.redistributable_sha(sha) or (
                    tmp_manifest is not None and n.startswith("listening/pairs/")
                    and self.manifest_ok(tmp_manifest, n[len("listening/pairs/"):], sha))
                self.check_audio(n, data, sha, ok)
        finally:
            if tmp_manifest is not None and tmp_manifest.exists():
                tmp_manifest.unlink()


def main(argv):
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--root", default=str(pathlib.Path(__file__).resolve().parents[1]))
    ap.add_argument("--tree", nargs="?", const="HEAD", default=None)
    ap.add_argument("bundle", nargs="?")
    a = ap.parse_args(argv)
    if (a.tree is None) == (a.bundle is None):
        ap.error("give either a bundle directory or --tree")
    c = Check(a.root)
    if a.tree is not None:
        c.tree(a.tree)
    else:
        c.bundle(a.bundle)
    for e in c.errors:
        print(f"REFUSED: {e}", file=sys.stderr)
    if c.errors:
        return 1
    print("reference publication check: OK")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
