---
id: L-20261229T014700Z-runner-image-tool-assumed-present
title: A CI step relied on `unzip` in the Windows runner's Git Bash, and a runner image update removed it
status: active
supersedes: []
recurrence_of: null
occurrences: 1
severity: Low
tags: [tech:github-actions, phase:implementation, kind:ci]
recorded_by: implementer
run: impl-20261205T104110Z-magnetic-exciter-vst-plan
recorded_at: 2026-12-29T01:47:00Z
---
## Trigger
A matrix step that downloads a zip and extracts it with a shell tool, on three operating systems.
## What went wrong
Every test passed, then the pluginval step ended with `unzip: command not found` (exit 127) on Windows (run 52420126174). The same step had passed on earlier runs of the same image label.
## Correction
Windows extracts with PowerShell `Expand-Archive`; the other platforms keep `unzip`. Checksum and the SUCCESS check are unchanged.
## Prevention rule
In a CI step, use a tool the runner image documents or an interpreter the job installs itself; for archives on Windows use PowerShell or Python's `zipfile`.
## Detection check
Search the workflows for archive and download tools (`unzip`, `7z`, `tar -x` on zips) and check each against the platforms of its job.
## Evidence
CI run 52420126174 job build-test-windows-x64; run 52422752262 green after the change.
