---
id: L-20261209T160100Z-workflow-default-shell-before-shell-exists
title: A workflow-wide default shell broke the step that installs that shell
status: active
supersedes: []
recurrence_of: null
occurrences: 1
severity: Medium
tags: [tech:github-actions, phase:specification, kind:tooling]
recorded_by: planner
run: gen-20261205T104110Z-magnetic-exciter-vst-plan
recorded_at: 2026-12-09T16:01:00Z
---
## Trigger
A workflow sets defaults.run.shell (for example bash) and a job runs in a container image that lacks that shell (for example alpine).
## What went wrong
The alpine job's 'apk add bash' step inherited 'shell: bash' and could never run (cold read 2).
## Correction
Set 'shell: sh' on that step.
## Prevention rule
In every container job, give the steps that run before the default shell exists an explicit shell the image has.
## Detection check
T-META-004 lint or review: each container job's first run step declares shell: sh.
## Evidence
research/coldread/coldread-2-T2.md C3
