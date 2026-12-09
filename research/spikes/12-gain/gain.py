"""Spike 12 (pre-mortem R-004, R-005): EBow position clamp on short strings, and the electronics gain of the
mounted topologies (sustainer/poly/lorentz). Reports dominant partial, growth, bloom and tail EMF (dBV)."""
import sys, math, json
sys.path.insert(0, "tools/oracle")
import numpy as np
from mxg_ref import *
def run(inst, si, fret, secs=4.0, **kw):
    cfg = EngineConfig(instrument=inst); cfg.exciter = ExciterConfig(**kw)
    r = simulate_single(cfg, si, fret, secs)
    p, lev, lv = dominant_partial(r["emf"], r["fs"], r["f0"]); e = r["emf"]; fs = r["fs"]
    tail = float(np.sqrt(np.mean(e[-int(0.25*fs):]**2))); early = float(np.sqrt(np.mean(e[int(0.05*fs):int(0.15*fs)]**2)))
    m = r["modes"]; a = m[:, p-1]; t = np.arange(len(m))*48/fs
    tb = float(t[np.argmax(a > 0.7*a.max())]) if a.max() > 0 else None
    return dict(inst=inst, string=si, fret=fret, kw={k: v for k, v in kw.items()}, target=r["target_p"], dominant=p,
                growth_db=round(20*math.log10((tail+1e-30)/(early+1e-30)), 1), bloom=tb, tail_dbv=round(20*math.log10(tail+1e-30), 1))
cases = [("guitar6", 5, 20, dict(mode="normal")), ("guitar6", 5, 24, dict(mode="normal")), ("guitar6", 3, 22, dict(mode="harmonic")), ("bass5", 0, 24, dict(mode="normal"))]
for g in (1.0, 10.0, 30.0):
    for t in ("poly", "lorentz"):
        for c in (("bass5", 0, 0), ("bass5", 1, 0), ("guitar6", 5, 12), ("guitar6", 0, 0)):
            cases.append((c[0], c[1], c[2], dict(topology=t, mounted_gain=g, mode="normal")))
for inst, si, fret, kw in cases:
    print(json.dumps(run(inst, si, fret, **kw)), flush=True)
