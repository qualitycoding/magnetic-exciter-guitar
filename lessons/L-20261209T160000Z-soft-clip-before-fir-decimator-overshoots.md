---
id: L-20261209T160000Z-soft-clip-before-fir-decimator-overshoots
title: A soft clip placed before an FIR decimator let the output exceed 1.0
status: active
supersedes: []
recurrence_of: null
occurrences: 1
severity: High
tags: [domain:audio, phase:specification, kind:wrong-assumption]
recorded_by: planner
run: gen-20261205T104110Z-magnetic-exciter-vst-plan
recorded_at: 2026-12-09T16:00:00Z
---
## Trigger
A design bounds an output with a clipper or limiter and then resamples, filters or mixes after it.
## What went wrong
D-019 clipped at the internal rate before the 65-tap half-band decimator; the taps' absolute sum is 1.676, so decimated peaks reached 1.03 at 2 kHz and the frozen 'never above 1.0' tests could not pass (cold read 2).
## Correction
Moved the soft clip after decimation, at the host rate.
## Prevention rule
Put any output bound last in the chain; if a linear stage must follow it, bound that stage's gain by the absolute sum of its impulse response.
## Detection check
The decision text names the final stage of the chain; a spike feeds a clipped full-scale sine through every later stage and checks the peak.
## Evidence
research/coldread/coldread-2-T2.md C2; plan/DECISIONS.md D-019
