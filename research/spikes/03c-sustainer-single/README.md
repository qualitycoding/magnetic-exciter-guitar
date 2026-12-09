# Spike 03c: single Sustainer notes settle within the calibration render

Run by the assumption auditor (pre-mortem 4.7, 2026-12-09) with tools/oracle/mxg_ref.py simulate_mono_capture, 10 s, guitar E2, bass A1 and B0, drive gain x1 and x10. With x10 each note is within about 2 dB of its final level by 2.5 s, so the 4 s calibration renders of D-019/S-006 action 4 measure steady state (unrecorded assumption U-2). Raw outputs: *.txt; scripts: mono_env.py, mono_env10.py (run from the repository root).
