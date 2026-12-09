# Spike 03c: single Sustainer notes settle within the calibration render

Run by the assumption auditor (pre-mortem 4.7, 2026-12-09) with `tools/oracle/mxg_ref.py` `simulate_mono_capture`, 10 s, Sustainer topology, Normal mode, run from the repository root:
`python mono_env.py <inst> '[[string, fret]]' 10 <pluck>` (drive gain ×1, the oracle default) or `mono_env10.py` (drive gain ×10, D-014's mounted gain). Each output line lists the mean-square level in dB per 0.5 s window.

| File | Script (gain) | Instrument, note | Pluck |
|---|---|---|---|
| g0_10.txt | mono_env10 (×10) | guitar6 string 0 open (E2) | 0 |
| b0_10.txt | mono_env10 (×10) | bass5 string 0 open (B0) | 0 |
| b10.txt | mono_env10 (×10) | bass5 string 1 open (E1) | 0 |
| g_nopluck.txt | mono_env (×1) | guitar6 string 1 fret 3 (C3) | 0 |
| g_pluck.txt | mono_env (×1) | guitar6 string 1 fret 3 (C3) | 1 |
| b_nopluck.txt | mono_env (×1) | bass5 string 1 open (E1) | 0 |

With ×10 (the engine's gain) every note is within about 2 dB of its final level by 2.5 s, so the 4 s calibration renders of D-019 and S-006 action 4 measure steady state (unrecorded assumption U-2). At ×1 the bass E1 is still rising at 10 s, which is why the mounted gain is ×10 (D-014, spike 12). The gain per file is inferred from the scripts named above and the file naming (`_10`/`10` for ×10), as recorded by the auditor.

Note (2026-12-09): g_pluck.txt was run before D-045, with the pluck entirely along z (angle 0); the default is now 30 degrees, which lowers a pluck by about 1.6 dB (spike 14). The x10 settling results are exciter-only and unaffected.
