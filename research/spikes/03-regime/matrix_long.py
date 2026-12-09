"""Spike 03 (long pass): cases that had not established their oscillation by 2.5 s (growth < 20 dB or 70 % bloom
> 2.0 s) are re-simulated for 6 s; criterion: growth >= 20 dB and bloom <= 5.5 s. Writes matrix-long-<shard>.jsonl."""
import json, sys, glob, math
sys.path.insert(0, "tools/oracle")
import numpy as np
from mxg_ref import *
shard, nsh = int(sys.argv[1]), int(sys.argv[2])
SECS = float(sys.argv[3]) if len(sys.argv) > 3 else 6.0   # 6 s pass; a 10 s pass for cases still not established
recs = [json.loads(l) for f in sorted(glob.glob("research/spikes/03-regime/matrix-[01].jsonl")) for l in open(f)]
prev = {}
for f in sorted(glob.glob("research/spikes/03-regime/matrix-long*.jsonl")):
    for l in open(f):
        d = json.loads(l); prev[(d["topo"], d["inst"], d["string"], d["fret"], d["mode"], d["seconds"])] = d
def ok(d, lim): return d["bloom_70_s"] is not None and d["bloom_70_s"] <= lim and (d["growth_db"] >= 20 or d["emf_rms_tail"] >= 1e-3)
todo = []
for r in recs:
    k = (r["topo"], r["inst"], r["string"], r["fret"], r["mode"])
    if ok(r, 2.0): continue
    if SECS > 6.0:
        p6 = prev.get(k + (6.0,))
        if p6 is None or ok(p6, 5.5) or (k + (SECS,)) in prev: continue
    elif (k + (6.0,)) in prev: continue
    todo.append(r)
todo.sort(key=lambda r: (r["topo"], r["inst"], r["string"], r["fret"], r["mode"]))
out = open(f"research/spikes/03-regime/matrix-long{'' if SECS == 6.0 else '10'}-{shard}.jsonl", "a")
for i, d in enumerate(todo):
    if i % nsh != shard: continue
    cfg = EngineConfig(instrument=d["inst"]); cfg.exciter = ExciterConfig(topology=d["topo"], mode=d["mode"])
    r = simulate_single(cfg, d["string"], d["fret"], SECS)
    p, lev, lv = dominant_partial(r["emf"], r["fs"], r["f0"])
    m = r["modes"]; t = np.arange(len(m)) * 48 / r["fs"]; a = m[:, p - 1]; amax = float(np.max(a))
    tb = float(t[np.argmax(a > 0.7 * amax)]) if amax > 0 else None
    fs_ = r["fs"]; e = r["emf"]
    tail = float(np.sqrt(np.mean(e[-int(0.25 * fs_):] ** 2))); early = float(np.sqrt(np.mean(e[int(0.05 * fs_):int(0.15 * fs_)] ** 2)))
    rec = dict(d, seconds=SECS, dominant=p, dom_share_db=lev, bloom_70_s=tb, growth_db=20 * math.log10((tail + 1e-30) / (early + 1e-30)),
               amp_target_mm=1e3 * float(np.max(m[-len(m) // 4:, p - 1])), emf_rms_tail=tail, finite=bool(np.all(np.isfinite(e))))
    out.write(json.dumps(rec) + "\n"); out.flush()
