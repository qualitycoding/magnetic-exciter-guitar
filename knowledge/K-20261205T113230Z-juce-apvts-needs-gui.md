---
id: K-20261205T113230Z-juce-apvts-needs-gui
statement: "In JUCE 9.0.6 AudioProcessorValueTreeState lives in juce_audio_processors, which depends on juce_gui_extra; only AudioProcessor is in the headless module."
status: current
supersedes: []
tags: [subject:juce-headless-testing, tech:juce, phase:research]
applies_to_version: 9.0.6
source: { url: "https://github.com/juce-framework/JUCE/tree/9.0.6/modules", doi: "", title: "module headers line 54", locator: "", accessed: "2026-12-05", tier: 1 }
confidence: verified
derived_from: [C-031]
discovered_by: planner
run: gen-20261205T104110Z-magnetic-exciter-vst-plan
recorded_at: 2026-12-05T11:32:30Z
---
In JUCE 9.0.6 AudioProcessorValueTreeState lives in juce_audio_processors, which depends on juce_gui_extra; only AudioProcessor is in the headless module.
