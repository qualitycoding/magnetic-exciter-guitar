---
id: L-20270101T172048Z-protocol-checks-that-found-nothing-in-this-run-are-kept-and-counted
title: Protocol: record the checks that found nothing in one run so that several runs can be read together
status: active
supersedes: []
recurrence_of: null
occurrences: 1
severity: Low
tags: [kind:protocol, phase:planning]
recorded_by: retrospective
run: impl-20261205T104110Z-magnetic-exciter-vst-plan
recorded_at: 2027-01-01T17:20:48Z
---
## Trigger
S-RETRO question 6 asks which checks cost effort and found nothing; a run of one cannot justify removing any.
## What went wrong
Table row 'Planning checks that found nothing': S-000's store comparison found 0 new lessons since c281f55 and the Rule 16 screen found 0 hits; research round 3 found 0 new load-bearing external claims; pre-mortem round 3 found 0 Critical and 0 High (8 lower items); G-PERF was never triggered and no BLOCKED.md was written; the adversarial review's 14 attack classes found no break in the classes listed and all 7 earlier fixes held; 2 of the 13 sampled past-lesson rows in pre-mortem round 1 found no risk. Several of these are the cheap half of a check whose other half found something.
## Correction
No change to the protocol; the counts are recorded here.
## Prevention rule
Proposed wording for 3.7.1 question 6: 'A check that found nothing is kept and its yield is recorded as a count in the Protocol performance table; a check becomes a candidate for removal only after five consecutive runs with a zero count and no later problem of its class.'
## Detection check
Read the row 'Planning checks that found nothing' across the last five runs of the same profile.
## Evidence
RETROSPECTIVE.md, Protocol performance table, row 9; plan/PLAN.md S-000; premortem/round-3.md; research/rounds/round-3.md; reviews/ADVERSARIAL_REVIEW.md section 3.
