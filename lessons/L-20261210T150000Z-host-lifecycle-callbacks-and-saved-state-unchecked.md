---
id: L-20261210T150000Z-host-lifecycle-callbacks-and-saved-state-unchecked
title: Host lifecycle callbacks (reset, bypass) and the save path were never exercised, only the load path
status: active
supersedes: []
recurrence_of: null
occurrences: 1
severity: Medium
tags: [tech:juce, phase:implementation, kind:host-contract]
recorded_by: implementer
run: impl-20261205T104110Z-magnetic-exciter-vst-plan
recorded_at: 2026-12-10T14:08:00Z
---
## Trigger
A JUCE processor with sustaining voices (EBow loops that never decay on their own) and a text state format.
## What went wrong
`AudioProcessor::reset()` was not overridden, so a host reset left strings ringing; `processBlockBypassed` was not overridden, so JUCE's default dropped the MIDI buffer and a note-off sent while bypassed was lost; `getStateInformation` wrote raw values, so one NaN set through the host was saved as `nan` and made the whole preset unreadable on reload. My tests covered hostile loading (`parseState`) but not saving, and only `processBlock`, `prepareToPlay` and the state calls. The adversarial review found all three (A-001..A-003).
## Correction
`reset()` calls `engine.reset()`; `processBlockBypassed` runs the engine on the MIDI and then clears the output; `getStateInformation` passes every value through `sanitiseParam`.
## Prevention rule
List every virtual of `juce::AudioProcessor` that a host can call and say for each what the plug-in does and which test shows it. Test a state format in both directions: hostile input to the parser, and hostile values to the writer, followed by a round trip.
## Detection check
In `/tmp`-style harness or a frozen test: after `reset()` the output RMS is below 1e-4; a note-off sent through `processBlockBypassed` ends the note; set `drive` to NaN, save, load into a fresh processor, and every other parameter is unchanged.
## Evidence
reviews/ADVERSARIAL_REVIEW.md A-001, A-002, A-003.
