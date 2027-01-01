---
id: K-20270101T172231Z-mxg-harmonic-mode-output-band-pass-q1-limits-purity
statement: "In the mxg engine's Harmonic mode a second-order band-pass (Q 1) on the saturator output lowers the strongest non-target partial from -24 dB to -31 dB relative to the target (demo 05, note 64, 6th partial); the 4th partial (-33 to -48 dB) comes from the square-law force and a filter on the current cannot remove it; Q 2 gave -33 dB but made T-CORE-030 fail for string 5 fret 24."
status: current
supersedes: []
tags: [subject:magnetic-string-exciter, domain:audio, phase:implementation]
applies_to_version: commit cceaef4
source: { url: "TEST_PROPOSALS.md", doi: "", title: "T-CORE-047; GATE-G-LISTEN-r2.md section What changed since round 1", locator: "Harmonic mode", accessed: "2027-01-01", tier: 1 }
confidence: single-source
derived_from: []
discovered_by: implementer
run: impl-20261205T104110Z-magnetic-exciter-vst-plan
recorded_at: 2027-01-01T17:22:31Z
---
Measured on demo 05 notes 52, 57, 59 and 64 (tail of each note relative to the target partial). The owner's round-1 remark was 'not as pure a sound as i expected'; in round 2 the owner did not comment on purity separately ('All the demos sound good'). The oracle was not changed, so the filter is not in the frozen model.
