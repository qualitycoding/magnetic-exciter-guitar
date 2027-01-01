---
id: L-20270101T172042Z-protocol-lessons-applied-claims-need-a-mechanical-check-against-the-plan-text
title: Protocol: a 'Lessons applied' line is not checked against the plan text, so a cited lesson can be contradicted by the plan
status: active
supersedes: []
recurrence_of: null
occurrences: 1
severity: Medium
tags: [kind:protocol, phase:planning]
recorded_by: retrospective
run: impl-20261205T104110Z-magnetic-exciter-vst-plan
recorded_at: 2027-01-01T17:20:42Z
---
## Trigger
A plan step lists lessons under 'Lessons applied' and the cold read (3.6) and pre-mortem (4.2) work from the R0 checklist.
## What went wrong
Table row 'Problems first found during implementation': PLAN S-011 names L-20261122T124000Z-pluginval-success-marker as applied while plan/PLAN.md line 222 and ENVIRONMENT.md line 146 assert the string that lesson calls wrong; the first CI run with the step red was found at S-010 (two platforms). Table row 'Cold-read passes': six passes (pass 1 has no report, pass 6 was an owner-authorised extra) raised 36, 9, 19, 10 and 12 items in passes 2 to 6 and none was this contradiction; cold read 2 named the guard (PK-011) but asked only for a negative run.
## Correction
The project lesson L-20270101T171926Z-plan-cited-pluginval-lesson-yet-asserted-a-different-success-string records the fix (the SUCCESS line, owner-authorised).
## Prevention rule
Proposed wording for 3.6 (cold read) and the step template: 'For each lesson named under Lessons applied, the cold read quotes the plan line that carries its prevention rule and greps the plan for every string or command the lesson names as wrong; a hit is a Critical finding. A guard that matches a tool's output text is run before the freeze against one captured real pass and one captured real fail of the pinned tool.'
## Detection check
Count, per run, the lessons named under 'Lessons applied' whose prevention rule has no quoted plan line; the target is zero.
## Evidence
RETROSPECTIVE.md, Protocol performance table, rows 3 and 8; TEST_CHALLENGE.md item 2; plan/PLAN.md lines 222 and 231.
