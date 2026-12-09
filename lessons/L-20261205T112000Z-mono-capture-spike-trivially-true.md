---
id: L-20261205T112000Z-mono-capture-spike-trivially-true
title: A mono-capture spike passed trivially because the other strings were never excited
status: active
supersedes: []
recurrence_of: null
occurrences: 1
severity: Medium
tags: [domain:audio, tech:python, phase:research, kind:verification-gap]
recorded_by: planner
run: gen-20261205T104110Z-magnetic-exciter-vst-plan
recorded_at: 2026-12-05T11:20:00Z
---
## Trigger
A spike tests a 'takes over' or 'starves' property of a shared resource (one amplifier, one bus, one lock) across several voices, and the voices other than the driven one start at rest.
## What went wrong
The first mono-capture spike reported the tracked string 38.8 dB above the others; the others had never been plucked, so they sat at the numerical floor and the property was true by construction.
## Correction
Re-ran with every string plucked (1 mm at 0.1 L) and compared with an exciter-off run over 6 s; the real margin is 27 dB at 6 s and only 5-10 dB at 2.5 s.
## Prevention rule
Before reporting a competition property between voices, start every competing voice with a realistic non-zero state and compare against the same run with the shared resource disabled.
## Detection check
The spike script sets an initial state for every voice and prints an off-run baseline beside each on-run level.
## Evidence
research/spikes/03b-mono/output.txt (first run) and output_long.txt
