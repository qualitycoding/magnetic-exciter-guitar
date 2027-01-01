---
id: L-20270101T171933Z-execution-log-has-rows-per-step-not-per-attempt-and-red-runs-are-unexplained
title: EXECUTION_LOG.md has rows per step and gate, not per attempt, and 15 failed and 2 cancelled CI runs have no recorded cause
status: active
supersedes: []
recurrence_of: null
occurrences: 1
severity: Medium
tags: [phase:implementation, kind:records-drift]
recorded_by: retrospective
run: impl-20261205T104110Z-magnetic-exciter-vst-plan
recorded_at: 2027-01-01T17:19:33Z
---
## Trigger
S-RETRO question 1a: one log entry per step attempt, checked by joining the log with the commits and the CI history.
## What went wrong
EXECUTION_LOG.md has 33 rows. S-MUTATE has eight commits tagged [mull-install-check] (3), [mull-measure] (2) and [mull-full] (3), with two failed install attempts (runs 48564273707 and 48564664333 are named in DEVIATIONS.md), yet only one row, marked attempt 1, whose note says 'third attempt'. S-LISTEN has 12 rows, 8 of them attempt 1. The CI history has 27 failed and 2 cancelled ci push runs on the implementation branch. Ten failures on 2026-12-09 (S-001 to S-009 against stubs) are planned red and two on 2026-12-10 are explained by the S-010 row. The other 15 failures and the 2 cancellations have no row that names them: 2026-12-10T14:10:45Z, 14:13:05Z, 14:29:54Z and 18:39:24Z (S-MUTATE commits), and 11 failures between 2026-12-28T23:57Z and 2026-12-29T01:46Z (the owner's upload commits and two log-only commits). Whether they are real defects or infrastructure faults: not recorded. The commit column is also inconsistent: rows S-000 to S-005 cite the previous step's commit (S-001 cites 910779a, which is S-000's), later rows cite their own step's commit.
## Correction
None in the run. S-RETRO records the gap.
## Prevention rule
Write one EXECUTION_LOG row per attempt, naming the run id of every CI run that concluded other than success on the implementation branch and its cause, before the next step starts.
## Detection check
The S-RETRO digest lists each failed or cancelled run on the branch beside the row that names its run id or commit; a run with no row is a finding.
## Evidence
EXECUTION_LOG.md; /home/claude/retro/DIGEST.md (CI history, commits); DEVIATIONS.md (S-MUTATE entries); git log of the branch.
