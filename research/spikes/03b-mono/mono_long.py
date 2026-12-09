"""Spike 03b (long): plucked chord on a mono-capture sustainer for 6 s, compared with the same chord with the exciter off.

Property measured: the tracked (last) string is sustained; the other strings decay at their free rate.
"""
import sys, math, json
sys.path.insert(0, "tools/oracle")
import numpy as np
from mxg_ref import *
def levels(out, fs, t0, t1):
    a, b = int(t0 * fs), int(t1 * fs)
    return [10 * math.log10(np.mean(o[a:b] ** 2) + 1e-40) for o in out]
for inst, notes in (("guitar6", [(3, 0), (2, 2), (1, 3)]), ("bass5", [(1, 0), (2, 2)])):
    cfg = EngineConfig(instrument=inst); cfg.exciter = ExciterConfig(topology="sustainer", mode="normal")
    on, f0s = simulate_mono_capture(cfg, notes, 6.0, pluck_mm=1.0)
    cfg2 = EngineConfig(instrument=inst); cfg2.exciter = ExciterConfig(topology="sustainer", mode="normal", drive_gain=0.0, i_off=0.0)
    off, _ = simulate_mono_capture(cfg2, notes, 6.0, pluck_mm=1.0)
    fs = cfg.fs
    rec = dict(inst=inst, notes=notes, f0=[round(f, 2) for f in f0s],
               on_0_0p2=[round(x, 1) for x in levels(on, fs, 0, 0.2)], on_5p5_6=[round(x, 1) for x in levels(on, fs, 5.5, 6.0)],
               off_5p5_6=[round(x, 1) for x in levels(off, fs, 5.5, 6.0)], finite=bool(np.all(np.isfinite(on))))
    rec["others_on_minus_off_db"] = [round(a - b, 1) for a, b in zip(rec["on_5p5_6"][:-1], rec["off_5p5_6"][:-1])]
    rec["tracked_on_minus_off_db"] = round(rec["on_5p5_6"][-1] - rec["off_5p5_6"][-1], 1)
    print(json.dumps(rec), flush=True)
