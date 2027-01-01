---
id: K-20270101T172226Z-catch2-tag-comma-means-or-and-a-flag-stops-at-first-failure
statement: "In Catch2 3.16.1 a comma between tag expressions means OR, so `~[a],~[b]` excludes nothing that lacks both tags; excluding two tags is written `~[a]~[b]`; the -a option ends a test run at its first failing assertion."
status: current
supersedes: []
tags: [subject:catch2, tech:cpp, phase:implementation]
applies_to_version: 3.16.1
source: { url: "research/coldread/coldread-3-T2.md", doi: "", title: "cold read 3, item N6 (spike 11 run.sh); DEVIATIONS.md 2026-12-10 (S-MUTATE fast list)", locator: "N6", accessed: "2027-01-01", tier: 2 }
confidence: corroborated
derived_from: []
discovered_by: planner
run: impl-20261205T104110Z-magnetic-exciter-vst-plan
recorded_at: 2027-01-01T17:22:26Z
---
Found in planning as a wrong filter in spike 11 (`~[regime],~[robustness],~[engine]` excluded nothing) and relied on in implementation, where the mutation runs use `-a "~[slow]"` so that a mutant's run stops at the first failing assertion.
