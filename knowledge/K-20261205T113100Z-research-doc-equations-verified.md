---
id: K-20261205T113100Z-research-doc-equations-verified
statement: "The magnetic-exciter research document's closed forms (reluctance A2/A1 = 1/(4 alpha), trapezoidal RL, impulse-invariant modal update, Kirchhoff-Carrier modal force EA/(4 mu), pole-width sinc, inharmonic omega_p, two-T60 damping, Novak derivative, third-order pickup network, ADAA antiderivatives, loop damping and frequency shift) all pass symbolic or numerical checks; its string table is internally consistent."
status: current
supersedes: []
tags: [subject:magnetic-string-exciter, domain:audio, phase:research]
applies_to_version: document sha256 ca3a39c3...56f2
source: { url: "research/spikes/01-equations/output.txt", doi: "", title: "spikes 01 and 02", locator: "", accessed: "2026-12-05", tier: 1 }
confidence: verified
derived_from: [C-010, C-011, C-012, C-013, C-014, C-015, C-016, C-017, C-018, C-019, C-020, C-021, C-022, C-024]
discovered_by: planner
run: gen-20261205T104110Z-magnetic-exciter-vst-plan
recorded_at: 2026-12-05T11:31:00Z
---
The non-negativity of sigma0 holds only when T60_high >= T60_low/h^2.
