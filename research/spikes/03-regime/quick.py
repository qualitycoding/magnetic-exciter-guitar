import sys, time, math
sys.path.insert(0, "tools/oracle")
import numpy as np
from mxg_ref import *
def run(inst, si, fret, secs=1.5, **kw):
    cfg = EngineConfig(instrument=inst); cfg.exciter = ExciterConfig(**kw)
    r = simulate_single(cfg, si, fret, secs)
    p, lev, lv = dominant_partial(r["emf"], r["fs"], r["f0"])
    m = r["modes"]; t = np.arange(len(m))*48/r["fs"]; a = m[:,p-1]
    tb = t[np.argmax(a > 0.7*np.max(a))] if np.max(a)>1e-5 else float('nan')
    return dict(p=p, tgt=r["target_p"], pol=r["pol"], lev=round(lev,2), ampmm=round(1e3*float(np.max(m[-len(m)//4:,p-1])),3), bloom=round(float(tb),2))
for kw in [dict(mode="normal"), dict(mode="harmonic")]:
    for inst, si, fret in [("guitar6",0,0),("guitar6",3,5),("guitar6",5,12),("guitar6",5,19),("bass5",0,0),("bass5",4,12)]:
        print(kw, inst, si, fret, run(inst, si, fret, **kw))
