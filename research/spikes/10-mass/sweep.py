import sys, math
sys.path.insert(0, "tools/oracle")
import numpy as np
from mxg_ref import *
def run(inst, si, fret, **kw):
    cfg = EngineConfig(instrument=inst); cfg.exciter = ExciterConfig(**kw)
    r = simulate_single(cfg, si, fret, 2.0)
    p, lev, lv = dominant_partial(r["emf"], r["fs"], r["f0"])
    m = r["modes"]; a = m[:, p-1]; t = np.arange(len(m))*48/r["fs"]
    tb = float(t[np.argmax(a > 0.7*a.max())]) if a.max() > 0 else None
    return p, r["target_p"], round(1e3*float(a[-len(a)//4:].max()),4), tb
for kw in (dict(mass_comp=1.0), dict(mass_comp=0.5), dict(topology="lorentz", lorentz_k=0.0025), dict(topology="lorentz", lorentz_k=0.01)):
    for case in (("guitar6",5,0),("guitar6",0,0),("guitar6",0,12),("guitar6",5,19),("bass5",0,0),("bass5",4,12)):
        print(kw, case, run(*case, **kw), flush=True)
