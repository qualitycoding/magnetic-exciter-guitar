---
id: L-20261205T112100Z-regime-matrix-counted-unestablished-oscillations
title: A regime matrix counted still-growing oscillations as locked
status: active
supersedes: []
recurrence_of: null
occurrences: 1
severity: High
tags: [domain:audio, tech:python, phase:research, kind:verification-gap]
recorded_by: planner
run: gen-20261205T104110Z-magnetic-exciter-vst-plan
recorded_at: 2026-12-05T11:21:00Z
---
## Trigger
A simulation classifies the steady state of a self-oscillating system (feedback loop, bowed string, exciter) from a fixed-length run, and some cases start slowly.
## What went wrong
The spike 03 matrix labelled every case by its dominant partial after 2 s; ten bass cases were still growing (amplitudes of micrometres), yet were recorded as locked (found by the R5 adversarial pass).
## Correction
Extended runs to 2.5 s, recorded growth (tail RMS against 0.05-0.15 s) and 70 % bloom time, and made the fixture generator reject any case with growth below 20 dB or bloom after 2.0 s.
## Prevention rule
Classify a self-oscillating case only after asserting that its oscillation has established (growth above a stated threshold and the bloom time inside the run); reject the case otherwise.
## Detection check
The fixture generator exits non-zero for any case whose growth or bloom check fails.
## Evidence
research/rounds/round-2-adversarial.md (C-027); tools/oracle/make_golden.py section 13
