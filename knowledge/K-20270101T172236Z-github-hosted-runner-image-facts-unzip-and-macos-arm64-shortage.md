---
id: K-20270101T172236Z-github-hosted-runner-image-facts-unzip-and-macos-arm64-shortage
statement: "On 2026-12-29 the windows-2022 GitHub-hosted runner's Git Bash had no unzip (run 52420126174 ended with 'unzip: command not found', exit 127, after all tests had passed, although the same step had passed on earlier runs); PowerShell Expand-Archive was available there. The hosted macOS arm64 runner (macos-15) was unavailable at times: a job was cancelled for lack of a runner in two evidence runs (52422752262 first attempt, 52614750229) and passed on re-run."
status: current
supersedes: []
tags: [subject:github-hosted-runner-images, tech:github-actions, phase:implementation]
applies_to_version: 2026-12-29
source: { url: "DEVIATIONS.md", doi: "", title: "S-LISTEN entry on ci.yml and GATE-G-LISTEN*.md evidence lines", locator: "2026-12-29", accessed: "2027-01-01", tier: 1 }
confidence: verified
derived_from: [C-005]
discovered_by: implementer
run: impl-20261205T104110Z-magnetic-exciter-vst-plan
recorded_at: 2027-01-01T17:22:36Z
---
Image versions were not recorded in the run records. Two ci push runs also ended cancelled (2026-12-29T00:46:31Z and 00:50:16Z); the records do not say which job was cancelled.
