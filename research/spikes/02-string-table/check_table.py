"""Spike 02: check the research document's string parameter table (s.1) for internal consistency.

For each row: f0 from (T0, mu_L, L) against the tuning frequency; wave speed c = sqrt(T0/mu_L);
open B = pi^2 EI/(T0 L^2) and 12th-fret B = 4 B; plain-string EI = E pi r^4/4 and mu_L = rho pi r^2.
Exit status = number of rows with any check outside tolerance.
"""
import math
import sys

E, RHO = 207e9, 7860.0
G, B_ = 0.6477, 0.8636
rows = [
    # name, f0, gauge_in, plain, mu_g_per_m, T0, c, EI, Bopen_e4, B12_e4, L
    ("Guitar E4", 329.63, .010, True, 0.396, 72.1, 427.0, 4.23e-5, 0.138, 0.552, G),
    ("Guitar B3", 246.94, .013, True, 0.669, 68.4, 319.9, 1.21e-4, 0.415, 1.660, G),
    ("Guitar G3", 196.00, .017, True, 1.143, 73.7, 253.9, 3.53e-4, 1.130, 4.520, G),
    ("Guitar D3", 146.83, .026, False, 2.263, 81.9, 190.2, 1.95e-4, 0.560, 2.240, G),
    ("Guitar A2", 110.00, .036, False, 4.279, 86.9, 142.5, 3.33e-4, 0.901, 3.604, G),
    ("Guitar E2", 82.41, .046, False, 6.825, 77.8, 106.8, 5.33e-4, 1.610, 6.440, G),
    ("Bass G2", 98.00, .045, False, 6.64, 190.4, 169.3, 3.82e-4, 0.266, 1.064, B_),
    ("Bass D2", 73.42, .065, False, 14.19, 228.2, 126.8, 8.53e-4, 0.495, 1.980, B_),
    ("Bass A1", 55.00, .080, False, 20.70, 186.8, 95.0, 1.40e-3, 0.993, 3.972, B_),
    ("Bass E1", 41.20, .100, False, 32.06, 162.4, 71.2, 2.60e-3, 2.120, 8.470, B_),
    ("Bass B0", 30.87, .132, False, 57.89, 164.6, 53.3, 4.43e-3, 3.560, 14.260, B_),
]
bad = 0
print(f"{'row':10} {'f0calc':>8} {'f0err%':>7} {'c':>7} {'Bcalc e4':>9} {'Bdoc':>6} {'B12/B':>6} {'EIplain':>9} {'mu_plain':>8}")
for name, f0, d, plain, mu_g, T0, c, EI, Bo, B12, L in rows:
    mu = mu_g / 1000
    f0c = math.sqrt(T0 / mu) / (2 * L)
    cc = math.sqrt(T0 / mu)
    Bc = math.pi ** 2 * EI / (T0 * L * L) * 1e4
    r = d * 0.0254 / 2
    EIp = E * math.pi * r ** 4 / 4 if plain else float("nan")
    mup = RHO * math.pi * r * r * 1000 if plain else float("nan")
    errs = []
    if abs(f0c - f0) / f0 > 0.01:
        errs.append("f0")
    if abs(cc - c) / c > 0.01:
        errs.append("c")
    if abs(Bc - Bo) / Bo > 0.02:
        errs.append("B")
    if abs(B12 / Bo - 4) > 0.02:
        errs.append("B12")
    if plain and abs(EIp - EI) / EI > 0.02:
        errs.append("EIplain")
    if plain and abs(mup - mu_g) / mu_g > 0.05:
        errs.append("muplain")
    bad += 1 if errs else 0
    print(f"{name:10} {f0c:8.2f} {100*(f0c-f0)/f0:7.2f} {cc:7.1f} {Bc:9.3f} {Bo:6.3f} {B12/Bo:6.2f} {EIp:9.3g} {mup:8.3f}  {'OK' if not errs else 'MISMATCH ' + ','.join(errs)}")
print(f"\n{bad} row(s) with mismatches")
sys.exit(bad)
