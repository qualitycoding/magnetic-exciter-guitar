---
id: L-20270101T171935Z-log-times-were-estimates-not-clock-readings-again
title: Execution-log times were estimates, and two rows are still out of order after the correction
status: active
supersedes: []
recurrence_of: L-20261204T234100Z-run-records-written-with-placeholders-and-back-dated-times
occurrences: 1
severity: Medium
tags: [phase:implementation, kind:records-drift]
recorded_by: retrospective
run: impl-20261205T104110Z-magnetic-exciter-vst-plan
recorded_at: 2027-01-01T17:19:35Z
---
## Trigger
An implementer writes EXECUTION_LOG rows and lesson recorded_at values after the work, from memory of when it happened.
## What went wrong
DEVIATIONS.md (2026-12-10, correction) admits that the times of the S-011, S-REVIEW, S-ADVERSARIAL and S-MUTATE rows and of four lessons were estimates (the S-MUTATE row said 19:10Z when the closing commit was 18:38Z). R0 had loaded PK-042 for exactly this. After the correction the log is still not monotonic in two places (S-002 at 21:26Z after S-001 at 21:40Z; S-006 attempt 2 at 22:05Z after S-007 at 22:40Z), and some rows differ from the author times of the commits they cite (the S-001 row is stamped 21:40Z while the commit holding the S-001 scaffold, 47ca5d2, has author time 21:23Z; the S-006 attempt 1 row is stamped 22:10Z while the commit it cites, a445eec, has author time 21:32Z). The records do not say which clock is right. The four lesson ids keep their estimated timestamps.
## Correction
Four rows were corrected to commit times on 2026-12-10; the rest were left.
## Prevention rule
Write every row's time from `date -u` in the same command that appends the row, and reject a row whose time is earlier than the previous row's.
## Detection check
A script checks that the times of EXECUTION_LOG.md rows never decrease and that no row is earlier than the author time of the commit that closes its step.
## Evidence
DEVIATIONS.md 2026-12-10 correction; EXECUTION_LOG.md rows S-001, S-002, S-006, S-007; `git log` author times; research/PRIOR_KNOWLEDGE.md PK-042.
