---
id: L-20270101T172049Z-protocol-the-retrospective-digest-joins-ci-history-to-log-rows
title: Protocol: the S-RETRO digest lists CI history and the log side by side but does not join them, so unexplained red runs go unnoticed until the retrospective
status: active
supersedes: []
recurrence_of: null
occurrences: 1
severity: Medium
tags: [kind:protocol, phase:retrospective]
recorded_by: retrospective
run: impl-20261205T104110Z-magnetic-exciter-vst-plan
recorded_at: 2027-01-01T17:20:49Z
---
## Trigger
Protocol 3.7.1 question 1a asks whether EXECUTION_LOG.md has one entry per step attempt; the T4 digest prints the log, the commits and the CI history as separate sections.
## What went wrong
Table rows 'Implementation halts, amendments and DEVIATIONS' and 'Problems first found during implementation': 27 failed and 2 cancelled ci push runs on the implementation branch, of which 15 failures and the 2 cancellations have no recorded cause, against 33 log rows. The gap appeared only when the reader counted.
## Correction
None; the unexplained runs are listed in the retrospective.
## Prevention rule
Proposed wording for 3.7.1 (T4 digest): 'The digest prints, for every CI run on the implementation branch that concluded other than success, the EXECUTION_LOG row or DEVIATIONS entry that names its run id or commit; a run with none is listed as unexplained and becomes a finding for question 1a. Every log row that reads a CI result names the run id.'
## Detection check
The digest's unexplained-run list is empty at the next retrospective.
## Evidence
RETROSPECTIVE.md, Protocol performance table, rows 6 and 8; /home/claude/retro/DIGEST.md; EXECUTION_LOG.md.
