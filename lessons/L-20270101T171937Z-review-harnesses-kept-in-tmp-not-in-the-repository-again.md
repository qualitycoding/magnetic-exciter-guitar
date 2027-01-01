---
id: L-20270101T171937Z-review-harnesses-kept-in-tmp-not-in-the-repository-again
title: Both independent reviews kept their harnesses and reproductions in /tmp, so their numbers cannot be reproduced from the repository
status: active
supersedes: []
recurrence_of: L-20261204T234400Z-review-evidence-kept-in-scratch-outside-the-repository
occurrences: 1
severity: Low
tags: [phase:verification, kind:process]
recorded_by: retrospective
run: impl-20261205T104110Z-magnetic-exciter-vst-plan
recorded_at: 2027-01-01T17:19:37Z
---
## Trigger
A fresh-context review agent runs fuzzers, reproductions and sanitizer harnesses to support its findings.
## What went wrong
reviews/CODE_REVIEW.md says its scratch programs are under /tmp/rev and reviews/ADVERSARIAL_REVIEW.md says every program is under /tmp/adv, 'nothing in the repository'. The reports quote counts (84 223 processor cases, 3 081 hostile states, 840 000 MIDI events, 768 matrix configurations, 60 s of ThreadSanitizer) that only those directories can reproduce, and they do not state that the numbers are single-source. PK-041 (R0) named both options: commit the scripts under reviews/evidence/ or state the limit. The directories still exist in this sandbox; the records say the environment may be ephemeral.
## Correction
None in the run.
## Prevention rule
Require the review step's Done-when to include the harness sources under reviews/evidence/ (sources and a README only, not binaries), or a sentence in the report that its figures are not reproducible from the repository.
## Detection check
`ls reviews/evidence` lists the harness sources named in the report's method section.
## Evidence
reviews/CODE_REVIEW.md section 1; reviews/ADVERSARIAL_REVIEW.md lines 9-24; research/PRIOR_KNOWLEDGE.md PK-041; `ls reviews` (no evidence directory).
