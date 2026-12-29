---
id: L-20261229T211137Z-listener-cue-read-as-defect
title: A wrong-way blind-test result was read as "the render is too soft" before asking which way the listener wanted it to move
status: active
supersedes: []
recurrence_of: null
occurrences: 1
severity: Medium
tags: [kind:process, phase:implementation, domain:audio]
recorded_by: implementer
run: impl-20261205T104110Z-magnetic-exciter-vst-plan
recorded_at: 2026-12-29T21:11:37Z
---
## Trigger
A blind pair test scored 0 of 3: the listener picked the render as the real recording every time and wrote "the timbre is softer" as the reason.
## What went wrong
I wrote "the render is softer than the real recordings" into the gate file as an item to carry into the next round and began to plan a brightening of the string model. The measurements agreed (the recordings have 20 dB more energy above 2 kHz), but the listener's cue showed that they expect an EBow to sound soft, so brightening the render would have moved it away from what the owner wants. The recordings carry a recording chain (amplifier, microphone) that the string model should not copy.
## Correction
Asked the owner which way to move before changing the engine; they chose to keep the Normal mode soft. The round 2 record says the timbre was left alone.
## Prevention rule
When a blind result goes the wrong way, or the cue the listener names is a property of the reference rather than a flaw of the candidate, ask which direction they want before choosing the change. A measured difference is not a defect until the listener has said the difference is wrong.
## Detection check
Every "carried into the next round" line in a gate file names the direction of the change and cites the listener's own words for it.
## Evidence
GATE-G-LISTEN.md (round 1, partial answer and response), the owner's answers to the round 2 questions.
