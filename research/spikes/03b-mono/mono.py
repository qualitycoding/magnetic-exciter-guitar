"""Spike 03b: mono capture. A plucked chord (1 mm at 0.1 L) on a sustainer with one shared amplifier: does the last-played string dominate?"""
import sys, math, json
sys.path.insert(0, "tools/oracle")
import numpy as np
from mxg_ref import *
res = []
for inst, notes in (("guitar6", [(1, 3), (2, 2), (3, 0)]), ("guitar6", [(3, 0), (2, 2), (1, 3)]), ("bass5", [(1, 0), (2, 2)])):
    cfg = EngineConfig(instrument=inst); cfg.exciter = ExciterConfig(topology="sustainer", mode="normal")
    out, f0s = simulate_mono_capture(cfg, notes, 2.5, pluck_mm=1.0)
    head = out[:, :int(0.05 * cfg.fs)]
    lv0 = [10 * math.log10(np.mean(h * h) + 1e-40) for h in head]
    tail = out[:, -int(0.3 * cfg.fs):]
    lv = [10 * math.log10(np.mean(t * t) + 1e-40) for t in tail]
    rec = dict(inst=inst, notes=notes, start_level_db=[round(x, 1) for x in lv0], f0=[round(f, 2) for f in f0s], tail_level_db=[round(x, 1) for x in lv],
               last_minus_max_other_db=round(lv[-1] - max(lv[:-1]), 1), finite=bool(np.all(np.isfinite(out))))
    print(json.dumps(rec)); res.append(rec)
