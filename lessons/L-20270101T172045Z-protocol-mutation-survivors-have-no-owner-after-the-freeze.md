---
id: L-20270101T172045Z-protocol-mutation-survivors-have-no-owner-after-the-freeze
title: Protocol: S-MUTATE asks the implementer to work mutation survivors with new tests, but after the freeze only the planner may add tests
status: active
supersedes: []
recurrence_of: null
occurrences: 1
severity: Medium
tags: [kind:protocol, phase:planning, tech:mull]
recorded_by: retrospective
run: impl-20261205T104110Z-magnetic-exciter-vst-plan
recorded_at: 2027-01-01T17:20:45Z
---
## Trigger
PLAN S-MUTATE action 7 says 'work survivors worst file first; new tests through the amendment machinery', and HANDOFF rule 2 reserves tests for the planning agent.
## What went wrong
Table rows 'Implementation halts, amendments and DEVIATIONS' and 'Planning checks that found nothing': the run ended with 330 of 877 mutants surviving (62.37 percent against the floor of 57) and engine.cpp the weakest file (37.1 percent in the first full run); the 325-line survivor list is in reviews/mutation-survivors.txt and T-CORE-045 is proposed, but none was worked. The floor rule (first score minus 5) records today's weakness as the standard, so the gate can never ask for improvement. R0's PK-091 (start at the lowest file) could not be applied.
## Correction
Survivors were listed and proposed as T-CORE-045; no test was written.
## Prevention rule
Proposed wording for S-MUTATE: 'The plan reserves a directory outside the frozen manifest (for example tests/added/) for tests the implementer writes to kill survivors; each test cites the mutant line it kills, is never edited by existing tests, and is listed for the planner's review at S-KNOW. The Done-when states the survivors of the worst file have been worked or proposed with a draft test.'
## Detection check
S-MUTATE's Done-when counts survivors with a drafted test in the weakest file; zero drafts fails the step.
## Evidence
RETROSPECTIVE.md, Protocol performance table, rows 6 and 9; reviews/MUTATION.md; reviews/mutation-survivors.txt; TEST_PROPOSALS.md T-CORE-045.
