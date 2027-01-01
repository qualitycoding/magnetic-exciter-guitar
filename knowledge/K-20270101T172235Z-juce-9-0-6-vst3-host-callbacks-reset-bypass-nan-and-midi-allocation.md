---
id: K-20270101T172235Z-juce-9-0-6-vst3-host-callbacks-reset-bypass-nan-and-midi-allocation
statement: "In JUCE 9.0.6 the VST3 wrapper calls AudioProcessor::reset() from setProcessing(false) (juce_audio_plugin_client_VST3.cpp lines 3593 to 3598); the default processBlockBypassed clears the output and drops the MIDI buffer, so note-offs sent while bypassed are lost; AudioParameter setValueNotifyingHost(NaN) does not clamp, so a non-finite value reaches the APVTS and can be written into saved state; juce::MidiMessage allocates for messages longer than its inline buffer, so reading getMessage() of a long SysEx in processBlock allocates."
status: current
supersedes: []
tags: [subject:juce, subject:juce-vst3-host-callbacks, tech:juce, phase:implementation]
applies_to_version: 9.0.6
source: { url: "reviews/ADVERSARIAL_REVIEW.md", doi: "", title: "breaks A-001, A-002, A-003 and code review finding F-005", locator: "A-001..A-003, F-005", accessed: "2027-01-01", tier: 1 }
confidence: single-source
derived_from: [C-031, C-032]
discovered_by: implementer
run: impl-20261205T104110Z-magnetic-exciter-vst-plan
recorded_at: 2027-01-01T17:22:35Z
---
Each was reproduced by a fresh-context reviewer with harnesses kept in /tmp (not in the repository), and the fixes held on re-verification: reset() now calls engine.reset(), processBlockBypassed runs processBlock and clears the output, getStateInformation sanitises every value, and MIDI is decoded from the raw bytes with messages longer than three bytes ignored.
