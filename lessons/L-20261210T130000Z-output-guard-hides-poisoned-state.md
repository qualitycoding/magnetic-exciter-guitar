---
id: L-20261210T130000Z-output-guard-hides-poisoned-state
title: An output-only finite guard hides a permanently poisoned engine, and the frozen test that checks only the output cannot see it
status: active
supersedes: []
recurrence_of: null
occurrences: 1
severity: High
tags: [tech:dsp, phase:implementation, kind:robustness]
recorded_by: implementer
run: impl-20261205T104110Z-magnetic-exciter-vst-plan
recorded_at: 2026-12-10T13:00:00Z
---
## Trigger
A recursive DSP engine (modal strings, IIR network, decimator) whose only defence against NaN is a final `isfinite` replacement of the output sample.
## What went wrong
S-006 added that guard to satisfy T-CORE-034. The state stayed poisoned: the voice was never freed, a re-struck voice kept the NaN, the network IIR kept it for ever, and `allNotesOff` or a new note did not clear it. The plug-in stayed silent until the host called `prepareToPlay`. A bend flip of +1/-1 at BendRange 12 ratchets energy into a string (tension steps with the displacement kept, D-022) until the Kirchhoff-Carrier update overflows. T-CORE-034 passed throughout because it reads only the guarded output. The independent review (F-001, F-003) found it, I did not.
## Correction
`killVoice` on a non-finite or absurd (> 20 gaps) pickup-point displacement, before it reaches the sum; `recover()` (full reset keeping bend and wheel) whenever a non-finite sample reaches the output; velocity NaN rejected at the public API.
## Prevention rule
A guard on an output is a symptom check. Pair it with recovery of the state that produced the failure, and make the test look at the state (levels, a fresh note afterwards) as well as at the output. Run a bend and parameter storm that alternates extremes before calling a physical model robust.
## Detection check
Render `tools/render` events with `param bend_range 12`, a held note and `bend` cycling 1, -1, 0 every 128 samples, then a new note after the storm: the new note must be audible (peak > 0.01).
## Evidence
reviews/CODE_REVIEW.md F-001, F-002, F-003, F-010.
