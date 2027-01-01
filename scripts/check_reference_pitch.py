#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0
"""Pitch check of the listening references (S-LISTEN action 0).

For every REF-01 and REF-02 record of references/LINKS.json that names a pitch on its page, measure the fundamental
with YIN on the middle half of the file and the strongest spectral peak of the same stretch, and compare with the name:
a file passes if the YIN pitch is within 50 cents of the named pitch and the strongest peak is the fundamental
(within 50 cents of it). Records whose page was not read have no named pitch and are reported as excluded.

  python3 scripts/check_reference_pitch.py [--out listening/pitch_check.json]
"""
import argparse
import json
import math
import pathlib
import re
import sys

import numpy as np
import soundfile as sf

NOTE = {"C": 0, "D": 2, "E": 4, "F": 5, "G": 7, "A": 9, "B": 11}


def named_pitch(title):
    """MIDI note from a Freesound page title ('EBow_Guitar_A#5_RS.wav', 'EBow guitar drone - Bb2 (B flat)', 'G3')."""
    if not title:
        return None
    m = re.search(r"(?:_|- )([A-G])([#b]?)(-?\d)(?:_|\.| |$)", title)
    if not m:
        return None
    n = NOTE[m.group(1)] + (1 if m.group(2) == "#" else -1 if m.group(2) == "b" else 0)
    return 12 * (int(m.group(3)) + 1) + n


def yin(x, fs, fmin=60.0, fmax=1800.0, thr=0.12):
    w = int(fs / fmin) + 1
    n = len(x) - w
    if n <= 0:
        return None
    # difference function by FFT
    size = 1 << (len(x) + w).bit_length()
    f = np.fft.rfft(x, size)
    acf = np.fft.irfft(f * np.conj(f), size)[:w]
    cs = np.concatenate([[0.0], np.cumsum(x ** 2)])
    d = np.empty(w)
    for tau in range(w):
        d[tau] = (cs[n] - cs[0]) + (cs[n + tau] - cs[tau]) - 2 * acf[tau]
    cm = np.ones(w)
    run = np.cumsum(d[1:])
    cm[1:] = d[1:] * np.arange(1, w) / np.maximum(run, 1e-30)
    lo, hi = int(fs / fmax), w - 1
    tau = None
    for t in range(max(lo, 2), hi):
        if cm[t] < thr:
            while t + 1 < hi and cm[t + 1] < cm[t]:
                t += 1
            tau = t
            break
    if tau is None:
        tau = int(np.argmin(cm[max(lo, 2):hi])) + max(lo, 2)
    a, b, c = cm[tau - 1], cm[tau], cm[tau + 1]
    den = a - 2 * b + c
    off = 0.5 * (a - c) / den if den else 0.0
    return fs / (tau + off)


def cents(f, ref):
    return 1200 * math.log2(f / ref)


def analyse(path, midi):
    x, fs = sf.read(path, dtype="float64", always_2d=True)
    x = x.mean(axis=1)
    n = len(x)
    mid = x[n // 4: n // 4 + n // 2]
    seg = mid[: int(1.0 * fs)]            # the first second of the middle half, enough periods even for D2
    seg = seg - seg.mean()
    f0 = yin(seg[: int(0.5 * fs)], fs)
    spec = np.abs(np.fft.rfft(mid[: 1 << 18] * np.hanning(min(len(mid), 1 << 18))))
    freqs = np.fft.rfftfreq(min(len(mid), 1 << 18), 1 / fs)
    peak = freqs[1 + int(np.argmax(spec[1:]))]
    want = 440.0 * 2 ** ((midi - 69) / 12) if midi is not None else None
    return {"fs": fs, "frames": n, "yin_hz": f0, "peak_hz": float(peak), "want_hz": want,
            "yin_cents": cents(f0, want) if want and f0 else None,
            "peak_vs_yin_cents": cents(peak, f0) if f0 else None,
            "dominant_partial": int(round(peak / want)) if want else None}


def main(argv):
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--out", default="listening/pitch_check.json")
    a = ap.parse_args(argv)
    root = pathlib.Path(__file__).resolve().parents[1]
    recs = json.loads((root / "references" / "LINKS.json").read_text())
    out = []
    for r in recs:
        if r["id"].startswith("REF-03"):
            continue
        midi = named_pitch(r.get("page_title")) if r.get("licence_page_read") else None
        if midi is None:
            out.append({"id": r["id"], "file": r["file"], "named_midi": None, "pass": False,
                        "reason": "no pitch name from a page that was read"})
            continue
        m = analyse(root / r["file"], midi)
        ok = m["yin_cents"] is not None and abs(m["yin_cents"]) <= 50 and m["dominant_partial"] == 1 \
            and abs(m["peak_vs_yin_cents"]) <= 50
        why = []
        if m["yin_cents"] is None or abs(m["yin_cents"]) > 50:
            why.append(f"pitch {m['yin_cents']:+.0f} cents from the name")
        if m["dominant_partial"] != 1:
            why.append(f"dominant partial {m['dominant_partial']} of the named pitch (Harmonic mode)")
        out.append({"id": r["id"], "file": r["file"], "named_midi": midi, "pass": bool(ok),
                    "reason": "; ".join(why), **m})
        print(f"{r['id']:>16} named {midi:3d} yin {m['yin_hz']:.2f} Hz ({m['yin_cents']:+.1f} cents) "
              f"peak {m['peak_hz']:.2f} Hz ({m['peak_vs_yin_cents']:+.1f} vs yin) {'ok' if ok else 'EXCLUDED'}", flush=True)
    p = root / a.out
    p.parent.mkdir(parents=True, exist_ok=True)
    p.write_text(json.dumps(out, indent=1) + "\n")
    print(f"{sum(o['pass'] for o in out)} of {len(out)} pass; wrote {a.out}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
