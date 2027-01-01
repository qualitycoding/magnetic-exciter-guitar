---
id: L-20270101T171942Z-plan-step-required-deleting-a-branch-the-session-proxy-refuses
title: A plan step required deleting a throwaway remote branch, which the session proxy refuses, and the branch stayed on the public remote
status: active
supersedes: []
recurrence_of: null
occurrences: 1
severity: Low
tags: [tech:github, phase:specification, kind:environment]
recorded_by: retrospective
run: impl-20261205T104110Z-magnetic-exciter-vst-plan
recorded_at: 2027-01-01T17:19:42Z
---
## Trigger
A negative control is run on a throwaway branch whose last step is 'delete the branch'.
## What went wrong
PLAN S-011 step 2 ends with deleting impl-$RUN-neg. `git push origin --delete` ended with 'unexpected disconnect while reading sideband packet' twice, and the REST call `DELETE /git/refs/heads/...` returned 403 ('Write access to this GitHub API path is not permitted'). The branch (commit 48ded1c, the NaN injection) is still on the public remote; CI run 48536133184 belongs to it. S-000 had no probe for a branch delete.
## Correction
Recorded in DEVIATIONS.md; the owner is asked to delete it in GitHub. It must never be merged.
## Prevention rule
Probe branch creation and deletion at S-000 with a scratch branch, and when deletion fails write 'owner deletes' into the Done-when of every step that creates a throwaway remote branch.
## Detection check
S-000 records the result of a probe push and a probe delete.
## Evidence
DEVIATIONS.md 2026-12-10 (throwaway branch entry); EXECUTION_LOG.md S-011 row 2026-12-10T11:40Z; plan/PLAN.md line 223.
