"""Spike 09: pitch of a sustained assisted-Normal/Harmonic note against the modal frequency omega_p/(2 pi).

Estimator: last 0.5 s, Hann window, zero-padded FFT (2^20 points), parabolic peak interpolation near p*f1.
"""
import sys, math, json
sys.path.insert(0, "tools/oracle")
import numpy as np
from mxg_ref import *
def peak(x, fs, f_guess):
    n = len(x); N = 1 << 20
    X = np.abs(np.fft.rfft(x * np.hanning(n), N)); f = np.fft.rfftfreq(N, 1 / fs)
    band = np.where((f > 0.9 * f_guess) & (f < 1.1 * f_guess))[0]
    i = band[np.argmax(X[band])]
    a, b, c = np.log(X[i - 1]), np.log(X[i]), np.log(X[i + 1])
    d = 0.5 * (a - c) / (a - 2 * b + c)
    return (i + d) * fs / N
for inst, si, fret, mode, topo in (("guitar6", 0, 0, "normal", "ebow"), ("guitar6", 3, 5, "normal", "ebow"), ("guitar6", 5, 12, "harmonic", "ebow"),
                                   ("bass5", 0, 0, "normal", "ebow"), ("bass5", 4, 7, "harmonic", "poly"), ("guitar6", 2, 3, "normal", "lorentz"), ("bass5", 1, 5, "harmonic", "lorentz")):
    cfg = EngineConfig(instrument=inst); cfg.exciter = ExciterConfig(mode=mode, topology=topo)
    r = simulate_single(cfg, si, fret, 2.5)
    p = r["target_p"]; fp = r["omega"][p - 1] / (2 * math.pi)
    tail = r["emf"][-int(0.5 * r["fs"]):]
    fm = peak(tail, r["fs"], fp)
    print(json.dumps(dict(inst=inst, string=si, fret=fret, mode=mode, topo=topo, p=p, f_modal=fp, f_measured=fm, cents=1200 * math.log2(fm / fp))), flush=True)
