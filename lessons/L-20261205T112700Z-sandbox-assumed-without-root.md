---
id: L-20261205T112700Z-sandbox-assumed-without-root
title: The planning sandbox was assumed to lack root, from a knowledge item, without probing
status: active
supersedes: []
recurrence_of: null
occurrences: 1
severity: Medium
tags: [tech:apt, tech:bash, phase:research, kind:environment, applies:all]
recorded_by: planner
run: gen-20261205T104110Z-magnetic-exciter-vst-plan
recorded_at: 2026-12-05T11:27:00Z
---
## Trigger
A knowledge item says the sandbox has no sudo or cannot install system packages, and a plan step depends on that capability.
## What went wrong
Spike 05 recorded JUCE's Linux packages as unavailable after apt-get download failed; `id -u` showed root and apt-get update plus install worked.
## Correction
Probed `id -u` and `sudo -n true`, ran apt-get update and install, and built the plug-in in the sandbox.
## Prevention rule
Probe privileges (`id -u`, `sudo -n true; echo $?`) and run `apt-get update` before recording a system package as unavailable.
## Detection check
The spike output records the probe commands and their exit statuses.
## Evidence
research/spikes/05-juce-sandbox/output.txt, apt.txt
