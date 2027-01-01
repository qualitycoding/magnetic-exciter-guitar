#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0
"""Prepare the (reference, render) inputs of the blind pairs (D-043 step 6).

  python3 scripts/prepare_pair_inputs.py --selection listening/pairs/SELECTION.json --render-dir DIR --out DIR

For each selected reference, the reference file and the matching render DIR/<stem>.wav (48 kHz float32 from mxg_render)
are converted to 44.1 kHz, 16-bit, mono (stereo summed to mid; scipy.signal.resample_poly(x, 147, 160) for the
48 kHz render), the onset is found (first 10 ms frame 20 dB above the noise floor), 6.0 s are cut from the onset with
20 ms fades, and the render's RMS over the cut is matched to the reference's. Outputs OUT/ref/<stem>.wav and
OUT/cand/<stem>.wav, the inputs of make_blind_pairs.py.
"""
import argparse
import json
import pathlib
import sys

import numpy as np
import soundfile as sf
from scipy.signal import resample_poly

FS = 44100
SECONDS = 6.0
FADE = 0.020
FRAME = 0.010


def to_mono(x):
    x = np.asarray(x, dtype=np.float64)
    return x.mean(axis=1) if x.ndim > 1 else x


def to_44k(x, fs):
    if fs == FS:
        return x
    if fs == 48000:
        return resample_poly(x, 147, 160)
    raise SystemExit(f"unsupported sample rate {fs}")


def onset(x, fs):
    n = int(FRAME * fs)
    frames = x[: len(x) // n * n].reshape(-1, n)
    rms = np.sqrt(np.mean(frames ** 2, axis=1))
    # the references start inside their swell (no silent lead-in), so the noise floor is the quietest of the first
    # three 10 ms frames, floored at -100 dBFS for the render's digital silence
    floor = max(float(np.min(rms[:3])), 1e-5)
    above = np.flatnonzero(rms > floor * 10 ** (20 / 20))
    if not above.size:
        # a swell that never rises 20 dB above its own first frames (REF-01/43462): the cut starts at the file start
        return 0
    return int(above[0]) * n


def cut(x, fs):
    i0 = onset(x, fs)
    n = int(SECONDS * fs)
    seg = x[i0:i0 + n]
    if len(seg) < n:
        raise SystemExit(f"only {len(seg) / fs:.2f} s after the onset, {SECONDS} s needed")
    seg = seg.copy()
    f = int(FADE * fs)
    ramp = 0.5 - 0.5 * np.cos(np.pi * np.arange(f) / f)
    seg[:f] *= ramp
    seg[-f:] *= ramp[::-1]
    return seg, i0 / fs


def rms(x):
    return float(np.sqrt(np.mean(x ** 2)))


def main(argv):
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--selection", required=True)
    ap.add_argument("--render-dir", required=True)
    ap.add_argument("--out", required=True)
    a = ap.parse_args(argv)
    root = pathlib.Path(__file__).resolve().parents[1]
    sel = json.loads(pathlib.Path(a.selection).read_text())["selected"]
    out = pathlib.Path(a.out)
    (out / "ref").mkdir(parents=True, exist_ok=True)
    (out / "cand").mkdir(parents=True, exist_ok=True)
    report = {}
    for s in sel:
        r, fr = sf.read(root / s["file"], dtype="float64")
        c, fc = sf.read(pathlib.Path(a.render_dir) / f"{s['stem']}.wav", dtype="float64")
        r, c = to_44k(to_mono(r), fr), to_44k(to_mono(c), fc)
        rseg, ro = cut(r, FS)
        cseg, co = cut(c, FS)
        gain = rms(rseg) / max(rms(cseg), 1e-12)
        cseg = cseg * gain
        peak = max(np.max(np.abs(rseg)), np.max(np.abs(cseg)))
        if peak >= 1.0:
            raise SystemExit(f"{s['stem']}: peak {peak:.3f} would clip at 16 bit")
        sf.write(out / "ref" / f"{s['stem']}.wav", rseg, FS, subtype="PCM_16")
        sf.write(out / "cand" / f"{s['stem']}.wav", cseg, FS, subtype="PCM_16")
        report[s["stem"]] = {"ref_onset_s": round(ro, 3), "render_onset_s": round(co, 3), "render_gain": round(gain, 4),
                             "rms": round(rms(rseg), 5), "peak": round(float(peak), 4)}
        print(s["stem"], report[s["stem"]])
    (out / "prepare_report.json").write_text(json.dumps(report, indent=1) + "\n")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
