---
id: L-20270101T171931Z-ci-download-steps-had-no-bounded-retry
title: CI steps that download tools with curl had no bounded retry, and one timed out on a hosted runner
status: active
supersedes: []
recurrence_of: null
occurrences: 1
severity: Low
tags: [tech:github-actions, phase:specification, kind:process]
recorded_by: retrospective
run: impl-20261205T104110Z-magnetic-exciter-vst-plan
recorded_at: 2027-01-01T17:19:31Z
---
## Trigger
A workflow downloads a pinned tool (pluginval zip, CMake tarball) with `curl -sSfL` from github.com on a hosted runner.
## What went wrong
At S-INTEGRATE the pull_request run 53160177848 failed in build-test-linux-x64 because curl to github.com for pluginval timed out after 132 seconds (the log row calls it network, not code); the job passed on one re-run. ci.yml lines 76 and 129 have neither `--retry` nor `--max-time`. Rule 14 asks for explicit, bounded retry with visible failure after the last attempt for flaky tools. One timeout is a transient failure and not a correction under Rule 11; the missing policy is the overlooked step. Other timeouts in earlier runs: not recorded.
## Correction
The job was re-run once and passed. The workflow is unchanged (S-RETRO changes no deliverable).
## Prevention rule
Give every download in a workflow `--fail --location --retry 3 --retry-all-errors --connect-timeout 20 --max-time 300`, keep the hash check after it, and let the step fail visibly after the last attempt.
## Detection check
T-META-004 (or a lint) fails when a `curl` or `wget` line in .github/workflows lacks a retry count and a maximum time.
## Evidence
EXECUTION_LOG.md S-INTEGRATE row (2027-01-01T17:07Z); .github/workflows/ci.yml lines 76 and 129; HANDOFF.md Rule 14, first bullet.
