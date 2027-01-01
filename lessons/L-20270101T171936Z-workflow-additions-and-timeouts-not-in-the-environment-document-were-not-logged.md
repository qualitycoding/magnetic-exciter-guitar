---
id: L-20270101T171936Z-workflow-additions-and-timeouts-not-in-the-environment-document-were-not-logged
title: Workflow additions and timeout changes that differ from plan/ENVIRONMENT.md and PLAN.md were not written to DEVIATIONS.md
status: active
supersedes: []
recurrence_of: null
occurrences: 1
severity: Low
tags: [tech:github-actions, phase:implementation, kind:process]
recorded_by: retrospective
run: impl-20261205T104110Z-magnetic-exciter-vst-plan
recorded_at: 2027-01-01T17:19:36Z
---
## Trigger
S-RETRO question 1a: diff .github/workflows and the build manifests against plan/ENVIRONMENT.md; every unexplained difference is a missing deviation entry.
## What went wrong
ci.yml differs from ENVIRONMENT.md section 4 in two hunks only (PowerShell extraction on Windows; the SUCCESS grep) and both are logged. CMakeLists.txt differs from the frozen version by `POSITION_INDEPENDENT_CODE` (lesson L-20261210T082500Z) and the `mxg_calibrate` target (logged). mutation.yml has no ENVIRONMENT.md counterpart (section 5 gives commands only) and contains three unlogged differences: `actions/download-artifact` v8.0.2 at 9000827c, an action that ENVIRONMENT.md section 0 does not pin and whose existence check is not recorded; `timeout-minutes` of 20, 10, 15 and 5 on four jobs where PLAN S-MUTATE action 6 says every mutation job has 330; and `ninja-build cmake` added to the apt line of section 5. Rule 14 (last bullet) says any substitution of a version pin, timeout or package is written to DEVIATIONS.md when it is made.
## Correction
None in the run. S-RETRO records the three differences; the planner should amend ENVIRONMENT.md section 0 and PLAN S-MUTATE action 6.
## Prevention rule
Before each commit that touches .github/workflows or a manifest, diff its `uses:` pins, `timeout-minutes` values and package lists against plan/ENVIRONMENT.md and PLAN.md and write a DEVIATIONS.md line for each new or changed one.
## Detection check
A script lists every `uses:` ref, `timeout-minutes` and install line in the workflows that is not in ENVIRONMENT.md; each has a DEVIATIONS.md line or a planner amendment.
## Evidence
.github/workflows/mutation.yml lines 19, 56, 97, 108-114, 153, 170, 204; plan/ENVIRONMENT.md sections 0 and 5; plan/PLAN.md S-MUTATE action 6; DEVIATIONS.md (no entry for these).
