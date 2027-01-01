---
id: L-20270101T171926Z-plan-cited-pluginval-lesson-yet-asserted-a-different-success-string
title: The plan cited the pluginval success-marker lesson as applied, yet its CI step asserted "ALL TESTS PASSED", which pluginval 1.0.4 never prints
status: active
supersedes: []
recurrence_of: L-20261122T124000Z-pluginval-success-marker
occurrences: 1
severity: Medium
tags: [tech:pluginval, tech:github-actions, phase:planning, kind:verification-gap]
recorded_by: retrospective
run: impl-20261205T104110Z-magnetic-exciter-vst-plan
recorded_at: 2027-01-01T17:19:26Z
---
## Trigger
A plan step decides a validator's verdict by matching its log text, and the prior-knowledge list already holds a lesson about that tool at the same pinned version (PK-057, L-20261122T124000Z-pluginval-success-marker).
## What went wrong
The lesson says pluginval 1.0.4 ends with SUCCESS or FAILURE and never prints a 'finished' string. It was loaded in R0, listed as a checklist item and named under 'Lessons applied' in PLAN S-011, yet plan/ENVIRONMENT.md line 146 and plan/PLAN.md line 222 require `grep -q "ALL TESTS PASSED"` (the string is attributed to a knowledge item that S-RETRO could not read). Cold read 2 (section E, PK-011) noted that this guard had never run against a passing run, but the fix asked for was the S-011 negative run only. At S-010 the step failed after pluginval had passed on windows-x64 and macos-arm64 (run 48501960711) and stayed red from 2026-12-10T08:09Z until the owner authorised the change (CI green at 11:09Z). The lesson had been applied in name and contradicted in content.
## Correction
The step now ends with `tr -d "\r" < pluginval.log | grep -qx "SUCCESS"`; a positive, a negative and a CRLF log were checked locally, and a throwaway-branch run with NaN in the first sample of every block failed the step (run 48536133184, 150 of 450 tests failed). plan/ENVIRONMENT.md, plan/PLAN.md line 222 and the knowledge item still say the old string (planner-owed).
## Prevention rule
For every lesson named under 'Lessons applied' in a step, quote the plan line that carries its prevention rule, and before the freeze capture each pinned tool's real pass and fail output once and run every log-matching guard against both captures.
## Detection check
Grep the plan for each string that a cited lesson names as wrong (here `ALL TESTS PASSED`); any hit is a finding before the freeze.
## Evidence
TEST_CHALLENGE.md item 2; DEVIATIONS.md 2026-12-10 (S-011); research/coldread/coldread-2-T2.md section E; research/PRIOR_KNOWLEDGE.md PK-057; plan/PLAN.md lines 222 and 231; EXECUTION_LOG.md S-010 attempt 2 and S-011; CI history 2026-12-10T08:09:25Z and 08:31:26Z failures, 11:09:43Z success.
