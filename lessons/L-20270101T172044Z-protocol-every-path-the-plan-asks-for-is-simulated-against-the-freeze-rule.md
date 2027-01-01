---
id: L-20270101T172044Z-protocol-every-path-the-plan-asks-for-is-simulated-against-the-freeze-rule
title: Protocol: paths that a plan tells the implementer to create are not simulated against the freeze check
status: active
supersedes: []
recurrence_of: null
occurrences: 1
severity: Low
tags: [kind:protocol, phase:planning]
recorded_by: retrospective
run: impl-20261205T104110Z-magnetic-exciter-vst-plan
recorded_at: 2027-01-01T17:20:44Z
---
## Trigger
A plan decision adds a new test file after the freeze (D-043 (4)) and the freeze check refuses unlisted files under tests/.
## What went wrong
Table row 'Problems first found during implementation': the test path named in D-043 (4) was refused by check_freeze.py, so the test moved to scripts/ and became proposal T-META-007. Three review passes (cold read 6, assumption audits 3 and 4) read D-043 and none ran the path through the check. Implementation amendments: one TEST_CHALLENGE.md item concerned a frozen test, one a workflow line; this one is a DEVIATIONS.md entry.
## Correction
The test was placed in scripts/ and proposed as T-META-007.
## Prevention rule
Proposed wording for 3.6 (cold read): 'List every path that a step or decision tells the implementer to create under a frozen directory, run the freeze check on a copy of the tree with those paths added, and require each refusal to be a path the plan assigns to the planning agent.'
## Detection check
The cold read report contains the list of such paths and the freeze check's output on the copy.
## Evidence
RETROSPECTIVE.md, Protocol performance table, row 8; DEVIATIONS.md 2026-12-29; tests/meta/check_freeze.py lines 22-23.
