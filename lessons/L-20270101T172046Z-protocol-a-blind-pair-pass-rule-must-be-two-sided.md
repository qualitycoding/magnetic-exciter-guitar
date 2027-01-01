---
id: L-20270101T172046Z-protocol-a-blind-pair-pass-rule-must-be-two-sided
title: Protocol: the blind-pair pass rule is one-sided, so a listener who reliably picks the wrong clip passes the test
status: active
supersedes: []
recurrence_of: null
occurrences: 1
severity: Medium
tags: [kind:protocol, phase:planning, domain:audio]
recorded_by: retrospective
run: impl-20261205T104110Z-magnetic-exciter-vst-plan
recorded_at: 2027-01-01T17:20:46Z
---
## Trigger
The listening gate passes when at most 2 of 3 pairs (scaled from 8 of 12) are identified correctly.
## What went wrong
Table row 'Rounds at each gate': G-LISTEN ran two rounds and the listener scored 0 of 3 in both, each time naming the softer clip as the real string. Under the rule that is a pass, yet a listener who is wrong three times in a row tells the clips apart just as surely as one who is right three times (each outcome has probability 1 in 8 by chance). The gate record says the result is 'not indistinguishable', but the rule has no place for it.
## Correction
The implementer recorded the reading in the gate file and asked the owner which way to move the timbre (see the listener-cue lesson); the owner chose to keep it soft.
## Prevention rule
Proposed wording for the audio module and the blind-listening skill: 'A blind-pair result is judged by its distance from chance in both directions: the test passes only when the number correct lies inside the band that a binomial test at the chosen level cannot separate from chance, and a result outside the band on the wrong side is reported as discriminable with the listener's own reason for the pick.'
## Detection check
The scoring script prints both tail probabilities and the decision; a planted 0 of 12 result must not pass.
## Evidence
RETROSPECTIVE.md, Protocol performance table, row 7; GATE-G-LISTEN.md and GATE-G-LISTEN-r2.md (scoring paragraphs); lessons/L-20261229T211137Z-listener-cue-read-as-defect.md.
