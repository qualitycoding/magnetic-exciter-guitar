---
id: K-20261205T113030Z-ubuntu-2404-image-clang-versions
statement: "The GitHub ubuntu-24.04 runner image carries clang 16-18 only; a job that needs clang-19 (for example mull-19) must apt-install clang-19."
status: current
supersedes: []
tags: [subject:github-hosted-runner-labels, tech:github-actions, phase:research]
applies_to_version: runner-images 2026-12
source: { url: "research/rounds/round-2-adversarial.md", doi: "", title: "R5 review, runner-images Ubuntu2404 readme", locator: "", accessed: "2026-12-05", tier: 2 }
confidence: single-source
derived_from: [C-008]
discovered_by: planner
run: gen-20261205T104110Z-magnetic-exciter-vst-plan
recorded_at: 2026-12-05T11:30:30Z
---
The GitHub ubuntu-24.04 runner image carries clang 16-18 only; a job that needs clang-19 (for example mull-19) must apt-install clang-19.
