---
id: L-20261210T130100Z-audio-thread-glue-not-covered-by-core-rt-test
title: Plug-in glue on the audio thread (MIDI copy, seqlock ordering, CC set) was outside every real-time test
status: active
supersedes: []
recurrence_of: null
occurrences: 1
severity: Medium
tags: [tech:juce, phase:implementation, kind:realtime]
recorded_by: implementer
run: impl-20261205T104110Z-magnetic-exciter-vst-plan
recorded_at: 2026-12-10T12:13:00Z
---
## Trigger
A processor that decodes host MIDI with `meta.getMessage()` and publishes state to the editor through a hand-written seqlock.
## What went wrong
`MidiMessage` allocates for messages longer than eight bytes, so a SysEx dump meant `malloc` inside `processBlock`; T-RT-001 exercises the core engine only. The seqlock writer used an acquire-release increment followed by relaxed stores, which does not order the stores after the odd value on arm64 (the standard seqlock needs a release fence). The `isAllSoundOff` branch was unreachable because `isController()` is true first, so CC 120 was ignored. All three were found by the independent review, not by my local checks.
## Correction
MIDI is decoded from `meta.data` and `meta.numBytes` (channel messages of at most three bytes only); a release fence after the odd increment; CC 120 and 123 both call `allNotesOff`.
## Prevention rule
For every code path on the audio thread, name the test that would catch an allocation or a lock in it. When none exists, read the library source for the calls used (here `juce_MidiMessage.cpp`), and write a seqlock from the published recipe, not from memory.
## Detection check
`grep -n "getMessage()" src/plugin/PluginProcessor.cpp` is empty; the writer has `atomic_thread_fence(memory_order_release)` between the odd store and the data stores.
## Evidence
reviews/CODE_REVIEW.md F-004, F-005, F-008.
