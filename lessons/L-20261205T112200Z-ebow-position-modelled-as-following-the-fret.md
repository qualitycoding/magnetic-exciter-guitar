---
id: L-20261205T112200Z-ebow-position-modelled-as-following-the-fret
title: An EBow was modelled as moving with the fret instead of staying near the pickup
status: active
supersedes: []
recurrence_of: null
occurrences: 1
severity: High
tags: [domain:audio, phase:specification, kind:wrong-assumption]
recorded_by: planner
run: gen-20261205T104110Z-magnetic-exciter-vst-plan
recorded_at: 2026-12-05T11:22:00Z
---
## Trigger
A model places a hand-held or mounted device (EBow, slide, bow) along a string, and the placement is chosen to make a simulation behave rather than from how players use it.
## What went wrong
The EBow centre was set to 0.30 of the sounding length so that it followed the fret; the EBow guide places the unit near the neck pickup, so the model was unphysical and it hid the document's raw-loop behaviour at higher frets (R5 review).
## Correction
Fixed the EBow at 0.30 of the open scale, set coupling to zero beyond the fret, re-ran the 276-case matrix.
## Prevention rule
Take every device placement from the manufacturer's or player's documentation and cite it; never choose a placement because it makes a simulation lock.
## Detection check
Each position constant in DECISIONS cites a source or a spike that compares placements.
## Evidence
plan/DECISIONS.md D-017; research/rounds/round-2.md
