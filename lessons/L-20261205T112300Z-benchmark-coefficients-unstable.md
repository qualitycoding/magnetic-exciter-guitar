---
id: L-20261205T112300Z-benchmark-coefficients-unstable
title: A performance benchmark timed NaN arithmetic from unstable synthetic coefficients
status: active
supersedes: []
recurrence_of: null
occurrences: 1
severity: High
tags: [tech:cpp, domain:audio, phase:research, kind:verification-gap]
recorded_by: planner
run: gen-20261205T104110Z-magnetic-exciter-vst-plan
recorded_at: 2026-12-05T11:23:00Z
---
## Trigger
A planning benchmark measures a recursive DSP kernel with made-up coefficients instead of the real ones.
## What went wrong
Spike 04 filled the modal coefficients with base + 1e-3 i, which made poles from mode 5 upward exceed radius 1; the loop overflowed to NaN and the timing was meaningless (R5 review).
## Correction
Spike 04b builds real coefficients from the instrument tables, uses the chosen state form and flush-to-zero, and checks the output is finite.
## Prevention rule
Build benchmark coefficients with the same code path as the product and assert the output is finite and the pole radii are below 1 before reporting a time.
## Detection check
The benchmark prints finite=1 and the maximum pole radius beside each timing.
## Evidence
research/spikes/04-perf/bench.cpp, bench2.cpp
