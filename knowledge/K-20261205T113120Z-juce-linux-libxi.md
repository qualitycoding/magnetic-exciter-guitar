---
id: K-20261205T113120Z-juce-linux-libxi
statement: "JUCE 9.0.6's juce_gui_basics needs X11/extensions/XInput2.h on Linux, from libxi-dev, which JUCE's own Linux dependency list omits."
status: current
supersedes: []
tags: [subject:juce-linux-dependencies, tech:juce, phase:research]
applies_to_version: 9.0.6
source: { url: "research/spikes/06-red/output.txt", doi: "", title: "plug-in build error", locator: "", accessed: "2026-12-05", tier: 1 }
confidence: verified
derived_from: []
discovered_by: planner
run: gen-20261205T104110Z-magnetic-exciter-vst-plan
recorded_at: 2026-12-05T11:31:20Z
---
JUCE 9.0.6's juce_gui_basics needs X11/extensions/XInput2.h on Linux, from libxi-dev, which JUCE's own Linux dependency list omits.
