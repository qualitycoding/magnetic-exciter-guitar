"""Spike 03: regime selection for every (instrument string, fret, mode, topology) at default settings.

Usage: python matrix.py <shard 0|1> <nshards>  -> appends JSON lines to research/spikes/03-regime/matrix-<shard>.jsonl
Lesson L-20261007T150700Z-regime-selection-per-note: every (fingering, intended mode) pair is simulated.
"""
import json, sys, math
sys.path.insert(0, "tools/oracle")
import numpy as np
from mxg_ref import *
shard, nsh = int(sys.argv[1]), int(sys.argv[2])
cases = []
for topo in ("ebow", "poly", "lorentz"):
    for inst, frets in (("guitar6", (0, 3, 5, 7, 12, 15, 19)), ("bass5", (0, 3, 5, 7, 12, 15))):
        for si in range(len(INSTRUMENTS[inst][1])):
            for fret in frets:
                for mode in ("normal", "harmonic"):
                    cases.append((topo, inst, si, fret, mode))
out = open(f"research/spikes/03-regime/matrix-{shard}.jsonl", "a")
for i, (topo, inst, si, fret, mode) in enumerate(cases):
    if i % nsh != shard:
        continue
    cfg = EngineConfig(instrument=inst)
    cfg.exciter = ExciterConfig(topology=topo, mode=mode)
    r = simulate_single(cfg, si, fret, 2.0)
    p, lev, lv = dominant_partial(r["emf"], r["fs"], r["f0"])
    m = r["modes"]; t = np.arange(len(m)) * 48 / r["fs"]; a = m[:, p - 1]
    amax = float(np.max(a))
    tb = float(t[np.argmax(a > 0.7 * amax)]) if amax > 0 else None
    rms_tail = float(np.sqrt(np.mean(r["emf"][-int(0.25 * r["fs"]):] ** 2)))
    rec = dict(case=i, topo=topo, inst=inst, string=si, fret=fret, mode=mode, f0=r["f0"], target=r["target_p"],
               pol=r["pol"], dominant=p, dom_share_db=lev, partial_share_db=[round(float(10 * math.log10(x + 1e-30)), 2) for x in lv[:6]],
               amp_target_mm=1e3 * float(np.max(m[-len(m) // 4:, p - 1])), bloom_70_s=tb, emf_rms_tail=rms_tail,
               finite=bool(np.all(np.isfinite(r["emf"]))))
    out.write(json.dumps(rec) + "\n"); out.flush()
print("done shard", shard)
