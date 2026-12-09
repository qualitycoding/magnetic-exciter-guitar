#!/usr/bin/env python3
"""Level calibration (D-019, PLAN S-006 action 4).

Runs the `mxg_calibrate` executable (all cases rendered 4 s with default parameters at 48 kHz), groups the cases by
(topology, instrument group, mode family) and prints the make-up gain table M = 10^(min(-18 - median, -9 - max)/20)
for each group, as a C++ initialiser for kMakeup in src/core/src/engine.cpp. Bass4 takes Bass5's values.

The measured levels are only the raw ones when kMakeup is all 1.0; with another table loaded the script prints the
factor to MULTIPLY into the existing table instead (the printed 'factor' column), which is 1.0 once calibrated.

Usage: python3 tools/calibrate_levels.py [path/to/mxg_calibrate]
"""
import statistics
import subprocess
import sys
from collections import defaultdict

exe = sys.argv[1] if len(sys.argv) > 1 else "build/mxg_calibrate"
out = subprocess.run([exe], check=True, capture_output=True, text=True).stdout
groups = defaultdict(list)
for line in out.splitlines():
    t, i, h, s, f, db, pk = line.split()
    groups[(int(t), 0 if int(i) == 0 else 1, int(h))].append(float(db))

table = {}
print("// topology, instrument group (0 guitar, 1 bass), mode family (0 normal, 1 harmonic): median, max, factor (dB)")
for key in sorted(groups):
    lv = groups[key]
    med, mx = statistics.median(lv), max(lv)
    gain_db = min(-18.0 - med, -9.0 - mx)
    table[key] = 10 ** (gain_db / 20)
    print(f"// {key}: median {med:.2f} dBFS, max {mx:.2f} dBFS, {len(lv)} cases, factor {gain_db:+.2f} dB")
print("constexpr double kMakeup[4][2][2] = {")
for t in range(4):
    rows = ", ".join("{" + ", ".join(f"{table[(t, g, h)]:.6g}" for h in range(2)) + "}" for g in range(2))
    print(f"    {{{rows}}},")
print("};")
