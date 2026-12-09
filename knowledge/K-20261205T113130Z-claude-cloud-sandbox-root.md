---
id: K-20261205T113130Z-claude-cloud-sandbox-root
statement: "On 2026-12-05 the Claude Code cloud planning sandbox ran as root (uid 0): apt-get update and install worked and JUCE's Linux packages installed; background jobs started with setsid nohup survived across tool calls and turns."
status: current
supersedes: []
tags: [subject:agent-sandbox-environment-class, subject:claude-code-cloud-sandbox, phase:research]
applies_to_version: 2026-12-05
source: { url: "research/spikes/05-juce-sandbox/output.txt", doi: "", title: "id -u; apt.txt", locator: "", accessed: "2026-12-05", tier: 1 }
confidence: verified
derived_from: []
discovered_by: planner
run: gen-20261205T104110Z-magnetic-exciter-vst-plan
recorded_at: 2026-12-05T11:31:30Z
---
Earlier items recorded no sudo; probe each run.
