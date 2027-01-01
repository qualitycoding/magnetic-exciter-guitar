---
id: L-20270101T171930Z-plan-named-a-test-path-that-the-freeze-check-refuses
title: A plan decision told the implementer to commit a test under tests/, which the freeze check refuses
status: active
supersedes: []
recurrence_of: null
occurrences: 1
severity: Low
tags: [tech:python, phase:specification, kind:process]
recorded_by: retrospective
run: impl-20261205T104110Z-magnetic-exciter-vst-plan
recorded_at: 2027-01-01T17:19:30Z
---
## Trigger
After the freeze, tests/meta/check_freeze.py fails on any file under tests/ that is not in the manifest, and only the planning agent writes tests.
## What went wrong
D-043 (4) told the implementer to commit `tests/meta/check_reference_publish_test.py`. The cold read 6 and assumption audit 3/4 reviewed D-043 but nobody ran the path through check_freeze.py (lines 22 and 23 report 'unlisted file under tests/'). Assumption audit 3 had even suggested a different directory (`tests/scripts/`), which the check would also refuse.
## Correction
The test was committed as scripts/check_reference_publish_test.py (11 checks pass, including the planted copies) and proposed for tests/meta/ as T-META-007 in TEST_PROPOSALS.md; logged in DEVIATIONS.md (2026-12-29).
## Prevention rule
List every new file that a plan step or decision tells the implementer to create under a frozen directory, and either assign it to the planner as a test proposal or place it outside the directory, before the freeze.
## Detection check
Run check_freeze.py on a copy of the tree with every planned new path added; the only refusals are paths the plan assigns to the planner.
## Evidence
DEVIATIONS.md 2026-12-29 (first S-LISTEN entry); TEST_PROPOSALS.md T-META-007; tests/meta/check_freeze.py lines 22-23; premortem/ASSUMPTION_AUDIT-3.md AA3-01 fix 2; plan/DECISIONS.md D-043 (4).
