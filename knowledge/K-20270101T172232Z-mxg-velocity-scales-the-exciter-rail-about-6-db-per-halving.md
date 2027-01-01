---
id: K-20270101T172232Z-mxg-velocity-scales-the-exciter-rail-about-6-db-per-halving
statement: "Scaling the mxg exciter amplifier's supply rail with velocity (rail = 4.5 V times velocity, velocity clamped to 1/127..1, 20 ms one-pole smoothing) makes the settled level follow velocity: -5.4, -9.7 and -15.7 dB relative to velocity 1 at velocities 0.5, 0.3 and 0.15 (MIDI note 59), about 6 dB per halving."
status: current
supersedes: []
tags: [subject:magnetic-string-exciter, domain:audio, phase:implementation]
applies_to_version: commit cceaef4
source: { url: "TEST_PROPOSALS.md", doi: "", title: "T-CORE-046; GATE-G-LISTEN-r2.md", locator: "velocity", accessed: "2027-01-01", tier: 1 }
confidence: single-source
derived_from: [C-028]
discovered_by: implementer
run: impl-20261205T104110Z-magnetic-exciter-vst-plan
recorded_at: 2027-01-01T17:22:32Z
---
Demo 04 (velocities 0.1, 0.2, 0.35, 0.5, 0.65, 0.8, 0.9, 1.0) settles at about -43.5, -35, -30, -27, -25, -23.5, -22.5 and -22 dBFS RMS. Before the change the settled level hardly depended on velocity because the limit-cycle amplitude is set by coil current and bias, not by the rail (R5 on C-028 (4); pre-mortem R-028): drive gain 200 against 20 000 gave the same amplitude.
