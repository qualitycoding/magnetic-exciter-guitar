---
id: L-20270101T171929Z-mutation-gate-compared-one-files-score-with-the-whole-project-floor
title: The incremental mutation gate compared the score of one changed file with the whole-project floor and failed a commit that left the project above its floor
status: active
supersedes: []
recurrence_of: null
occurrences: 1
severity: Medium
tags: [tech:mull, tech:github-actions, phase:implementation, kind:verification-gap]
recorded_by: retrospective
run: impl-20261205T104110Z-magnetic-exciter-vst-plan
recorded_at: 2027-01-01T17:19:29Z
---
## Trigger
A mutation workflow has a per-commit tier that shards by changed source file and a single floor file (scripts/mull_floor.txt, 57) that was set from the first whole-project score.
## What went wrong
Commit cceaef4 changed only engine.cpp, so the push run scored that file alone: 37.66 percent of 308 mutants against the floor of 57, and the gate failed (run 52614750237, 2026-12-29T21:11:44Z). The whole-project score of the same tree was about 62 percent. The gate passes a one-file run only when that file happens to score above the project floor; engine.cpp cannot, because it is the weakest file (37.1 percent in the first full run). PLAN S-MUTATE action 6 names an incremental tier and a floor but not the scope of either.
## Correction
A `[mull-full]` commit (ded2293) produced the whole-project score, 62.37 percent (877 mutants, 547 killed, 330 survived), run 52621353024, gate green. The workflow was not changed in this run, so the next push that changes engine.cpp alone fails in the same way.
## Prevention rule
Store a per-file baseline beside the whole-project floor, let the incremental tier fail only when a changed file falls below its own baseline, and let only the full tier compare the whole-project score with the whole-project floor.
## Detection check
On a push that changes only engine.cpp without changing its tests, mutation-gate is green; on a push that lowers engine.cpp's score it is red.
## Evidence
GATE-G-LISTEN-r2.md (Evidence and partial answer); EXECUTION_LOG.md S-LISTEN rows 2026-12-29T21:50Z and 2027-01-01T15:37Z; CI history 2026-12-29T21:11:44Z mutation failure; .github/workflows/mutation.yml (`min=1` on the incremental tier); reviews/MUTATION.md.
