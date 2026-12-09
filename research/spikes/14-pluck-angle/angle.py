"""Spike 14 (D-045): plucked string, exciter off (Lorentz, drive 0), at pluck angles 0..90 degrees.
Measures the pickup EMF level and its dominant partial over 0.25-0.75 s. Run from the repository root."""
import sys, math, json
sys.path.insert(0, "tools/oracle")
import numpy as np
from mxg_ref import *
for inst, si in (("guitar6", 0), ("guitar6", 3), ("bass5", 1)):
    for ang in (0, 30, 45, 60, 90):
        cfg = EngineConfig(instrument=inst, pluck_angle_deg=ang)
        cfg.exciter = ExciterConfig(topology="lorentz", mode="normal"); cfg.exciter.drive_gain = 0.0
        r = simulate_single(cfg, si, 0, 0.8, record_modes=False, pluck_mm=1.0)
        e = r["emf"][int(0.25 * r["fs"]):int(0.75 * r["fs"])]
        p, share, lv = dominant_partial(np.concatenate([e]), r["fs"], r["f0"], tail_s=0.5)
        print(json.dumps(dict(inst=inst, string=si, angle=ang, rms_db=round(20 * math.log10(np.sqrt(np.mean(e ** 2)) + 1e-30), 2),
                              dominant=p, share_db=round(share, 2))), flush=True)
