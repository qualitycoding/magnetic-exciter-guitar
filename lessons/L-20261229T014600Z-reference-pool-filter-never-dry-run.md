---
id: L-20261229T014600Z-reference-pool-filter-never-dry-run
title: A plan filtered its reference pool by rules that were never run on the pool, and 16 of 19 files failed
status: active
supersedes: []
recurrence_of: null
occurrences: 1
severity: Medium
tags: [kind:planning, phase:implementation, domain:audio]
recorded_by: implementer
run: impl-20261205T104110Z-magnetic-exciter-vst-plan
recorded_at: 2026-12-29T01:46:00Z
---
## Trigger
A listening gate that fixes "12 pairs from the CC0 pool" and an exclusion rule (pitch within 50 cents of the name, strongest partial = partial 1) written before the files existed.
## What went wrong
The pool is mostly recordings in the EBow's harmonic mode, so the rule excluded 16 of 19 files and left 3 pairs, a weak test (a guesser gets 3 of 3 one time in eight). The plan's own fallback (threshold scaled by proportion) worked, but nobody had counted how many files would pass.
## Correction
Built the pairs from the 3 files that pass, did not relax the rule, wrote the table into listening/README.md and told the owner in the gate file.
## Prevention rule
When a plan filters external material by a measurable rule, run the rule on the material (or on its public previews) during planning and write the expected pass count into the plan, with a decision for the case where it is below the planned count.
## Detection check
The plan names the number of files that pass each filter; the implementer's count matches it or a deviation says why.
## Evidence
listening/pitch_check.json, listening/README.md, DEVIATIONS.md (2026-12-29).
