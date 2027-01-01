---
id: K-20270101T172223Z-pluginval-1-0-4-prints-success-not-all-tests-passed
statement: "pluginval v1.0.4 at --strictness-level 8 --timeout-ms 120000 prints a single line SUCCESS when every test passes and never prints ALL TESTS PASSED; its exit code is 0 on success, and its Windows log has CRLF line ends."
status: current
supersedes: []
tags: [subject:pluginval, tech:pluginval, tech:github-actions, phase:implementation]
applies_to_version: v1.0.4
source: { url: "TEST_CHALLENGE.md", doi: "", title: "CI runs 48501960711, 48532540892 and 48536133184", locator: "item 2", accessed: "2027-01-01", tier: 1 }
confidence: verified
derived_from: [C-004]
discovered_by: implementer
run: impl-20261205T104110Z-magnetic-exciter-vst-plan
recorded_at: 2027-01-01T17:22:23Z
---
Observed on windows-x64 and macos-arm64 (run 48501960711: SUCCESS printed once, the string ALL TESTS PASSED absent) and on linux-x64, windows-x64, macos-arm64 and macos-x64 (run 48532540892, every job green). A negative run with NaN in the first sample of every hosted block (run 48536133184) made the step fail with 150 of 450 tests failed. A guard that works on all platforms is `tr -d "\r" < pluginval.log | grep -qx "SUCCESS"` with `set -o pipefail`.

The plan (ENVIRONMENT.md line 146, PLAN.md line 222) and a knowledge-store item tagged subject:pluginval state the old string; that store item's id was not available to S-RETRO, so this item does not name it in `supersedes`. The same fact is in lesson L-20261122T124000Z-pluginval-success-marker (another project, same version).
