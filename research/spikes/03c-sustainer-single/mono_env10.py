import sys, math, json
sys.path.insert(0, "tools/oracle")
import numpy as np
from mxg_ref import *
inst, notes, secs, pluck = sys.argv[1], json.loads(sys.argv[2]), float(sys.argv[3]), float(sys.argv[4])
cfg = EngineConfig(instrument=inst); cfg.exciter = ExciterConfig(topology="sustainer", mode="normal"); cfg.exciter.drive_gain *= 10
out, f0 = simulate_mono_capture(cfg, [tuple(n) for n in notes], secs, pluck_mm=pluck)
fs = cfg.fs; o = out[-1]; w = int(0.5*fs)
print(inst, notes, "pluck", pluck, "fs", fs, [round(10*math.log10(np.mean(o[i:i+w]**2)+1e-40),1) for i in range(0, len(o)-w+1, w)], flush=True)
