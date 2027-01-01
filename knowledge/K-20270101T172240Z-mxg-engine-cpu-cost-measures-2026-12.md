---
id: K-20270101T172240Z-mxg-engine-cpu-cost-measures-2026-12
statement: "mxg Engine, Guitar6 with six sounding strings at a 48 kHz host rate (96 kHz internal), Release build: realtime_fraction median 0.1574 on ubuntu-24.04 x64 (CI run 48415079924) and 0.1822 (run 48532540892) against a limit of 0.25; the first CI measure before the modal-update optimisation was 0.2522 (local 0.267 before and 0.165 after)."
status: current
supersedes: []
tags: [subject:magnetic-string-exciter, subject:modal-resonator-implementation, domain:audio, tech:cpp, phase:implementation]
applies_to_version: commit c185a42
source: { url: "EXECUTION_LOG.md", doi: "", title: "rows S-007 attempt 2 and S-011; reviews/REVIEW_RISKS.md R-056", locator: "S-007, S-011", accessed: "2027-01-01", tier: 1 }
confidence: verified
derived_from: [C-030]
discovered_by: implementer
run: impl-20261205T104110Z-magnetic-exciter-vst-plan
recorded_at: 2027-01-01T17:22:40Z
---
At 192 kHz a six-string voice or a bass voice costs 0.34 to 0.41 of a core (the reviewer's measurement, risk R-056); only 48 kHz is gated. The optimisation precomputed lambda/wd terms, summed reads with eight partial sums and hoisted the y-polarisation branch (DEVIATIONS.md 2026-12-09).
