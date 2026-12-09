---
id: L-20261209T160400Z-parameter-timing-rule-broke-tests
title: A late-added rule about when parameters take effect contradicted the frozen tests' call order
status: active
supersedes: []
recurrence_of: null
occurrences: 1
severity: High
tags: [tech:cpp, domain:audio, phase:specification, kind:verification-gap]
recorded_by: planner
run: gen-20261205T104110Z-magnetic-exciter-vst-plan
recorded_at: 2026-12-09T16:04:00Z
---
## Trigger
An engine API has setParam and noteOn, and the tests call setParam then noteOn before the first process().
## What went wrong
D-021 first said parameters apply at the next block boundary (unspecified for noteOn), then a fix said instrument or topology changes release every string at that boundary, which would release the note the test had just started (cold reads 2 and 3).
## Correction
Specified that setParam stores the value at once and that a structural change releases sounding strings inside setParam.
## Prevention rule
Specify parameter timing against the exact call sequences of the frozen tests, and walk one test through the rule before freezing.
## Detection check
Cold read: for each engine test, trace its call order through D-021.
## Evidence
research/coldread/coldread-3-T2.md N1
