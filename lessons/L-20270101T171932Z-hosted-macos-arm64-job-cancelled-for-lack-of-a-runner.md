---
id: L-20270101T171932Z-hosted-macos-arm64-job-cancelled-for-lack-of-a-runner
title: A required macOS arm64 job was cancelled for lack of a hosted runner, and the plan had no rule for a cancelled job
status: active
supersedes: []
recurrence_of: null
occurrences: 2
severity: Low
tags: [tech:github-actions, phase:implementation, kind:environment]
recorded_by: retrospective
run: impl-20261205T104110Z-magnetic-exciter-vst-plan
recorded_at: 2027-01-01T17:19:32Z
---
## Trigger
The five-platform matrix includes a GitHub-hosted macOS arm64 job, and a run ends with a job cancelled instead of failed.
## What went wrong
Both gate records say the macOS arm64 job was cancelled because GitHub had no runner for it and was re-run green (round 1, evidence run 52422752262; round 2, run 52614750229): two recorded occurrences. The CI history also lists two ci push runs with conclusion cancelled (2026-12-29T00:46:31Z and 00:50:16Z) that the records do not tie to a job. The plan said what 'green' means but not what a cancelled required job means, so each time the decision was taken ad hoc.
## Correction
The job was re-run and the green run was named in the gate evidence.
## Prevention rule
State in the plan that a job cancelled for lack of a runner is re-run at most twice, is never counted green, and has both run ids written to EXECUTION_LOG.md before its commit is used as gate evidence.
## Detection check
Each gate evidence line lists, per required job, the run id of the green attempt and the run id of any cancelled attempt.
## Evidence
GATE-G-LISTEN.md (Evidence, frozen-test results); GATE-G-LISTEN-r2.md (Evidence); CI history rows 2026-12-29T00:46:31Z and 00:50:16Z.
