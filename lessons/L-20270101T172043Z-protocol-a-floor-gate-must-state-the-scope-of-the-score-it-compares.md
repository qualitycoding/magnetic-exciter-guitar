---
id: L-20270101T172043Z-protocol-a-floor-gate-must-state-the-scope-of-the-score-it-compares
title: Protocol: a budget gate that compares a score with a floor does not state the scope of either, so a partial run can fail against a whole-project floor
status: active
supersedes: []
recurrence_of: null
occurrences: 1
severity: Medium
tags: [kind:protocol, phase:planning, tech:github-actions]
recorded_by: retrospective
run: impl-20261205T104110Z-magnetic-exciter-vst-plan
recorded_at: 2027-01-01T17:20:43Z
---
## Trigger
Rule 14 (Budgets gate) requires measurable criteria to fail the build when missed, and S-MUTATE sets a floor 5 points below the first whole-project score.
## What went wrong
Table rows 'Implementation halts, amendments and DEVIATIONS' and 'Problems first found during implementation': the incremental mutation tier scored engine.cpp alone (37.66 percent of 308 mutants) against the floor of 57 and failed run 52614750237; the whole-project score was 62.37 percent (877 mutants) in run 52621353024. The floor file holds one number and the gate applies it to whatever shards ran.
## Correction
A `[mull-full]` commit was pushed to obtain the whole-project score; the workflow was not changed.
## Prevention rule
Proposed wording for Rule 14, 'Budgets gate': 'A budget that compares a measured score with a floor names the scope of the score (whole project, module or file) and the scope on which the floor was measured. A gate that runs on a subset uses a floor measured on that subset, or a no-regression comparison with that subset's own baseline, and only the whole-scope run compares with the whole-scope floor.'
## Detection check
Every budget in the plan has a line 'scope of score: X; scope of floor: X'; a gate that can run on a subset shows one green subset run before the freeze of the workflow.
## Evidence
RETROSPECTIVE.md, Protocol performance table, rows 6 and 8; GATE-G-LISTEN-r2.md; EXECUTION_LOG.md S-LISTEN round 2 rows.
