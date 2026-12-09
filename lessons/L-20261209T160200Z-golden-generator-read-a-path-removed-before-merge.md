---
id: L-20261209T160200Z-golden-generator-read-a-path-removed-before-merge
title: A fixture generator read a directory that the integration step removes
status: active
supersedes: []
recurrence_of: null
occurrences: 1
severity: High
tags: [phase:specification, kind:verification-gap, applies:all]
recorded_by: planner
run: gen-20261205T104110Z-magnetic-exciter-vst-plan
recorded_at: 2026-12-09T16:02:00Z
---
## Trigger
A CI check regenerates fixtures from inputs, and the plan keeps some directories off the default branch.
## What went wrong
make_golden.py read research/spikes/*.jsonl, but D-040 removed research/ from the pull-request branch, so the golden job would fail there and on main (cold read 2).
## Correction
Copied the inputs to tools/oracle/data/, which travels to main.
## Prevention rule
Check that every input of every CI check lives in a path that travels to the default branch.
## Detection check
Cold read: list each CI check's input paths and compare with the travel list.
## Evidence
research/coldread/coldread-2-T2.md C4; plan/DECISIONS.md D-023, D-040
