---
id: L-20261209T160300Z-frozen-test-outlived-the-decision-it-quoted
title: A frozen test kept a rule the decision it quotes had since relaxed
status: active
supersedes: []
recurrence_of: null
occurrences: 1
severity: Critical
tags: [phase:specification, kind:verification-gap, applies:all]
recorded_by: planner
run: gen-20261205T104110Z-magnetic-exciter-vst-plan
recorded_at: 2026-12-09T16:03:00Z
---
## Trigger
A decision is changed after the frozen tests that enforce it were written (here: sigma0 allowed to be negative).
## What went wrong
T-CORE-002 still asserted s0 >= 0 for every fixture row after D-015 was changed to allow a negative s0, and one fixture row had s0 = -22.7; a correct implementation would fail (cold read 2).
## Correction
Made the sign check conditional on the documented condition and re-froze.
## Prevention rule
After changing any decision, grep the frozen tests for every quantity the change touches and re-run them against a sketch before re-freezing.
## Detection check
Re-freeze checklist: run the sketch (research/spikes/11-sketch) after every decision change.
## Evidence
research/coldread/coldread-2-T2.md C1
