---
id: L-20261209T160500Z-fir-centre-tap-assumed-exact
title: A test assumed a half-band filter's centre tap is exactly 0.5
status: active
supersedes: []
recurrence_of: null
occurrences: 1
severity: Low
tags: [tech:python, domain:audio, phase:specification, kind:wrong-assumption]
recorded_by: planner
run: gen-20261205T104110Z-magnetic-exciter-vst-plan
recorded_at: 2026-12-09T16:05:00Z
---
## Trigger
A test asserts an exact value for a designed filter coefficient.
## What went wrong
T-CORE-010 required the decimator's peak to equal 0.5, but scipy.signal.firwin normalises the gain, so the centre tap is 0.4999973; the sketch (spike 11) caught it.
## Correction
The test compares with the generated tap.
## Prevention rule
Take every expected coefficient from the generator's output, never from the textbook value.
## Detection check
The sketch run before freezing.
## Evidence
research/spikes/11-sketch/output.txt
