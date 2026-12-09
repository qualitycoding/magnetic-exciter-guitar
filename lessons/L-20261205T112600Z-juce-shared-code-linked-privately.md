---
id: L-20261205T112600Z-juce-shared-code-linked-privately
title: A JUCE plug-in's modules were linked PRIVATE, so a test executable could not see the headers
status: active
supersedes: []
recurrence_of: null
occurrences: 1
severity: Low
tags: [tech:juce, tech:cmake, phase:specification, kind:tooling]
recorded_by: planner
run: gen-20261205T104110Z-magnetic-exciter-vst-plan
recorded_at: 2026-12-05T11:26:00Z
---
## Trigger
A test executable links a juce_add_plugin shared-code target to test the processor.
## What went wrong
The plug-in target linked juce::juce_audio_utils PRIVATE; the test build failed with 'juce_audio_processors/juce_audio_processors.h: No such file'.
## Correction
Linked the JUCE modules and the core PUBLIC on the shared-code target.
## Prevention rule
When tests link a juce_add_plugin target, link its JUCE modules PUBLIC.
## Detection check
grep 'target_link_libraries(<plugin> PUBLIC' CMakeLists.txt
## Evidence
/tmp/build-plugin.log first attempt (research/spikes/06-red/output.txt)
